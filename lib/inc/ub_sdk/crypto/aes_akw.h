#ifndef CRYPTO_AES_AKW_H
#define CRYPTO_AES_AKW_H

#include "ub_sdk/crypto/aes.h"

/**
 * @brief AKW Block Len
 *
 */
#define AKW_BLOCK_LEN (8)

/**
 * @brief Return NIST KW Integrity Check Vector
 *
 * @return uint8_t * Pointer to the NIST KW Integrity Check Vector(ICV)
 */
uint8_t *crypto_akw_get_icv();

/**
 * @brief NIST AES Key Wrapping based on RFC3394
 *
 * @param[in] kek  Key Encryption Key Variable
 * @param[in] plain Plaintext Variable
 * @param[out] cipher Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_akw_wrap(const crypt_var_aes *kek,
                             const crypt_var_aes *plain,
                             crypt_var_aes *const cipher);

/**
 * @brief NIST AES Key UnWrapping based on RFC3394
 *
 * @param[in] kek  Key Encryption Key Variable
 * @param[in] cipher Ciphertext  Variable
 * @param[out] plain Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_akw_unwrap(const crypt_var_aes *kek,
                               const crypt_var_aes *cipher,
                               crypt_var_aes *const plain);

#endif /* CRYPTO_AES_AKW_H */
