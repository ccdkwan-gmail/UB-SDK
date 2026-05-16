#ifndef CRYPTO_BIGNUM_H
#define CRYPTO_BIGNUM_H

#include "ub_sdk/crypto/crypto.h"

#define crypt_mp_int ub_mp_int

#define CRYPTO_MP_PRIME_SIZE  128
#define CRYPTO_BN_DIV_MAX_LEN 128

/* Updates the used count to exclude leading zeros.
 *
 * Assumes a is not NULL.
 *
 * @param  [in]  a  crypt_mp_int integer to update.
 */
#define UB_clamp(a)                                               \
	do {                                                          \
		int ii;                                                   \
		for (ii = a->len - 1; ii >= 0 && a->num[ii] == 0; ii--) { \
		}                                                         \
		a->len = ii + 1;                                          \
	} while (0)

/**
 * @brief Convert to integer (RFC6979 section 2.3)
 *
 * @param[in] a input bignum
 * @param[out] r output bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_bits2int(const crypt_mp_int *const a,
                            crypt_mp_int *const       r);

/**
 * @brief Convert bitstring to octets (RFC6979 section 2.3)
 *
 * @param[in] a input bignum
 * @param[out] r output bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_bits2oct(const crypt_mp_int *const a,
                            crypt_mp_int *const       r);

/**
 * @brief check the operand of minimum value min(a,b)
 *
 * @param a First Operand of MIN
 * @param b Second Operand of MIN
 * @return ub_mp_int* pointer to the minimal operand
 */
crypt_mp_int *crypto_bn_min(const crypt_mp_int *const a,
                            const crypt_mp_int *const b);

/**
 * @brief Multi-Precision Subtraction Operation  ( r = a-b )
 *
 * @param a First Operand of SUB
 * @param b Second Operand of SUB
 * @param r Result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_add(const crypt_mp_int *const a,
                       const crypt_mp_int *const b, crypt_mp_int *const r);
ub_err_t crypto_bn_add_int(const crypt_mp_int *const a, uint32_t num_int,
                           crypt_mp_int *const r);
/**
 * @brief Multi-Precision Addition Operation  ( r = a+b )
 *
 * @param a First Operand of ADD
 * @param b Second Operand of ADD
 * @param r Result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_sub(const crypt_mp_int *const a,
                       const crypt_mp_int *const b, crypt_mp_int *const r);
ub_err_t crypto_bn_sub_int(const crypt_mp_int *const a, uint32_t num_int,
                           crypt_mp_int *const r);
/**
 * @brief Multi-Precision Multiplication Operation  ( r = a*const b )
 *
 * @param a First Operand of MLT
 * @param b Second Operand of MLT
 * @param r Result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mlt(const crypt_mp_int *const a,
                       const crypt_mp_int *const b, crypt_mp_int *const r);

/**
 * @brief Bignum Modular Operation (a mod m)
 *
 * @param[in] a left hand side input bignum
 * @param[in] m modular input bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mod(const crypt_mp_int *const a,
                       const crypt_mp_int *const m, crypt_mp_int *const r);

/**
 * @brief Initialize Modular Subtraction Operation
 *
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_submod_init();

/**
 * @brief Deinitialize Modular Subtraction Operation
 *
 */
void crypto_bn_submod_deinit();

