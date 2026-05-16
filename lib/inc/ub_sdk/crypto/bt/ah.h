#ifndef H_CRYPTO_AH_H
#define H_CRYPTO_AH_H

/* HA Specifications */
#define CRYPTO_BT_AH_KEY_LEN (16)
#define CRYPTO_BT_AH_R_LEN   (3)
#define CRYPTO_BT_AH_RSL     (3)

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief Random address hash function : allocate resource for the internal
 * variable used in the algorithm ( the r_prime , cipher_result )
 *
 * @return ub_err_t
 */
ub_err_t crypto_bt_ah_init();

/**
 * @brief   Random address hash function : free all allocated internal variable
 *
 * @return ub_err_t
 */
ub_err_t crypto_bt_ah_finish();

/**
 * @brief   Random address hash function : start the operation and get the
 * result ah
 *
 * @param key  key ; size = 16 bytes
 * @param r    random variable ; size = 3 bytes
 * @param ah   the result ah ; size = 3 bytes
 * @return ub_err_t
 */
ub_err_t crypto_bt_ah_start(crypt_var_t const *const key,
                            crypt_var_t const *const r, crypt_var_t *const ah);

/**
 * @brief  Random address hash function : in oneshot
 *
 * @param key  key ; size = 16 bytes
 * @param r    random variable ; size = 3 bytes
 * @param ah   the result ah ; size = 3 bytes
 * @return ub_err_t
 */
ub_err_t crypto_bt_ah_oneshot(const crypt_var_t *const key,
                              const crypt_var_t *const r,
                              crypt_var_t *const       ah);
#endif /* H_CRYPTO_AH_H */
