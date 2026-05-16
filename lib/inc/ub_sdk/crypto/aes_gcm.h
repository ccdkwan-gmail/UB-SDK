#ifndef CRYPTO_AES_GCM_H
#define CRYPTO_AES_GCM_H

#include "ub_sdk/crypto/aes.h"

#define CRYPTO_AES_GCM_INPUT_MAX \
	(CRYPTO_AES_CTR_MAX_MSG_LEN - (CRYPTO_AES_BLOCK_SIZE - 1))

#define CRYPTO_AES_GCM_IV_MAX_LEN (512 - 15)

typedef enum {
	CRYPTO_AES_GCM_ENCRYPT,
	CRYPTO_AES_GCM_DECRYPT,
} aes_gcm_mode_t;

/**
 * @brief Crypto AES-GCM Init
 *
 * @param input_len AES-GCM Input Length
 * @param mode AES-GCM Mode
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_gcm_init(size_t input_len, aes_gcm_mode_t mode);

/**
 * @brief Crypto AES-GCM Deinit
 *
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_gcm_finish();

/**
 * @brief AES-GCM Authenticated Encryption Operation
 *
 * @param[in] key AES Key
 * @param[in] aad Additional Authentication Data
 * @param[in] iv Initial Vector
 * @param[in] plain Plain Text to be Encrypted
 * @param[in] tag_len Authentication Tag Length
 * @param[out] cipher Encrypted Cipher Text
 * @param[out] auth Authentication Tag
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_gcm_encrypt_start(const crypt_var_aes *const key,
                                      const crypt_var_aes *const aad,
                                      const crypt_var_aes *const iv,
                                      const crypt_var_aes *const plain,
                                      const uint8_t              tag_len,
                                      crypt_var_aes *const       cipher,
                                      crypt_var_aes *const       auth);

/**
 * @brief One-Shot AES-GCM Authenticated Encryption Operation
 *
 * @details Init-Start-Finish Design Model
 *
 * @param[in] key AES Key
 * @param[in] aad Additional Authentication Data
 * @param[in] iv Initial Vector
 * @param[in] plain Plain Text to be Encrypted
 * @param[in] tag_len Authentication Tag Length
 * @param[out] cipher Encrypted Cipher Text
 * @param[out] auth Authentication Tag
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_gcm_encrypt_auth(const crypt_var_aes *const key,
                                     const crypt_var_aes *const aad,
                                     const crypt_var_aes *const iv,
                                     const crypt_var_aes *const plain,
                                     const uint8_t              tag_len,
                                     crypt_var_aes *const       cipher,
                                     crypt_var_aes *const       auth);

/**
 * @brief AES-GCM Authenticated Decryption Operation
 *
 * @param[in] key AES Key
 * @param[in] aad Additional Authentication Data
 * @param[in] iv Initial Vector
 * @param[in] tag_len Authentication Tag Length
 * @param[in] cipher Cipher Text to Decrypt
 * @param[out] auth Authentication Tag to verify
 * @param[out] plain Decrypted Plaintext or Zeroes Buffer if Authentication
 * Fails
 * @return ub_err_t Error Code or UB_ERR_ILLEGAL_VALUE if Auth Fails
 */
ub_err_t crypto_aes_gcm_decrypt_start(const crypt_var_aes *const key,
                                      const crypt_var_aes *const aad,
                                      const crypt_var_aes *const iv,
                                      const uint8_t              tag_len,
                                      const crypt_var_aes *const cipher,
                                      const crypt_var_aes *const auth,
                                      crypt_var_aes *const       plain);

/**
 * @brief One-Shot AES-GCM Authenticated Decryption Operation
 *
 * @param[in] key AES Key
 * @param[in] aad Additional Authentication Data
 * @param[in] iv Initial Vector
 * @param[in] tag_len Authentication Tag Length
 * @param[in] cipher Cipher Text to Decrypt
 * @param[out] auth Authentication Tag to verify
 * @param[out] plain Decrypted Plaintext or Zeroes Buffer if Authentication
 * Fails
 * @return ub_err_t Error Code or UB_ERR_ILLEGAL_VALUE if Auth Fails
 */
ub_err_t crypto_aes_gcm_decrypt_auth(const crypt_var_aes *const key,
                                     const crypt_var_aes *const aad,
                                     const crypt_var_aes *const iv,
                                     const crypt_var_aes *const cipher,
                                     const uint8_t              tag_len,
                                     const crypt_var_aes *const auth,
                                     crypt_var_aes *const       plain);

#endif /* CRYPTO_AES_GCM_H */
