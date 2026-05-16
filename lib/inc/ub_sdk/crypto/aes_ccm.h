#ifndef CRYPTO_AES_CCM_H
#define CRYPTO_AES_CCM_H

#include "ub_sdk/crypto/aes.h"

#define CRYPTO_AES_CCM_NONCE_LEN (13)

#define CRYPTO_AES_CCM_AUTH_MAC_MAX (16)

#define CRYPTO_AES_CCM_OUT_MAX (MMU_CAPS_MAX_CHAIN_BUFF_SIZE)

#define CRYPTO_AES_CCM_B0_SIZE (CRYPTO_AES_BLOCK_SIZE)

#define CRYPTO_AES_CCM_INTPUT_MAX                             \
	((CRYPTO_AES_CTR_MAX_MSG_LEN -                            \
	  (CRYPTO_AES_CTR_MAX_MSG_LEN % CRYPTO_AES_BLOCK_SIZE)) - \
	 CRYPTO_AES_CCM_B0_SIZE)

/**
 * @brief AES-CCM Authenticated Encryption
 *
 * @param[in] key AES Key
 * @param[in] aad_num Number of Additional Authentication Data
 * @param[in] AADs Additional Authentication Data
 * @param[in] nonce CCM Nonce of Length 13
 * @param[in] mac_len Authentication Tag Length, Valid values: 4, 6, 8, 10, 12,
 * 14, 16
 * @param[in] plain Plaintext to be encrypted and authenticated
 * @param[out] cipher Output Encrypted Ciphertext
 * @param[out] auth Output Authentication Tag
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_ccm_encrypt(
	const crypt_var_aes *const key, const uint8_t aad_num,
	const crypt_var_aes *const AADs[], const crypt_var_aes *const nonce,
	const size_t mac_len, const crypt_var_aes *const plain,
	crypt_var_aes *const cipher, crypt_var_aes *const auth);

/**
 * @brief AES-CCM Authenticated Decryption
 *
 * @param[in] key AES Key
 * @param[in] aad_num Number of Additional Authentication Data
 * @param[in] AADs Additional Authentication Data
 * @param[in] nonce CCM Nonce of Length 13
 * @param[in] mac_len Authentication Tag Length, Valid values: 4, 6, 8, 10,
 * 12, 14, 16
 * @param[in] auth Authentication Tag to be verified
 * @param[in] cipher Ciphertext to be decrypted and authenticated
 * @param[out] plain Output Decrypted Plaintext
 * @return ub_err_t Error Code, UB_ERR_INVALID_PARAM if Authentication fails
 */
ub_err_t crypto_aes_ccm_decrypt(
	const crypt_var_aes *const key, const uint8_t aad_num,
	const crypt_var_aes *const AADs[], const crypt_var_aes *const nonce,
	const size_t mac_len, crypt_var_aes *const auth,
	const crypt_var_aes *const cipher, crypt_var_aes *const plain);

#endif /* CRYPTO_AES_CCM_H */