/**
 * @brief Multi-Precision Modular Subtraction Operation ( r = (a-b) mod m )
 *
 * @param[in] a First Operand of SUBMOD
 * @param[in] b Second Operand of SUBMOD
 * @param[in] m Modular Value
 * @param[out] r Result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_submod(const crypt_mp_int *const a,
                          const crypt_mp_int *const b,
                          const crypt_mp_int *const m, crypt_mp_int *const r);

/**
 * @brief One-Shot Modular Subtraction Operation ((a-b) mod m)
 * With Init and Deinit
 *
 * @param[in] a left hand side operand bignum
 * @param[in] b right hand side operand bignum
 * @param[in] m modular value bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_submod_oneshot(const crypt_mp_int *const a,
                                  const crypt_mp_int *const b,
                                  const crypt_mp_int *const m,
                                  crypt_mp_int *const       r);
/**
 * @brief Multi-Precision Modular Addition Operation ( r = (a+b) mod m )
 *
 * @param[in] a First Operand of ADDMOD
 * @param[in] b Second Operand of ADDMOD
 * @param[in] m Modular Value
 * @param[out] r Result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_addmod(const crypt_mp_int *const a,
                          const crypt_mp_int *const b,
                          const crypt_mp_int *const m, crypt_mp_int *const r);

/**
 * @brief Multi-Precision Modular Doubling Operation ( r = (2*const a) mod m )
 *
 * @param[in]  a Input Operand of DBLMOD
 * @param[in]  m Modular Value
 * @param[out] r Result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mlt2mod(const crypt_mp_int *const a,
                           const crypt_mp_int *const m, crypt_mp_int *const r);

/**
 * @brief Modular Tripling (Multiplication by 3) Operation ((3*const a) mod m)
 *
 * @param[in] a Input operand bignum
 * @param[in] m modular value bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mlt3mod(const crypt_mp_int *const a,
                           const crypt_mp_int *const m, crypt_mp_int *const r);

/**
 * @brief Modular Quadrupling (Multiplication by 4) Operation ((4*const a) mod
 * m)
 *
 * @param[in] a Input operand bignum
 * @param[in] m modular value bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mlt4mod(const crypt_mp_int *const a,
                           const crypt_mp_int *const m, crypt_mp_int *const r);

/**
 * @brief Multi-Precision Modular Octupling Operation ( r = (8*const a) mod m )
 *
 * @param[in] a Input Operand of OCTMOD
 * @param[in] m Modular Value
 * @param[out] r Result
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mlt8mod(const crypt_mp_int *const a,
                           const crypt_mp_int *const m, crypt_mp_int *const r);
/**
 * @brief function for mapping between modulo m and u for barret for some value
 *
 * @param m  modulo
 * @return crypt_mp_int*  um
 */
crypt_mp_int *crypto_bn_barret_m_to_um(const crypt_mp_int *const m);

/**
 * @brief Initialize Barrett Reduction
 *
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_barret_init();

/**
 * @brief Deinitialize Barrett Reduction
 *
 */
void crypto_bn_barret_deinit();

/**
 * @brief Barrett Reduction Operation (k = g mod m)
 *
 * @param[in] g Input operand bignum
 * @param[in] m modular value bignum
 * @param[out] k result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_barret(const crypt_mp_int *const g,
                          const crypt_mp_int *const m,
                          const crypt_mp_int *const u, crypt_mp_int *const k);

/**
 * @brief One-Shot Barrett Reduction Operation (k = g mod m)
 * with init and deinit
 *
 * @param[in] g Input operand bignum
 * @param[in] m modular value bignum
 * @param[out] k result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_barret_oneshot(const crypt_mp_int       *g,
                                  const crypt_mp_int *const m,
                                  const crypt_mp_int       *u,
                                  crypt_mp_int *const       k);

/**
 * @brief Initialize Modular Multiplication
 *
 * @return ub_err_t error code
 */
ub_err_t crypto_bn_mltmod_init();

/**
 * @brief Deinitialize Modular Multiplication
 *
 */
void crypto_bn_mltmod_deinit();

/**
 * @brief Modular Multiplication Operation ((a*const b) mod m)
 * ! support only 32 bytes length
 * @param[in] a First operand bignum
 * @param[in] b Second operand bignum
 * @param[in] m modular value bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mltmod(const crypt_mp_int *const a,
                          const crypt_mp_int *const b,
                          const crypt_mp_int *const m, const crypt_mp_int *um,
                          crypt_mp_int *const r);

/**
 * @brief One-Shot Modular Multiplication Operation ((a*const b) mod m)
 * Init and Deinit are included
 *
 * @param[in] a First operand bignum
 * @param[in] b Second operand bignum
 * @param[in] m modular value bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_mltmod_oneshot(const crypt_mp_int *const a,
                                  const crypt_mp_int *const b,
                                  const crypt_mp_int *const m,
                                  crypt_mp_int *const       r);

/**
 * @brief P256 Modular Square Root Operation (r=(x^(1/2)) mod P256)
 *
 * @param[in] x Input operand bignum
 * @param[out] r result bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_sqrt(const crypt_mp_int *x, crypt_mp_int *const r);

/**
 * @brief Right Shift a by n bits (r = a >> n)
 *
 * @param[in] a MP Int to shift.
 * @param[in] n Number of bits to shift.
 * @param[out] r MP Int to store result in.
 */
ub_err_t crypto_bn_rshb(crypt_mp_int *const a, int n, crypt_mp_int *const r);

/**
 * @brief Compute the Legendre symbol (a/p)
 *
 * @param[in] num Bignum
 * @param[in] prime Bignum
 * @return int8_t Legendre symbol -1,0,1 on success; -2 on calculation failure
 */
