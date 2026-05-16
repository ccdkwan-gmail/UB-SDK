#ifndef H_CRYPTO_POLY1305_H
#define H_CRYPTO_POLY1305_H

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief  Poly_1305 : init function for poly1305 authentication algorithm ,
 *this function allocate resource for internal variable used in the algorithm
 *
 *@return ub_err_t
 */
#define CRYPTO_POLY1305_N_SIZE 17
#define CRYPTO_POLY1305_U_SIZE 24
extern const uint8_t CRYPTO_BN_U_POLY1305_CONST[CRYPTO_POLY1305_U_SIZE];
extern const uint8_t CRYPTO_BN_P_POLY1305_CONST[CRYPTO_POLY1305_N_SIZE];

#define CRYPTO_POLY1305_KEY_SIZE 32
#define CRYPTO_POLY1305_RES_SIZE 16

/**
 * @brief allocate memory resource
 * for the internal variables
 *
 * @return ub_err_t UB_ERR_OK on success
 */
ub_err_t crypto_poly1305_init();

/**
 * @brief start hash operation
 *
 * @param[in] key the hashing key [32 bytes]
 * @param[in] msg message to be hashed
 * @param[out] tag hash result [16 bytes]
 * @return ub_err_t UB_ERR_OK on success
 */
ub_err_t crypto_poly1305_start(const crypt_var_t *const key,
                               const crypt_var_t *const msg,
                               crypt_var_t *const       tag);

/**
 * @brief free all memory allocated
 * resources
 *
 * @return * void
 */
void crypto_poly1305_deinit();

/**
 * @brief init start and deinit poly1305
 *
 * @param[in] key the hashing key [32 bytes]
 * @param[in] msg message to be hashed
 * @param[out] tag hash result [16 bytes]
 * @return ub_err_t UB_ERR_OK on success
 */
ub_err_t crypto_poly1305_oneshot(const crypt_var_t *const key,
                                 const crypt_var_t *const msg,
                                 crypt_var_t *const       tag);
#endif /* H_CRYPTO_POLY1305_H */
