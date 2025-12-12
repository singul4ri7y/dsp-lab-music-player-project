#include "wav.h"
#include "ff.h"
#include <string.h>


static uint32_t read_le32(uint8_t *b) {
return (uint32_t)b[0] | ((uint32_t)b[1] << 8) |
((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}


static uint16_t read_le16(uint8_t *b) {
return (uint16_t)b[0] | ((uint16_t)b[1] << 8);
}


int wav_parse_header(FIL *file, wav_info_t *info) {
uint8_t header[44];
UINT br;
if (f_read(file, header, sizeof(header), &br) != FR_OK || br < 44)
return -1;


if (memcmp(header, "RIFF", 4) != 0) return -1;
if (memcmp(&header[8], "WAVE", 4) != 0) return -1;


info->numChannels = read_le16(&header[22]);
info->sampleRate = read_le32(&header[24]);
info->bitsPerSample = read_le16(&header[34]);
info->dataSize = read_le32(&header[40]);
info->dataOffset = 44;


return 0;
}
