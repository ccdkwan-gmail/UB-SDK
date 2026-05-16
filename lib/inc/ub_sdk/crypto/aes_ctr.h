#ifndef CRYPTO_AES_CTR_H
#define CRYPTO_AES_CTR_H

#include "ub_sdk/crypto/crypto.h"
#include "ub_sdk/crypto/aes.h"

/**
 * @brief Counter mode of AES Encryption
 *
 * @param[in] key Encryption Key Variable
 * @param[in] iv Initiatization Vector
 * @param[in] plain Plaintext Variable
 * @param[out] cipher Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_ctr_encrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const iv,
                                const crypt_var_aes *const plain,
                                crypt_var_aes *const       cipher);

/**
 * @brief Counter mode of AES Decryption
 *
 * @param[in] key Decryption Key Variable
 * @param[in] iv Initiatization Vector
 * @param[in] cipher Ciphertext Variable
 * @param[out] plain Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_ctr_decrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const iv,
                                const crypt_var_aes *const cipher,
                                crypt_var_aes *const       plain);

#endif /* CRYPTO_AES_CTR_H */
