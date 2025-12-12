#ifndef WAV_H
#define WAV_H


#include <stdint.h>
#include "ff.h"


typedef struct {
uint32_t sampleRate;
uint16_t bitsPerSample;
uint16_t numChannels;
uint32_t dataOffset;
uint32_t dataSize;
} wav_info_t;


int wav_parse_header(FIL *file, wav_info_t *info);


#endif
