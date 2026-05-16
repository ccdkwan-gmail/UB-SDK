#ifndef H_CHACHA20_POLY1305_H
#define H_CHACHA20_POLY1305_H

#include "ub_sdk/crypto/crypto.h"

#define CRYPTO_CHACHAPOLY_KEY_SIZE   32
#define CRYPTO_CHACHAPOLY_NONCE_SIZE 12
#define CRYPTO_CHACHAPOLY_TAG_SIZE   16

/* CHACHAPOLY Specifications */
#define CRYPTO_CHACHAPOLY_MAX_MSG_LEN (1024)
#define CRYPTO_CHACHAPOLY_MAX_AAD_LEN (512)

/**
 * @brief
 *
 * @param aad added authentication data ; undefined size
 * @param nonce nonce ; size = 12 bytes
 * @param key  key ; size = 32 bytes
 * @param msg   input data ; undefined size
 * @param cipher output cipher data ; size = msg_size
 * @param tag  ouput tag ; size = 16 bytes
 * @return ub_err_t  UB_ERR_OK on success (parameters size are satisfied )
 */
ub_err_t crypto_chachapoly_enc(crypt_var_t const *const aad,
                               crypt_var_t const *const nonce,
                               crypt_var_t const *const key,
                               crypt_var_t const *const msg,
                               crypt_var_t *const       cipher,
                               crypt_var_t *const       tag);

/**
 * @brief
 *
 * @param aad added authentication data ; undefined size
 * @param nonce nonce ; size = 12 bytes
 * @param key key ; size = 32 bytes
 * @param cipher input cipher data ;
 * @param tag input authetication tag ; size = 16 bytes
 * @param msg  output msg data ; size = cipher_size
 * @return ub_err_t  UB_ERR_OK on success  (parameters size are satisfied and
 * tag is authentic )
 */
ub_err_t crypto_chachapoly_dec_auth(crypt_var_t const *const aad,
                                    crypt_var_t const *const nonce,
                                    crypt_var_t const *const key,
                                    crypt_var_t const *const cipher,
                                    crypt_var_t const *const tag,
                                    crypt_var_t *const       msg);

#endif /* H_CHACHA20_POLY1305_H */
