#ifndef CRYPTO_PBKDF2_H
#define CRYPTO_PBKDF2_H

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief Password-Based-Key-Derivation Function
 * Applies a pseudorandom function to derive keys
 * @param[in] pass Password String Variable
 * @param[in] salt Salt String Variable
 * @param[out] dk Derived Key
 * @return ub_err_t Error Code
 */
ub_err_t crypto_pbkdf2(const ub_var_kdf *const pass,
                       const ub_var_kdf *const salt, ub_var_kdf *const dk);

#endif /* CRYPTO_PBKDF2_H */
