#ifndef CRYPTO_AES_CBC_H
#define CRYPTO_AES_CBC_H

#include "ub_sdk/crypto/aes.h"

/**
 * @brief Cipher Block Chaining (CBC) mode of Advanced Encryption Standard(AES)
 * Encryption
 *
 * @param[in] key Encryption Key Variable
 * @param[in] iv Initiatization Vector
 * @param[in] plain Plaintext Variable
 * @param[out] cipher Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_cbc_encrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const iv,
                                const crypt_var_aes *const plain,
                                crypt_var_aes *const       cipher);

/**
 * @brief Cipher Block Chaining (CBC) mode of Advanced Encryption Standard(AES)
 * Decryption
 *
 * @param[in] key Decryption Key Variable
 * @param[in] iv Initiatization Vector
 * @param[in] cipher Ciphertext Variable
 * @param[out] plain Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_cbc_decrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const iv,
                                const crypt_var_aes *const cipher,
                                crypt_var_aes *const       plain);

/**
 * @brief Cipher Block Chaining Message Authentication Code
 *
 * @param[in] key Encryption Key Variable
 * @param[in] aad_num Number of Additional Authenticated Data Variable
 * @param[in] aad Additional Authenticated Data Variable
 * @param[in] plain Plaintext Variable
 * @param[in,out] mac Message Authentication Code Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_cbc_mac(const crypt_var_aes *const key,
                            const size_t               aad_num,
                            const crypt_var_aes *const aad[],
                            const crypt_var_aes *const plain,
                            crypt_var_aes *const       mac);

#endif /* CRYPTO_AES_CBC_H */
