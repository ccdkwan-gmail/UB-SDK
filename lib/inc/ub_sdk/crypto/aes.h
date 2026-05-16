#ifndef CRYPTO_AES_H
#define CRYPTO_AES_H

#include "hal/crypto_lib/ub_sdk/crypto/hal/defs.h"
#include "ub_sdk/soc/crypto/crypto_caps.h"

typedef ub_var_aes crypt_var_aes;

/**
 * @brief Electronic Codebook mode of Advanced Encryption Standard (AES)
 * Encryption
 * Encrypts input data using AES-[key_len] block by block
 *
 * @param[in] key Encryption Key Variable
 * @param[in] plain Plaintext Variable
 * @param[out] cipher Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_ecb_encrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const plain,
                                crypt_var_aes *const       cipher);

/**
 * @brief Electronic Codebook mode of Advanced Encryption Standard (AES)
 * Decryption
 * Decrypts input data using AES-[key_len] block by block
 *
 * @param[in] key Decryption Key Variable
 * @param[in] cipher Ciphertext Variable
 * @param[out] plain Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_ecb_decrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const cipher,
                                crypt_var_aes *const       plain);

#endif /* CRYPTO_AES_H */
