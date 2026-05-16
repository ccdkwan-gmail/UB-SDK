#ifndef CRYPTO_IEEE80211_KDF_H
#define CRYPTO_IEEE80211_KDF_H

#include "ub_sdk/crypto/crypto.h"

#include "ub_sdk/crypto/hkdf.h"

/**
 * @brief IEEE80211 KDF SHA256
 *
 * @param[in] key Key Variable
 * @param[in] label Label Variable
 * @param[in] context Context Variable
 * @param[out] dk Derived Key Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ieee80211_kdf_sha256(const crypt_var_kdf *const key,
                                     const crypt_var_kdf *const label,
                                     const crypt_var_kdf *const context,
                                     crypt_var_kdf *const       dk);

/**
 * @brief IEEE80211 KDF SHA384
 *
 * @param[in] key Key Variable
 * @param[in] label Label Variable
 * @param[in] context Context Variable
 * @param[out] dk Derived Key Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ieee80211_kdf_sha384(const crypt_var_kdf *const key,
                                     const crypt_var_kdf *const label,
                                     const crypt_var_kdf *const context,
                                     crypt_var_kdf *const       dk);

/**
 * @brief IEEE80211 KDF SHA512
 *
 * @param[in] key Key Variable
 * @param[in] label Label Variable
 * @param[in] context Context Variable
 * @param[out] dk Derived Key Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ieee80211_kdf_sha512(const crypt_var_kdf *const key,
                                     const crypt_var_kdf *const label,
                                     const crypt_var_kdf *const context,
                                     crypt_var_kdf *const       dk);

#endif /* CRYPTO_IEEE80211_KDF_H */
