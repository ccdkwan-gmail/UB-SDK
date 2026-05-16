#ifndef UB_CRYPTO_MAIN_H
#define UB_CRYPTO_MAIN_H

#include "hal/crypto_lib/ub_sdk/crypto/hal/defs.h"

typedef ub_crypt_var_t crypt_var_t;

typedef enum {
	CRYPTO_ENDIANNESS_BIG,
	CRYPTO_ENDIANNESS_LITTLE
} crypto_endianness_t;

/* clang-format off */
#define CRYPTO_VAR_DUMP_FORCE(bn_p) 	DBGLOG_HEXDUMP_FORCE((bn_p)->num, (bn_p)->len)
#define CRYPTO_VAR_DUMP_CRITICAL(bn_p) 	DBGLOG_HEXDUMP_CRITICAL((bn_p)->num, (bn_p)->len)
#define CRYPTO_VAR_DUMP_ERROR(bn_p) 	DBGLOG_HEXDUMP_ERROR((bn_p)->num, (bn_p)->len)
#define CRYPTO_VAR_DUMP_WARNING(bn_p) 	DBGLOG_HEXDUMP_WARNING((bn_p)->num, (bn_p)->len)
#define CRYPTO_VAR_DUMP_INFO(bn_p) 		DBGLOG_HEXDUMP_INFO((bn_p)->num, (bn_p)->len)
#define CRYPTO_VAR_DUMP(bn_p) 			DBGLOG_HEXDUMP_DEBUG((bn_p)->num, (bn_p)->len)
#define CRYPTO_VAR_DUMP_VERBOSE(bn_p) 	DBGLOG_HEXDUMP_VERBOSE((bn_p)->num, (bn_p)->len)


 #define CRYPTO_FUN_CHK(f) 	({ \
 	_err += (f) ; \
	U_ASSERT(UB_ERR_OK==_err); \
	if(_err != UB_ERR_OK) {\
	 goto end; }\
})

/* clang-format on */

/**
 * @brief Reverse of a bignum a
 *
 * @param[in] a input bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_var_reverse(crypt_var_t *const a);

/**
 * @brief Initializes Crypto HW Engine
 *
 * @return ub_err_t Error Code
 */
ub_err_t crypto_hw_init();

/**
 * @brief allocate fmem for crypto bn and set its len
 *
 * @param[in] bn_p pointer to the crypt_var_t
 * @param[in] len length for fmem allocation and bn size
 */
void crypto_var_alloc(crypt_var_t *bn_p, size_t len);

/**
 * @brief Free crypto bn from fmem and set len to 0
 *
 * @param bn_p pointer to the bignum to be freed
 */
void crypto_var_free(crypt_var_t *bn_p);

/**
 * @brief Set crypto bn value to a defined big number
 *
 * @param[in] bn_p pointer to the crypto bn
 * @param[in] value pointer to the bignum value
 * @param[in] value_len length of the value to be copied
 */
void crypto_var_set(crypt_var_t *bn_p, uint8_t *value, size_t value_len);

/**
 * @brief Set Crypto BN Num Pointer to a specific Offset in FMEM
 *
 * @param[in] bn_p Pointer to the crypt_var_t
 * @param[in] len length for fmem allocation and bn size
 * @param[in] fmem_p Pointer to the FMEM Page
 * @param[in] offset Offset in the FMEM Page
 * @return ub_err_t Error Code
 */
ub_err_t crypto_var_assign(crypt_var_t *bn_p, size_t len, uint8_t *fmem_p,
                           size_t offset);

/**
 * @brief Reset BN Struct
 *
 * @param[in] bn_p Pointer to Bignum Struct
 */
void crypto_var_reset(crypt_var_t *bn_p);

/**
 * @brief Copy an allocated bignum to another allocated bignum
 *
 * @param [in] in Input MP Bignum to be copied from
 * @param [out] out Output MP Bignum to be copied to
 * @return ub_err_t Error Code
 */
ub_err_t crypto_var_copy(crypt_var_t *in, crypt_var_t *out);

/**
 * @brief Variable Random Value Generation
 *
 * @param[out] a Variable to Generate
 * @param[in] len Length of Randomness to do
 * @return ub_err_t Error Code
 */
ub_err_t crypto_var_random(crypt_var_t *a, size_t len);

#endif /*  UB_CRYPTO_MAIN_H */