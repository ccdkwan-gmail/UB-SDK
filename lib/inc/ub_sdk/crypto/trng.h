#ifndef CRYPTO_TRNG_H
#define CRYPTO_TRNG_H

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief True Random Number Generation
 *
 * @param len Length in Bytes of TRNG to be generated, it's highly recommended
 * to request TRNG bigger than 4 Bytes
 * @param trng  Generated TRNG
 * @return ub_err_t Error Code
 */
ub_err_t crypto_trng(size_t len, crypt_var_t *trng);

#endif /* CRYPTO_TRNG_H */
