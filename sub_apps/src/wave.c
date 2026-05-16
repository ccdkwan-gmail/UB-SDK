#include "ub_sdk/wave.h"

bool wave_extract_params(void *wave_hdr_p, wave_params_t *params)
{
	if (!wave_hdr_p || !params)
		return false;

	uint8_t *_current_p = wave_hdr_p;

	/* RIFF Chunk */

	riff_t *_riff_p = (riff_t *)_current_p;
	_current_p += sizeof(riff_t);

	if (memcmp(_riff_p->ckid, CHUNK_ID_RIFF, 4))
		return false;

	if (memcmp(_riff_p->waveid, WAVE_ID, 4))
		return false;

	/* Format Chunk */

	fmt_t *_fmt_p = (fmt_t *)_current_p;
	_current_p += sizeof(fmt_t);

	if (memcmp(_fmt_p->ckid, CHUNK_ID_FMT, 4))
		return false;

	params->nchannels      = _fmt_p->nchannels;
	params->nsamplespersec = _fmt_p->nsamplespersec;
	params->wbitspersample = _fmt_p->wbitspersample;
	params->format         = _fmt_p->wformattag;

	switch (params->format) {
	case WAVE_FORMAT_PCM: {
		break;
	}
	case WAVE_FORMAT_EXTENSIBLE: {
		fmt_ext_t *_fmt_ext_p = (fmt_ext_t *)_current_p;
		_current_p += sizeof(fmt_ext_t);

		if (_fmt_ext_p->cbsize != 22)
			return false;
		if (_fmt_ext_p->subformat != WAVE_FORMAT_PCM)
			return false;
		if (memcmp(_fmt_ext_p->guid, WAVE_EXT_GUID, 14))
			return false;

		params->sub_format = _fmt_ext_p->subformat;
		break;
	}
	default:
		return false;
	}

	/* Fact Chunk */

	fact_t *_fact_p = (fact_t *)_current_p;
	_current_p += sizeof(fact_t);

	if (memcmp(_fact_p->ckid, CHUNK_ID_FACT, 4))
		return false;

	/* Data Chunk */

	data_t *_data_p = (data_t *)_current_p;

	if (memcmp(_data_p->ckid, CHUNK_ID_DATA, 4))
		return false;

	params->data_start = _data_p->data;
	params->data_len   = _data_p->cksize;

	return true;
}
