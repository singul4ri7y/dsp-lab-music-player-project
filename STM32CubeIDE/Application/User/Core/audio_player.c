#include "audio_player.h"
#include "mp3_dec.h"
#include "stm32746g_discovery_audio.h"
#include "cmsis_os.h"
#include "ff.h"
#include <string.h>

#define MP3_INBUF_SIZE 2048
#define PCM_BUF_SIZE (16 * 1024)

#include "file.h"          // contains: extern const uint8_t mp3_file[]; extern const uint32_t mp3_file_len;


// ---------------------------------------------------------------------
// GLOBALS
// ---------------------------------------------------------------------
osSemaphoreId_t semAudio;
volatile int bufFlag = 0;

static mp3_info_t info;
static uint8_t inputBuf[2048];

// PCM buffers in SDRAM
uint8_t pcmBufA[PCM_BUF_SIZE];
uint8_t pcmBufB[PCM_BUF_SIZE];

static size_t flash_offset = 0;

// ---------------------------------------------------------------------
// DMA COMPLETE CALLBACK
// ---------------------------------------------------------------------
void BSP_AUDIO_OUT_TransferComplete_CallBack(void) {
    if (bufFlag == 1)
        bufFlag = 2;
    else
        bufFlag = 1;

    osSemaphoreRelease(semAudio);
}

// ---------------------------------------------------------------------
// REFILL FROM FLASH INSTEAD OF FILE
// ---------------------------------------------------------------------
static int refill_input_flash(uint8_t *buf, int max) {
    int remaining = mp3_file_len - flash_offset;
    if (remaining <= 0)
        return 0;

    int copy = (remaining < max) ? remaining : max;
    memcpy(buf, &mp3_file[flash_offset], copy);
    flash_offset += copy;
    return copy;
}

// ---------------------------------------------------------------------
// MP3 DECODE ROUTINE (same as before but using flash refill)
// ---------------------------------------------------------------------
static int decode_to_buffer(uint8_t *pcm) {
    int total = 0;

    while (total < PCM_BUF_SIZE) {
        int bytesRead = refill_input_flash(inputBuf, sizeof(inputBuf));
        if (bytesRead == 0)
            break;

        uint8_t *ptr = inputBuf;
        int left = bytesRead;

        while (left > 0 && total < PCM_BUF_SIZE) {
            int consumed = 0;
            int pcm_samples = 0;

            int ok = mp3_decode_frame(ptr,
                                      left,
                                      &consumed,
                                      (int16_t *)(pcm + total),
                                      &pcm_samples,
                                      &info);

            if (ok && pcm_samples > 0) {
                int bytesProduced = pcm_samples * info.channels * 2;
                total += bytesProduced;
            }

            if (consumed <= 0)
                break;

            ptr += consumed;
            left -= consumed;
        }
    }

    if (total < PCM_BUF_SIZE)
        memset(pcm + total, 0, PCM_BUF_SIZE - total);

    return total;
}

// ---------------------------------------------------------------------
// MAIN AUDIO TASK
// ---------------------------------------------------------------------
void audio_task(void *argument) {
    semAudio = osSemaphoreNew(2, 0, NULL);

    for (;;) {
        flash_offset = 0;  // reset to start of mp3 in flash

        decode_to_buffer(pcmBufA);
        decode_to_buffer(pcmBufB);

        BSP_AUDIO_OUT_Init(OUTPUT_DEVICE_HEADPHONE, 50, info.sampleRate);
        BSP_AUDIO_OUT_Play((uint16_t *)pcmBufA, PCM_BUF_SIZE);

        bufFlag = 1;

        while (1) {
            osSemaphoreAcquire(semAudio, osWaitForever);

            if (bufFlag == 1)
                decode_to_buffer(pcmBufA);
            else
                decode_to_buffer(pcmBufB);

            if (flash_offset >= mp3_file_len)
                break;
        }

        BSP_AUDIO_OUT_Stop(CODEC_PDWN_SW);
    }
}
