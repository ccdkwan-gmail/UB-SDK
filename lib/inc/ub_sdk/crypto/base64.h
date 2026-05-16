#ifndef CRYPTO_BASE64_H
#define CRYPTO_BASE64_H

/*
 * Base64 encoding/decoding (RFC1341)
 * Copyright (c) 2005, Jouni Malinen <j@w1.fi>
 *
 * This software may be distributed under the terms of the BSD license.
 * See README for more details.
 */

#include "ub_sdk/platform/common.h"

ub_err_t crypto_base64_encode(const uint8_t *src, size_t len, uint8_t *out_p,
                              size_t *out_len);
ub_err_t crypto_base64_encode_no_lf(const uint8_t *src, size_t len,
                                    uint8_t *out_p, size_t *out_len);
ub_err_t crypto_base64_decode(const uint8_t *src, size_t len, uint8_t *out_p,
                              size_t *out_len);
ub_err_t crypto_base64_url_encode(const uint8_t *src, size_t len,
                                  uint8_t *out_p, size_t *out_len);
ub_err_t crypto_base64_url_decode(const uint8_t *src, size_t len,
                                  uint8_t *out_p, size_t *out_len);

#endif /* CRYPTO_BASE64_H */
