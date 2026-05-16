#ifndef CRYPTO_ECC_H
#define CRYPTO_ECC_H

#include "ub_sdk/crypto/bignum.h"
#include "ub_sdk/crypto/hash.h"

/**
 * @brief Allocate x, y, z for EC Point in fmem
 *
 * @param eccp_p non-pointer struct to the ecc point
 * @param len length of the coordinates
 */
#define CRYPTO_ECC_PT_ALLOC(ecc_p, len)                            \
	({                                                             \
		crypto_var_alloc(&((ecc_p)->x), CRYPTO_ECC_COORDINATE_LEN);       \
		crypto_var_alloc(&((ecc_p)->y), CRYPTO_ECC_COORDINATE_LEN);     \
		crypto_var_alloc(&((ecc_p)->z), CRYPTO_ECC_COORDINATE_LEN); \
	})

/**
 * @brief free allocated ecc point
 *
 * @param eccp_p non-pointer struct to the already allocated ecc point
 */
#define CRYPTO_ECC_PT_FREE(ecc_p) ({ crypto_var_free((&(ecc_p)->x)); crypto_var_free((&(ecc_p)->y)); crypto_var_free((&(ecc_p)->z)); })

/**
 * @brief set the value of ecc point coordinates where x.len = y.len= z.len
 *
 * @param x_p pointer to u8 x value
 * @param y_p pointer to u8 y value
 * @param z_p pointer to u8 z value
 * @param ecc_p non-pointer struct to already allocated ecc point
 */
#define CRYPTO_ECC_PT_SET(x_p, y_p, z_p, ecc_p)      \
	crypto_var_set(&((ecc_p)->x), x_p, sizeof(x_p)); \
	crypto_var_set(&((ecc_p)->y), y_p, sizeof(y_p)); \
	crypto_var_set(&((ecc_p)->z), z_p, sizeof(z_p));

#define CRYPTO_ALLOC_IF_NOT(BN_p, len)   \
	({                                   \
		if (!((BN_p)->num)) {            \
			crypto_var_alloc(BN_p, len); \
		}                                \
	})

/* HW ECC Support */
#ifdef CRYPTO_MODE_ECC_FOFX
#define crypto_ecc_fofx ub_ecc_fofx
#endif /* CRYPTO_MODE_ECC_FOFX */
#ifdef CRYPTO_MODE_ECC_AFF_MLTMOD
#define crypto_ecc_aff_mod ub_ecc_aff_mod
#endif /* CRYPTO_MODE_ECC_AFF_MLTMOD */

typedef struct crypto_ecc_point {
	crypt_mp_int x;
	crypt_mp_int y;
	crypt_mp_int z;
} crypto_ecc_point_t;

typedef struct crypto_ecc_point_compact {
	crypt_mp_int x;
	uint8_t      y_parity;
} crypto_ecc_point_compact_t;

extern crypto_ecc_point_compact_t g_c;

#define CRYPTO_ECC_POINT_DUMP(eccp_p) \
	CRYPTO_VAR_DUMP(&((eccp_p)->x));  \
	CRYPTO_VAR_DUMP(&((eccp_p)->y));  \
	CRYPTO_VAR_DUMP(&((eccp_p)->z));

#define CRYPTO_ECC_POINT_DUMP_FORCE(eccp_p) \
	CRYPTO_VAR_DUMP_FORCE(&((eccp_p)->x));  \
	CRYPTO_VAR_DUMP_FORCE(&((eccp_p)->y));  \
	CRYPTO_VAR_DUMP_FORCE(&((eccp_p)->z));

#define CRYPTO_ECC_POINT_DUMP_VERBOSE(eccp_p) \
	CRYPTO_VAR_DUMP_VERBOSE(&((eccp_p)->x));  \
	CRYPTO_VAR_DUMP_VERBOSE(&((eccp_p)->y));  \
	CRYPTO_VAR_DUMP_VERBOSE(&((eccp_p)->z));

/* ECC P-256 Constants */
extern crypt_mp_int p_c;
extern crypt_mp_int t_c;
extern crypt_mp_int e_c;
extern crypt_mp_int n_c;

