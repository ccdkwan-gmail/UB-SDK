#ifndef CRYPTO_PRNG_H
#define CRYPTO_PRNG_H

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief Crypto Pseudo-Random Number Generator
 *
 * @param [in] seed Seed for PRNG Generation
 * @param [out] prng Generated PRNG
 * @return ub_err_t Error Code
 */
ub_err_t crypto_prng(const crypt_var_t *const seed, crypt_var_t *const prng);

#endif /* CRYPTO_PRNG_H */