int8_t crypto_bn_legendre(crypt_mp_int *num, crypt_mp_int *prime);

/**
 * @brief Gennerate 32 bytes random number bignum
 *
 * @param[out] result bignum where results will be stored in
 * @return ub_err_t returns UB_ERR_FAILURE if there is or UB_ERR_OK if
 * successful
 */
ub_err_t crypto_bn_rand_32(crypt_mp_int *result);

/**
 * @brief check if bignum is equal to one [LSB==a[0]]
 *
 * @param[in] a pointer to the bignum to check
 * @return true if bignum is equal to one
 * @return false if bignum is not equal to one
 */
bool crypto_bn_is_one(crypt_mp_int *const a);

/**
 * @brief Check if MP Int is Zeroes
 *
 * @param[in] a MP Int to check
 * @return true if is zeroes
 * @return false if not equal to zeroes
 */
bool crypto_bn_is_zeroes(crypt_mp_int *const a);

/**
 * @brief MP Bignum Zeroer
 *
 * @param[in] a Pointer to MP Bignum
 * @return ub_err_t Error Code
 */
ub_err_t crypto_bn_zeroer(crypt_mp_int *const a);

/**
 * @brief SW Based MP Int Compare
 *
 * @param[in] a Operand A
 * @param[in] b Operand B
 * @return int8_t -1: A<B, 0: A=B, 1: A>B
 */
int8_t crypto_bn_cmp_sw(crypt_mp_int *const a, crypt_mp_int *const b);

/**
 * @brief SW/HW Based MP Int Compare
 *
 * @note Recommended to be used
 *
 * @details If Sum of Both Operands Lengths is less than HW Fifo Size, will use
 * HW Based Solution otherwise SW Based Solution
 *
 * @param[in] a Operand A
 * @param[in] b Operand B
 * @return int8_t -1: A<B, 0: A=B, 1: A>B
 */
int8_t crypto_bn_cmp(const crypt_mp_int *const a, const crypt_mp_int *const b);

int8_t crypto_bn_cmp_int(const crypt_mp_int *const a, const uint32_t num_int);

/**
 * @brief Shift a right by s bits into r: r = a >> s
 *
 * @param  [in]   a  SP integer to shift.
 * @param  [in]   s  Number of bits to shift.
 * @param  [out]  r  SP integer to store result in.
 * @return ub_err_t
 */
ub_err_t crypto_bn_shift_r(const crypt_var_t *const a, uint16_t s,
                           crypt_var_t *const r);

/**
 * @brief Shift a left by s bits into r: r = a << s
 *
 * @param  [in]   a  SP integer to shift.
 * @param  [in]   s  Number of bits to shift.
 * @param  [out]  r  SP integer to store result in.
 * @return ub_err_t
 */
ub_err_t crypto_bn_shift_l(const crypt_var_t *const a, uint16_t s,
                           crypt_var_t *const r);

ub_err_t crypto_bn_div_mod(const crypt_mp_int *const a,
                           const crypt_mp_int *const b, crypt_mp_int *q,
                           crypt_mp_int *const r);

ub_err_t crypto_bn_invmod(crypt_mp_int *const a, crypt_mp_int *const m,
                          crypt_mp_int *const r);

ub_err_t crypto_bn_gcd(const crypt_mp_int *const a,
                       const crypt_mp_int *const b, crypt_mp_int *const res);

/**
 * @brief 	function generate random value in field m / mz
 *
 * @param a bn value to be generated
 * @param _g  bn intermediate buffer to compute gcd
 * @param m bn value of modulo field
 * @return * ub_err_t
 */
ub_err_t crypto_bn_get_val_z_mz(crypt_mp_int *const a, crypt_mp_int *const _g,
                                const crypt_mp_int *const m);

/**
 * @brief initialize the generate prime number
 * by allocating the necessary internal variables
 *
 * @param size_bits size in bits of prime number
 * @return * ub_err_t
 */
ub_err_t crypto_bn_generate_prime_init(int size_bits);

/**
 * @brief free all allocated variables
 *
 * @return * void
 */
void crypto_bn_generate_prime_deinit();

/**
 * @brief generate prime number
 *
 * @param a  bn value to be generated
 * @param size_bits bit length for generated prime
 * @return * ub_err_t
 */
ub_err_t crypto_bn_generate_prime(crypt_mp_int *const a, int size_bits);

#endif /* CRYPTO_BIGNUM_H */
