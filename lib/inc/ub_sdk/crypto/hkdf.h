#ifndef CRYPTO_RFC5869_HKDF_H
#define CRYPTO_RFC5869_HKDF_H

#include "ub_sdk/crypto/crypto.h"

typedef ub_var_kdf crypt_var_kdf;

/*
 * HMAC-based Extract-and-Expand Key Derivation Function (HKDF)
 * Source: https://tools.ietf.org/html/rfc5869
 */

/**
 * @brief HKDF SHA1 Expand
 *
 * @param[in] prk pseudorandom key of HashLen octets
 * @param[in] info optional context and application specific information (can
 * be a zero-length string)
 * @param[out] okm output keying material
 * @return ub_err_t Error Code
 */
ub_err_t crypto_rfc5869_hkdf_sha1_expand(const crypt_var_kdf *const prk,
                                         const crypt_var_kdf *const info,
                                         crypt_var_kdf *const       okm);

/**
 * @brief HKDF SHA256 Expand
 *
 * @param[in] prk pseudorandom key of HashLen octets
 * @param[in] info optional context and application specific information (can
 * be a zero-length string)
 * @param[out] okm output keying material
 * @return ub_err_t Error Code
 */
ub_err_t crypto_rfc5869_hkdf_sha256_expand(const crypt_var_kdf *const prk,
                                           const crypt_var_kdf *const info,
                                           crypt_var_kdf *const       okm);

/**
 * @brief HKDF SHA384 Expand
 *
 * @param[in] prk pseudorandom key of HashLen octets
 * @param[in] info optional context and application specific information (can
 * be a zero-length string)
 * @param[out] okm output keying material
 * @return ub_err_t Error Code
 */
ub_err_t crypto_rfc5869_hkdf_sha384_expand(const crypt_var_kdf *const prk,
                                           const crypt_var_kdf *const info,
                                           crypt_var_kdf *const       okm);

/**
 * @brief HKDF SHA512 Expand
 *
 * @param[in] prk pseudorandom key of HashLen octets
 * @param[in] info optional context and application specific information (can
 * be a zero-length string)
 * @param[out] okm output keying material
 * @return ub_err_t Error Code
 */
ub_err_t crypto_rfc5869_hkdf_sha512_expand(const crypt_var_kdf *const prk,
                                           const crypt_var_kdf *const info,
                                           crypt_var_kdf *const       okm);

/**
 * @brief HKDF MD4 Expand
 *
 * @param[in] prk pseudorandom key of HashLen octets
 * @param[in] info optional context and application specific information (can
 * be a zero-length string)
 * @param[out] okm output keying material
 * @return ub_err_t Error Code
 */
ub_err_t crypto_rfc5869_hkdf_md4_expand(const crypt_var_kdf *const prk,
                                        const crypt_var_kdf *const info,
                                        crypt_var_kdf *const       okm);

/**
 * @brief HKDF MD5 Expand
 *
 * @param[in] prk pseudorandom key of HashLen octets
 * @param[in] info optional context and application specific information (can
 * be a zero-length string)
 * @param[out] okm output keying material
 * @return ub_err_t Error Code
 */
ub_err_t crypto_rfc5869_hkdf_md5_expand(const crypt_var_kdf *const prk,
                                        const crypt_var_kdf *const info,
                                        crypt_var_kdf *const       okm);

/**
 * @brief HKDF MD4 Extract + Expand Function ->
 * HKDF-Expand(HKDF-Extract(salt, ikm), info, len)
 *
 * @param[in] salt salt for HKDF Extract Function
 * @param[in] info Label for HKDF-Expand Function
 * @param[in] ikm input key message for HKDF-Extract Function
 * @param[out] okm output key message of HKDF-Expand
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hkdf_md4(const crypt_var_kdf *const salt,
                         const crypt_var_kdf *const info,
                         const crypt_var_kdf *const ikm,
                         crypt_var_kdf *const       okm);

/**
 * @brief HKDF MD5 Extract + Expand Function ->
 * HKDF-Expand(HKDF-Extract(salt, ikm), info, len)
 *
 * @param[in] salt salt for HKDF Extract Function
 * @param[in] info Label for HKDF-Expand Function
 * @param[in] ikm input key message for HKDF-Extract Function
 * @param[out] okm output key message of HKDF-Expand
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hkdf_md5(const crypt_var_kdf *const salt,
                         const crypt_var_kdf *const info,
                         const crypt_var_kdf *const ikm,
                         crypt_var_kdf *const       okm);

/**
 * @brief HKDF SHA1 Extract + Expand Function ->
 * HKDF-Expand(HKDF-Extract(salt, ikm), info, len)
 *
 * @param[in] salt salt for HKDF Extract Function
 * @param[in] info Label for HKDF-Expand Function
 * @param[in] ikm input key message for HKDF-Extract Function
 * @param[out] okm output key message of HKDF-Expand
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hkdf_sha1(const crypt_var_kdf *const salt,
                          const crypt_var_kdf *const info,
                          const crypt_var_kdf *const ikm,
                          crypt_var_kdf *const       okm);

/**
 * @brief HKDF SHA256 Extract + Expand Function ->
 * HKDF-Expand(HKDF-Extract(salt, ikm), info, len)
 *
 * @param[in] salt salt for HKDF Extract Function
 * @param[in] info Label for HKDF-Expand Function
 * @param[in] ikm input key message for HKDF-Extract Function
 * @param[out] okm output key message of HKDF-Expand
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hkdf_sha256(const crypt_var_kdf *const salt,
                            const crypt_var_kdf *const info,
                            const crypt_var_kdf *const ikm,
                            crypt_var_kdf *const       okm);

/**
 * @brief HKDF SHA384 Extract + Expand Function ->
 * HKDF-Expand(HKDF-Extract(salt, ikm), info, len)
 *
 * @param[in] salt salt for HKDF Extract Function
 * @param[in] info Label for HKDF-Expand Function
 * @param[in] ikm input key message for HKDF-Extract Function
 * @param[out] okm output key message of HKDF-Expand
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hkdf_sha384(const crypt_var_kdf *const salt,
                            const crypt_var_kdf *const info,
                            const crypt_var_kdf *const ikm,
                            crypt_var_kdf *const       okm);

/**
 * @brief HKDF SHA512 Extract + Expand Function ->
 * HKDF-Expand(HKDF-Extract(salt, ikm), info, len)
 *
 * @param[in] salt salt for HKDF Extract Function
 * @param[in] info Label for HKDF-Expand Function
 * @param[in] ikm input key message for HKDF-Extract Function
 * @param[out] okm output key message of HKDF-Expand
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hkdf_sha512(const crypt_var_kdf *const salt,
                            const crypt_var_kdf *const info,
                            const crypt_var_kdf *const ikm,
                            crypt_var_kdf *const       okm);

#endif /* CRYPTO_RFC5869_HKDF_H */
