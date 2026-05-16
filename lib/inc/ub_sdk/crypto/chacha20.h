#ifndef CRYPTO_CHACHA_H
#define CRYPTO_CHACHA_H

#include "ub_sdk/crypto/crypto.h"

typedef ub_var_chacha20 crypt_var_chacha20;

/**
 * @brief Encrypts input data using CHACHA block by block
 *
 * @param[in] key Encryption Key Variable
 * @param[in] nonce Nonce Variable
 * @param[in] counter Counter Variable
 * @param[in] in Input Data Variable
 * @param[out] out Output Data Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_chacha20(const crypt_var_chacha20 *const key,
                         const crypt_var_chacha20 *const nonce,
                         const crypt_var_chacha20 *const counter,
                         const crypt_var_chacha20 *const in,
                         crypt_var_chacha20 *const       out);

#endif /* CRYPTO_CHACHA_H */
