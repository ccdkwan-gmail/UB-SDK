#ifndef CRYPTO_HMAC_HASH_H
#define CRYPTO_HMAC_HASH_H

#include "ub_sdk/crypto/crypto.h"

#include "ub_sdk/crypto/hash.h"

/**
 * @brief HMAC SHA1
 *
 * @param[in] key input hmac key
 * @param[in] msg input message to hmac
 * @param[out] hmac output hmac
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hmac_sha1(const crypt_var_hash *const key,
                          const crypt_var_hash *const msg,
                          crypt_var_hash *const       hmac);

/**
 * @brief HMAC SHA256
 *
 * @param[in] key input hmac key
 * @param[in] msg input message to hmac
 * @param[out] hmac output hmac
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hmac_sha256(const crypt_var_hash *const key,
                            const crypt_var_hash *const msg,
                            crypt_var_hash *const       hmac);

/**
 * @brief HMAC SHA384
 *
 * @param[in] key input hmac key
 * @param[in] msg input message to hmac
 * @param[out] hmac output hmac
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hmac_sha384(const crypt_var_hash *const key,
                            const crypt_var_hash *const msg,
                            crypt_var_hash *const       hmac);

/**
 * @brief HMAC SHA512
 *
 * @param[in] key input hmac key
 * @param[in] msg input message to hmac
 * @param[out] hmac output hmac
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hmac_sha512(const crypt_var_hash *const key,
                            const crypt_var_hash *const msg,
                            crypt_var_hash *const       hmac);

/**
 * @brief HMAC MD4
 *
 * @param[in] key input hmac key
 * @param[in] msg input message to hmac
 * @param[out] hmac output hmac
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hmac_md4(const crypt_var_hash *const key,
                         const crypt_var_hash *const msg,
                         crypt_var_hash *const       hmac);

/**
 * @brief HMAC MD5
 *
 * @param[in] key input hmac key
 * @param[in] msg input message to hmac
 * @param[out] hmac output hmac
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hmac_md5(const crypt_var_hash *const key,
                         const crypt_var_hash *const msg,
                         crypt_var_hash *const       hmac);

/**
 * @brief HMAC Hash
 *
 * @param[in] variant Variant of HMAC Hash (MD4, MD5, SHA1, SHA256, SHA384,
 * SHA512)
 * @param[in] key input hmac key
 * @param[in] msg input message to hmac
 * @param[out] hmac output hmac
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hmac_hash(const crypto_hash_variant_t variant,
                          const crypt_var_hash *const key,
                          const crypt_var_hash *const msg,
                          crypt_var_hash *const       hmac);

#endif /* CRYPTO_HMAC_HASH_H */
