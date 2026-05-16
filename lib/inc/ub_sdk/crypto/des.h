#ifndef CRYPTO_DES_H
#define CRYPTO_DES_H

#include "ub_sdk/crypto/crypto.h"

typedef ub_var_des crypt_var_des;

/**
 * @brief Encrypt one block with DES
 *
 * @param[in] key 8 octets Encryption Key Variable
 * @param[in] plain 8 octets Plaintext Variable
 * @param[out] cipher 8 octets Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_des_block_encrypt(const crypt_var_des *const key,
                                  const crypt_var_des *const plain,
                                  crypt_var_des *const       cipher);

/**
 * @brief Decrypt one block with DES
 *
 * @param[in] key 8 octets Decryption Key Variable
 * @param[in] cipher 8 octets Ciphertext Variable
 * @param[out] plain 8 octets Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_des_block_decrypt(const crypt_var_des *const key,
                                  const crypt_var_des *const cipher,
                                  crypt_var_des *const       plain);

/**
 * @brief Encrypt one block with 3DES
 *
 * @param[in] key 24 octets Encryption Key Variable
 * @param[in] plain 8 octets Plaintext Variable
 * @param[out] cipher 8 octets Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_3des_block_encrypt(const crypt_var_des *const key,
                                   const crypt_var_des *const plain,
                                   crypt_var_des *const       cipher);

/**
 * @brief Decrypt one block with 3DES
 *
 * @param[in] key 24 octets Decryption Key Variable
 * @param[in] cipher 8 octets Ciphertext Variable
 * @param[out] plain 8 octets Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_3des_block_decrypt(const crypt_var_des *key,
                                   const crypt_var_des *cipher,
                                   crypt_var_des *const plain);

/**
 * @brief DES CBC Encryption
 *
 * @param[in] key 8 octets Encryption Key Variable
 * @param[in] iv: 8 octects Initialization Vector
 * @param[in] plain Plaintext Variable
 * @param[out] cipher Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_des_cbc_encrypt(const crypt_var_des *const key,
                                const crypt_var_des *const iv,
                                const crypt_var_des *const plain,
                                crypt_var_des *const       cipher);

/**
 * @brief DES CBC Decryption
 *
 * @param[in] key 8 octets Decryption Key Variable
 * @param[in] iv: 8 octects Initialization Vector
 * @param[in] cipher Ciphertext Variable
 * @param[out] plain Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_des_cbc_decrypt(const crypt_var_des *const key,
                                const crypt_var_des *const iv,
                                const crypt_var_des *const cipher,
                                crypt_var_des *const       plain);

/**
 * @brief 3DES CBC Encryption
 *
 * @param[in] key 24 octets Encryption Key Variable
 * @param[in] iv: 8 octects Initialization Vector
 * @param[in] plain Plaintext Variable (length must be divisible by 8)
 * @param[out] cipher Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_3des_cbc_encrypt(const crypt_var_des *const key,
                                 const crypt_var_des *const iv,
                                 const crypt_var_des *const plain,
                                 crypt_var_des *const       cipher);

/**
 * @brief 3DES CBC Decryption
 *
 * @param[in] key 24 octets Decryption Key Variable
 * @param[in] iv: 8 octects Initialization Vector
 * @param[in] cipher Ciphertext Variable (length must be divisible by 8)
 * @param[out] plain Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_3des_cbc_decrypt(const crypt_var_des *const key,
                                 const crypt_var_des *const iv,
                                 const crypt_var_des *const cipher,
                                 crypt_var_des *const       plain);

/**
 * @brief Encrypt one block with DES/3DES
 * with DES/3DES mode detection form keysize (8B or 24B)
 *
 * @param[in] key 8 or 24 octets Encryption Key Variable
 * @param[in] plain 8 octets Plaintext Variable
 * @param[out] cipher 8 octets Ciphertext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_des_encrypt(const crypt_var_des *key,
                            const crypt_var_des *plain,
                            crypt_var_des *const cipher);

/**
 * @brief Decrypt one block with DES/3DES
 * with DES/3DES mode detection form keysize (8B or 24B)
 *
 * @param[in] key 8 or 24 octets Decryption Key Variable
 * @param[in] cipher 8 octets Ciphertext Variable
 * @param[out] plain 8 octets Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_des_decrypt(const crypt_var_des *key,
                            const crypt_var_des *cipher,
                            crypt_var_des *const plain);

#endif /* CRYPTO_DES_H */
