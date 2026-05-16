#ifndef CRYPTO_ME_H
#define CRYPTO_ME_H

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief Free ME's intermediate
 *
 */
void crypto_me_deinit();

/**
 * @brief Allocate for ME's intermediate
 *
 */
ub_err_t crypto_me_init();

/**
 * @brief Perform Montgomery Exponentiation on a (f = a^e mod n)
 *
 * @param[in] a: input Base
 * @param[in] n: input modular
 * @param[in] e: input exponent
 * @param[out] f: output result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_me(const ub_mp_int *a, const ub_mp_int *n, const ub_mp_int *e,
                   ub_mp_int *f);

#endif /* CRYPTO_ME_H */
