#ifndef MP3_DECODER_H
#define MP3_DECODER_H


#include <stdint.h>
#include "ff.h"


typedef struct {
int sampleRate;
int channels;
} mp3_info_t;


int mp3_decode_frame(uint8_t *input, int input_size, int *consumed,
int16_t *pcm_out, int *pcm_samples, mp3_info_t *info);


#endif
