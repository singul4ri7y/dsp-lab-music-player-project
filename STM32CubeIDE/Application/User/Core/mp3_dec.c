#include "mp3_dec.h"

#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
#include "minimp3_ex.h"


static mp3dec_t mp3d;
static int initialized = 0;


int mp3_decode_frame(uint8_t *input, int input_size, int *consumed,
int16_t *pcm_out, int *pcm_samples, mp3_info_t *info)
{
if (!initialized) {
mp3dec_init(&mp3d);
initialized = 1;
}


mp3dec_frame_info_t frameInfo;
int samples = mp3dec_decode_frame(&mp3d,
input,
input_size,
pcm_out,
&frameInfo);


*consumed = frameInfo.frame_bytes;
*pcm_samples = samples;


if (samples > 0) {
info->sampleRate = frameInfo.hz;
info->channels = frameInfo.channels;
return 1;
}
return 0;
}
