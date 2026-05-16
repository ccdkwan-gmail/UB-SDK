#ifndef CRYPTO_PRF_H
#define CRYPTO_PRF_H

#include "ub_sdk/crypto/crypto.h"
#include "ub_sdk/crypto/ieee80211kdf.h"

/**
 * @brief PRF
 *
 * @param[in] key Key Variable
 * @param[in] msg message Variable
 * @param[out] dk PRF Derived Key Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_prf_hmac_sha1(const crypt_var_kdf *const key,
                              const crypt_var_kdf *const msg,
                              crypt_var_kdf *const       dk);

#endif /* CRYPTO_PRF_H */