extern crypt_mp_int *p_c_p;

/**
 * @brief Check if ECC Constants Initialized
 *
 * @return true Initialized
 * @return false not Initialized
 */
bool crypto_is_ecc_const_init();

/**
 * @brief Deinitialize ECC P-256 constants from frame memory
 *
 */
void crypto_ecc_deinit();

/**
 * @brief Initialize ECC P-256 Constants in FMEM
 *
 * @param init_g_const When Set to true, Initialization of g_c is performed
 * also
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_init(bool init_g_const);

/**
 * @brief Calculates f(x) = (x^3 + a*x + b) mod p
 *
 * @param[in] x: Abscissa of an EC point
 * @param[out] r: f(x) of an EC point abscissa
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_fofx(const crypt_mp_int *x, crypt_mp_int *const r);

/**
 * @brief One-Shot Calculation of f(x) = (x^3 + a*x + b) mod p
 * with init and deinit for mltmod
 *
 * @param[in] x: Abscissa of an EC point
 * @param[out] r: f(x) of an EC point abscissa
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_fofx_oneshot(const crypt_mp_int *x, crypt_mp_int *const r);

/**
 * @brief Decompress EC Point: deduce ry from gx and parity
 *
 * @param[in] g: input coordinates of EC point in affinitif system
 * @param[out] r: output coordinates of EC point in projective system
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_decom(const crypto_ecc_point_compact_t *g,
                          crypto_ecc_point_t               *r);

/**
 * @brief One-Shot Decompress EC Point: deduce ry from gx and parity
 * with init and deinit for internal mltmod
 *
 * @param[in] g: input coordinates of EC point in affinitif system
 * @param[out] r: output coordinates of EC point in projective system
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_decom_oneshot(const crypto_ecc_point_compact_t *g,
                                  crypto_ecc_point_t               *r);

ub_err_t crypto_ecc_point_dbl_init();

void crypto_ecc_point_dbl_deinit();

/**
 * @brief Calculate the coordinates of the point r, the double of the point s
 *
 * @param[in] s: input EC point
 * @param[out] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_dbl(const crypto_ecc_point_t *s,
                              crypto_ecc_point_t *const r);

/**
 * @brief One-Shot Calculation of the coordinates of the point r, the double of
 * the point s
 *
 * @param[in] s: input EC point
 * @param[out] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_dbl_oneshot(const crypto_ecc_point_t *s,
                                      crypto_ecc_point_t *const r);

ub_err_t crypto_ecc_point_add_init();

void crypto_ecc_point_add_deinit();

/**
 * @brief Calculate the coordinates of the EC point r, the sum of s and t
 *
 * @param[in] s: input EC point
 * @param[in] t: input EC point
 * @param[out] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_add(const crypto_ecc_point_t *s,
                              const crypto_ecc_point_t *t,
                              crypto_ecc_point_t *const r);

/**
 * @brief One-Shot Calculation of the coordinates of the EC point r, the sum of
 * s and t
 *
 * @param[in] s: input EC point
 * @param[in] t: input EC point
 * @param[out] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_add_oneshot(const crypto_ecc_point_t *s,
                                      const crypto_ecc_point_t *t,
                                      crypto_ecc_point_t *const r);

/**
 * @brief Calculate the coordinates of the EC point r, the affinif
 *representation of s
 *
 * @param[in] s: input EC point
 * @param[out] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_affinify(const crypto_ecc_point_t *s,
                                   crypto_ecc_point_t *const r);

/**
 * @brief One-Shot Calculation of the coordinates of the EC point r, the
 * affinif representation of s
 *
 * @param[in] s: input EC point
 * @param[out] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_affinify_oneshot(const crypto_ecc_point_t *s,
                                           crypto_ecc_point_t *const r);

ub_err_t crypto_ecc_point_mlt_init();

void crypto_ecc_point_mlt_deinit();

/**
 * @brief  One-Shot calculation of the coordinates of the EC point r, the
 * result of the multiplication of the scalar bignum k with the input EC point
 * s
 *
 * @param[in] s input EC point
 * @param[in] k input scalar bignum
 * @param[out] r output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_mlt_oneshot(const crypto_ecc_point_t *s,
                                      const crypt_mp_int       *k,
                                      crypto_ecc_point_t *const r);

/**
 * @brief  Calculation the coordinates of the EC point r, the result of the
 * multiplication of the scalar bignum k with the input EC points
 *
 * @param[in] s input EC point
 * @param[in] k input scalar bignum
 * @param[out] r output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_mlt(const crypto_ecc_point_t *s,
                              const crypt_mp_int       *k,
                              crypto_ecc_point_t *const r);

/**
 * @brief ECDH Shared Secret Generation
 * Calculate the ECDH shared secret r from the input point g and scalar k
 *
 * @param[in] g: input EC point
 * @param[in] k: input scalar bignum
 * @param[in] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_ecdh(const crypto_ecc_point_compact_t *g,
                         const crypt_mp_int               *k,
                         crypto_ecc_point_compact_t *const r);

/**
 * @brief One-Shot ECDH Shared Secret Generation
 * One-Shot calculation of the ECDH shared secret r from the input point g and
 * scalar k
 *
 * @param[in] g: input EC point
 * @param[in] k: input scalar bignum
 * @param[in] r: output EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_ecdh_oneshot(const crypto_ecc_point_compact_t *g,
                                 const crypt_mp_int               *k,
                                 crypto_ecc_point_compact_t *const r);

/**
 * @brief Check if ECC Point belongs to the curve
 *
 * @param[in] point pointer to the point to check
 * @return bool true(1) if Point belongs to the ECC Curve or false(0) if NOT
 */
