#ifndef CRYPTO_PHASH_H
#define CRYPTO_PHASH_H

#include "ub_sdk/crypto/crypto.h"
#include "ub_sdk/crypto/hash.h"

/**
 * @brief PHash MD5
 *
 * @param[in] key input PHash key
 * @param[in] msg input message to PHash
 * @param[out] phash output PHash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_phash_md5(const crypt_var_hash *const key,
                          const crypt_var_hash *const msg,
                          crypt_var_hash *const       phash);

/**
 * @brief PHash SHA1
 *
 * @param[in] key input PHash key
 * @param[in] msg input message to PHash
 * @param[out] phash output PHash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_phash_sha1(const crypt_var_hash *const key,
                           const crypt_var_hash *const msg,
                           crypt_var_hash *const       phash);

/**
 * @brief PHash SHA256
 *
 * @param[in] key input PHash key
 * @param[in] msg input message to PHash
 * @param[out] phash output PHash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_phash_sha256(const crypt_var_hash *const key,
                             const crypt_var_hash *const msg,
                             crypt_var_hash *const       phash);

/**
 * @brief PHash SHA384
 *
 * @param[in] key input PHash key
 * @param[in] msg input message to PHash
 * @param[out] phash output PHash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_phash_sha384(const crypt_var_hash *const key,
                             const crypt_var_hash *const msg,
                             crypt_var_hash *const       phash);

/**
 * @brief PHash SHA512
 *
 * @param[in] key input PHash key
 * @param[in] msg input message to PHash
 * @param[out] phash output PHash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_phash_sha512(const crypt_var_hash *const key,
                             const crypt_var_hash *const msg,
                             crypt_var_hash *const       phash);

#endif /* CRYPTO_PHASH_H */
