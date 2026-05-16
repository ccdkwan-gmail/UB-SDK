#ifndef CRYPTO_HASH_H
#define CRYPTO_HASH_H

#include "ub_sdk/crypto/crypto.h"

typedef ub_var_hash crypt_var_hash;

typedef enum {
	CRYPTO_HASH_VARIANT_SHA1 = 0,
	CRYPTO_HASH_VARIANT_SHA256,
	CRYPTO_HASH_VARIANT_SHA384,
	CRYPTO_HASH_VARIANT_SHA512,

	CRYPTO_HASH_VARIANT_MD4,
	CRYPTO_HASH_VARIANT_MD5,

	CRYPTO_ECDSA_HASH_MAX = UINT8_MAX,
} ENUM_SHORT crypto_hash_variant_t;

#define CRYPTO_RES_LEN_SHA512_256 (32)

/**
 * @brief SHA1
 *
 * @param[in] msg input message to hash
 * @param[out] hash output hash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_sha1(const crypt_var_hash *const msg,
                     crypt_var_hash *const       hash);

/**
 * @brief SHA256
 *
 * @param[in] msg input message to hash
 * @param[out] hash output hash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_sha256(const crypt_var_hash *const msg,
                       crypt_var_hash *const       hash);

/**
 * @brief SHA384
 *
 * @param[in] msg input message to hash
 * @param[out] hash output hash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_sha384(const crypt_var_hash *const msg,
                       crypt_var_hash *const       hash);

/**
 * @brief SHA512
 *
 * @param[in] msg input message to hash
 * @param[out] hash output hash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_sha512(const crypt_var_hash *const msg,
                       crypt_var_hash *const       hash);

/**
 * @brief MD4
 *
 * @param[in] msg input message to hash
 * @param[out] hash output hash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_md4(const crypt_var_hash *const msg,
                    crypt_var_hash *const       hash);

/**
 * @brief MD5
 *
 * @param[in] msg input message to hash
 * @param[out] hash output hash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_md5(const crypt_var_hash *const msg,
                    crypt_var_hash *const       hash);

/**
 * @brief SHA512-256 Secured Hash Algorithm
 *
 * @param[in] msg Input Message
 * @param[out] hash Hash Digest Output
 * @return ub_err_t Error Code
 */
ub_err_t crypto_sha512_256(const crypt_var_hash *const msg,
                           crypt_var_hash *const       hash);

/**
 * @brief Hash (MD4, MD5, SHA1, SHA256, SHA384, SHA512)
 *
 * @param[in] variant Variant of hash (MD4, MD5, SHA1, SHA256, SHA384, SHA512)
 * @param[in] msg input message to hash
 * @param[out] hash output hash
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hash(const crypto_hash_variant_t variant,
                     const crypt_var_hash *const msg,
                     crypt_var_hash *const       hash);

/**
 * @brief Hash Length of a hash variant
 *
 * @param hash_variant Hashing Variant
 * @return size_t Length of the expected Digest
 */
size_t crypto_hash_variant2len(crypto_hash_variant_t hash_variant);

#endif /* CRYPTO_HASH_H */