bool crypto_ecc_point_is_on_curve(crypto_ecc_point_t *point);

/**
 * @brief Check if ECC Point belongs to the curve(Standalone)
 *
 * @param[in] point pointer to the point to check
 * @return bool true(1) if Point belongs to the ECC Curve or false(0) if NOT
 */
bool crypto_ecc_point_is_on_curve_oneshot(crypto_ecc_point_t *point);

/**
 * @brief Compute Simplified Shallue-Woestijne-Ulas for ecc
 *
 * @param[in] u pointer to bignum to compute for
 * @param[out] r store results into it
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_sswu(const crypt_mp_int *u, crypto_ecc_point_t *r);

/**
 * @brief ECC Affinitive Point Inverse
 *
 * @param[out] result pointer to the ecc point result
 * @param[in] point pointer to the origin ecc point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_point_inv(crypto_ecc_point_t *result,
                              crypto_ecc_point_t *point);

/**
 * @brief Transform Point from Canonical Representation into Compact
 * representation
 *
 * @param[in] ec_pt pointer to canonical EC point
 * @param[out] ec_comp_pt pointer to compact EC point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_pt_compress(crypto_ecc_point_t         *ec_pt,
                                crypto_ecc_point_compact_t *ec_comp_pt);

/**
 * @brief Generate Private and Public Key on EC P256
 *
 * @param[out] pubKey pointer to generated Public Key
 * @param[out] privKey pointer to generated Private Key
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_get_pair_keys(crypto_ecc_point_t *pubKey,
                                  crypt_mp_int       *privKey);

/**
 * @brief Perform EC Point Multiplication by Scalar then transform it from
 * projective to affinitive System
 *
 * @param[in] ec_pt Pointer to EC Generator Point
 * @param[in] scalar Scalar for Multiplication
 * @param[out] r Result Point
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_dh(const crypto_ecc_point_t *ec_pt,
                       const crypt_mp_int       *scalar,
                       crypto_ecc_point_t *const r);

/**
 * @brief Crypto ECC Point is at Infinity Checker
 *
 * @param[in] ecp Pointer to EC Point
 * @return true Input point is at infinity
 * @return false Input point is not at infinity
 */
bool crypto_ecc_pt_is_at_infinity(crypto_ecc_point_t *ecp);

/**
 * @brief Modular Multiplicative Inversion (r=(a^(-1)) mod m)
 *
 * @param[in] a Input operand bignum
 * @param[in] m modular value bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_ecc_invmod(const crypt_mp_int *a, const crypt_mp_int *m,
                           crypt_mp_int *const r);
#endif /* CRYPTO_ECC_H */
