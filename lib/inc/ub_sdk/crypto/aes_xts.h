#ifndef H_AES_XTS_H
#define H_AES_XTS_H

#define CRYPTO_AES_XTS_DATA_UNIT_SIZE  16
#define CRYPTO_AES_XTS_MAX_MSG_LEN     8191
#define CRYPTO_AES_XTS_MAX_KEY_MAX_LEN 64

/**
 * @brief allocate fmem resource for internal variable
 *
 * @return ub_err_t  UB_ERR_OK on success ,
 *  UB_ERR_FAILURE if no fmem exist
 */
ub_err_t crypto_aes_xts_init();

/**
 * @brief  free all allocated resource
 *
 */
void crypto_aes_xts_deinit();

/**
 * @brief start the encryption operation
 *
 * @param key size = 32 , 64
 * @param msg  max_size = 8191
 * @param cipher same size to msg
 * @param data_unit size = 32  like a nonce
 * @return ub_err_t  UB_ERR_OK  on success ,
 */
ub_err_t crypto_aes_xts_enc_start(crypt_var_t const *const key,
                                  crypt_var_t const *const msg,
                                  crypt_var_t *const       cipher,
                                  crypt_var_t const *const data_unit);
/**
 * @brief
 *
 * @param key  size = 32 , 64
 * @param cipher  max_size = 8191
 * @param msg same size to cipher
 * @param data_unit size = 32
 * @return ub_err_t UB_ERR_OK  on success ,
 */
ub_err_t crypto_aes_xts_dec_start(crypt_var_t const *const key,
                                  crypt_var_t const *const cipher,
                                  crypt_var_t *const       msg,
                                  crypt_var_t const *const data_unit);

/**
 * @brief alloc internal variables , start the encryption operation ,
 * and free internal variables
 *
 * @param key size = 32 , 64
 * @param msg  max_size = 8191
 * @param cipher same size to msg
 * @param data_unit size = 32  like a nonce
 * @return ub_err_t  UB_ERR_OK  on success ,
 */
ub_err_t crypto_aes_xts_enc_oneshot(crypt_var_t const *const key,
                                    crypt_var_t const *const msg,
                                    crypt_var_t *const       cipher,
                                    crypt_var_t const *const data_unit);
/**
 * @brief alloc internal variables , start the decryption operation ,
 * and free internal variables
 *
 * @param key size = 32 , 64
 * @param cipher  max_size = 8191
 * @param msg same size to cipher
 * @param data_unit size = 32   like a nonce
 * @return ub_err_t  UB_ERR_OK  on success ,
 */
ub_err_t crypto_aes_xts_dec_oneshot(crypt_var_t const *const key,
                                    crypt_var_t const *const cipher,
                                    crypt_var_t *const       msg,
                                    crypt_var_t const *const data_unit);

#endif /* H_AES_XTS_H */
