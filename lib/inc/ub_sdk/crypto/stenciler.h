#ifndef STENCILER_INTERNAL_H
#define STENCILER_INTERNAL_H
#ifndef CRYPTO_STENCILER_H
#define CRYPTO_STENCILER_H

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief Buffer Stenciler as per Given Pattern
 *
 * @details if HW Stenciler is available, then it will be used
 *
 * @param[in] iv Initial Value Set on Buffer[0:7]
 * @param[in] inc Incremental Value on for Each 8B, Bytewise operation
 * @param[out] out Output Buffer
 * @return ub_err_t Error Code
 */
ub_err_t crypto_stenciler(crypt_var_t *iv, crypt_var_t *inc, crypt_var_t *out);

/**
 * @brief Buffer Zeroer
 *
 * @details if HW Zeroer is available, then it will be used
 *
 * @param var Crypto variable to be Zeroed
 * @return ub_err_t Error Code
 */
ub_err_t crypto_var_zeroer(crypt_var_t *var);

#endif /* CRYPTO_STENCILER_H */

#endif /* STENCILER_INTERNAL_H */
