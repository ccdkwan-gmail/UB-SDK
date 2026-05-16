#ifndef CRYPTO_DH_H
#define CRYPTO_DH_H

#include "ub_sdk/crypto/bignum.h"
#include "ub_sdk/crypto/me.h"

typedef enum {
	DH_GROUP_ID_5 = 0,
	DH_GROUP_ID_MAX,
} dh_group_id_t;

#define CRYPTO_DHE_GROUP_5_OPERAND_SIZE (192)

/**
 * @brief Initialize DH Constants as per Given DH Group ID
 *
 * @param group_id DH Group ID from Enumeration dh_group_id_t
 * @return ub_err_t Error Code
 */
ub_err_t crypto_dh_init(dh_group_id_t group_id);

/**
 * @brief Clean/Deinitialize DH Initialization
 *
 * @return ub_err_t Error Code
 */
ub_err_t crypto_dh_finish();

/**
 * @brief DH Private and Public Key Generation as per Initialized Group ID
 *
 * @details Crypto ME Shall also be initialized crypto_me_init()
 *
 * @param[out] priv_key
 * @param[out] pub_key
 * @return ub_err_t Error Code
 */
ub_err_t crypto_dh_pair_keys_gen(crypt_mp_int *priv_key,
                                 crypt_mp_int *pub_key);

/**
 * @brief DH Shared Secret Generation as per Initialized Group ID
 *
 * @details Crypto ME Shall also be initialized crypto_me_init()
 *
 * @param[in] priv_key Diffie-Hellman Private Key
 * @param[in] pub_key  Diffie-Hellman Public Key
 * @param[out] dh_key  Diffie-Hellman Shared Secret
 * @return ub_err_t Error Code
 */
ub_err_t crypto_dh_sharedsec_gen(crypt_mp_int *priv_key, crypt_mp_int *pub_key,
                                 crypt_mp_int *dh_key);

/**
 * @brief DH Prime Number Getter (DMEM)
 *
 * @param[in] group_id DH Group ID
 * @return crypt_mp_int* Pointer to DH Prime in DMEM or NULL if Group ID is
 * Invalid
 */
crypt_mp_int *crypto_dh_prime_get(dh_group_id_t group_id);

/**
 * @brief DH Order Number Getter (DMEM)
 *
 * @param[in] group_id DH Group ID
 * @return crypt_mp_int* Pointer to DH Order in DMEM or NULL if Group ID is
 * Invalid
 */
crypt_mp_int *crypto_dh_order_get(dh_group_id_t group_id);

/**
 * @brief Check if Public Key is Valid
 *
 * @param pub_key Public Key
 * @return true if Valid
 * @return false if Not Valid
 */
bool crypto_dh_public_key_is_valid(crypt_var_t *pub_key);

#endif /* CRYPTO_DH_H */
