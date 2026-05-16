#ifndef CRYPTO_AES_S2V_H
#define CRYPTO_AES_S2V_H

#include "ub_sdk/crypto/crypto.h"

#include "ub_sdk/crypto/aes.h"

/**
 * @brief "String to Vector" PRF construction used in AES SIV
 *   https://tools.ietf.org/html/rfc5297#section-2.4
 *   The S2V operation consists of the doubling and xoring of the outputs
 *   of a pseudo-random function, CMAC, operating over individual strings
 *   in the input vector: S1, S2, ... , Sn
 *
 * @param[in] key Encryption key Variable
 * @param[in] num_AAD Number of Additional Authentication Data Elements
 * @param[in] AAD Additional Authentication Data Elements (Plaintext, AD,
 * Nonces)
 * @param[out] iv synthetic initialization vector
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_s2v(const crypt_var_aes *const key, const uint8_t num_AAD,
                        const crypt_var_aes *const AAD[],
                        crypt_var_aes *const       iv);

#endif /* CRYPTO_AES_S2V_H */
