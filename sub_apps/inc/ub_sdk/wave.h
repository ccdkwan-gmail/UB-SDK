#ifndef WAVE_H
#define WAVE_H

#include "ub_sdk/platform/common.h"

#define WAVE_FORMAT_PCM        0x0001 /*!< PCM */
#define WAVE_FORMAT_IEEE_FLOAT 0x0003 /*!< IEEE float */
#define WAVE_FORMAT_ALAW       0x0006 /*!< 8-bit ITU-T G.711 A-law */
#define WAVE_FORMAT_MULAW      0x0007 /*!< 8-bit ITU-T G.711 µ-law */
#define WAVE_FORMAT_EXTENSIBLE 0xFFFE /*!< Determined by SubFormat */

#define WAVE_ID       "WAVE"
#define CHUNK_ID_RIFF "RIFF"
#define CHUNK_ID_FMT  "fmt "
#define CHUNK_ID_FACT "fact"
#define CHUNK_ID_DATA "data"

#define WAVE_EXT_GUID \
	"\x00\x00\x00\x00\x10\x00\x80\x00\x00\xAA\x00\x38\x9B\x71"

typedef STRUCT_PACKED_BEGIN struct {
	char     ckid[4];
	uint32_t cksize;
	char     waveid[4];
} STRUCT_PACKED_STRUCT riff_t;

typedef STRUCT_PACKED_BEGIN struct {
	char     ckid[4];
	uint32_t cksize;
	uint16_t wformattag;
	uint16_t nchannels;
	uint32_t nsamplespersec;
	uint32_t navgbytespersec;
	uint16_t nblockalign;
	uint16_t wbitspersample;
} STRUCT_PACKED_STRUCT fmt_t;

typedef STRUCT_PACKED_BEGIN struct {
	uint16_t cbsize;              /*!< Size of the extension (0 or 22) */
	uint16_t wvalidbitspersample; /*!< Number of valid bits */
	uint32_t dwchannelmask;       /*!< Speaker position mask */
	uint16_t subformat;           /*!< data format code */
	uint8_t  guid[14];            /*!< fixed string */
} STRUCT_PACKED_STRUCT fmt_ext_t;

typedef STRUCT_PACKED_BEGIN struct {
	char     ckid[4];
	uint32_t cksize;
	uint32_t dwsamplelength;
} STRUCT_PACKED_STRUCT fact_t;

typedef STRUCT_PACKED_BEGIN struct {
	char     ckid[4];
	uint32_t cksize;
	uint8_t  data[0];
} STRUCT_PACKED_STRUCT data_t;

typedef struct wave_params {
	uint16_t format;
	uint16_t sub_format;
	uint16_t nchannels;
	uint32_t nsamplespersec;
	uint16_t wbitspersample;
	uint16_t data_len;
	void    *data_start;
} wave_params_t;

/**
 * @brief Extract parameters from WAV header @p wave_hdr_p
 * 
 * @param[in] wave_hdr_p pointer to WAV header
 * @param[out] params parameters extracted
 * @return true if success
 * @return false if fail
 * 
 * @note works only with extensible WAV format
 */
bool wave_extract_params(void *wave_hdr_p, wave_params_t *params);

#endif /* wave_h */
