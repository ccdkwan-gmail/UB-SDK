#ifndef CRYPTO_ECDSA_H
#define CRYPTO_ECDSA_H
#include "ub_sdk/platform/common.h"

#include "ub_sdk/crypto/ecc.h"

/**
 * @brief ECDSA Generation as per given Hash Variant
 *
 * @param[in] hash_variant Hash Variant
 * @param[in] d Private Key
 * @param[in] m Message to be signed
 * @param[out] r First Part of the Signature (Public-Key)
 * @param[out] s  Second Part of the Signature (Signed Message)
 * @return ub_err_t Error Code, UB_ERR_NOMEM When allocatin fails,
 * UB_ERR_FAILURE for input error, UB_ERR_OK for Success
 */
ub_err_t crypto_ecdsa_sig_gen(crypto_hash_variant_t hash_variant,
                              crypt_var_t *d, crypt_var_t *m,
                              crypto_ecc_point_compact_t *r, crypt_var_t *s);

#endif /* CRYPTO_ECDSA_H */
