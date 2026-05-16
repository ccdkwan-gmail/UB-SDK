#ifndef UBI_ASSERT_H
#define UBI_ASSERT_H

#include "ub_sdk/platform/cpu_util.h"
#include "ub_sdk/platform/cpu_isr.h"

#include "ub_sdk/config/active_config.h"

#define UBI_ASSERT_MSG_EN   (0)
#define UBI_ASSERT_CHECK_EN (1)

/**
 * @brief Ubilite assertion function
 *
 * @param func current function name
 * @param line current line
 * @param fmt message format
 * @param ... message arguments
 */
void ubi_assert(char const *const func, int const line, char *fmt, ...);

#ifdef BLOCK
#define FNAME BLOCK
#else
#define FNAME __FILE__
#endif

#if CONFIG_ASSERT_EN && !defined(U_RELEASE)

#define _ubi_intr_dis() cpu_disable_global_intr()

#if UBI_ASSERT_MSG_EN
#define _ubi_assert ubi_assert
#else /* UBI_ASSERT_MSG_EN false */
#define _ubi_assert(_f, _l, ...) ubi_assert(_f, _l, NULL)
#endif /* UBI_ASSERT_MSG_EN */

#define _ubi_stuck() while (1)

#else

#define _ubi_intr_dis()  ((void)0)
#define _ubi_assert(...) ((void)0)
#define _ubi_stuck()     ((void)0)

#endif

/**
 * @brief Assert that test_ is true
 * @param test_ test that should be true
 * @param ... message arguments
 */
#define U_ASSERT(test_, ...)                             \
	({                                                   \
		if (test_) {                                     \
			(void)0;                                     \
		} else {                                         \
			_ubi_intr_dis();                             \
			_ubi_assert(FNAME, __LINE__, ""__VA_ARGS__); \
			_ubi_stuck();                                \
		}                                                \
	})

#if UBI_ASSERT_CHECK_EN

/**
 * @brief Assert that test_ is true
 * @param test_ test that should be true
 * @param ... message arguments
 */
#define U_ASSERT_COND(test_, ...)                        \
	({                                                   \
		bool cond_ = test_;                              \
		if (cond_) {                                     \
			(void)0;                                     \
		} else {                                         \
			_ubi_intr_dis();                             \
			_ubi_assert(FNAME, __LINE__, ""__VA_ARGS__); \
			_ubi_stuck();                                \
		}                                                \
		cond_;                                           \
	})

/**
 * @brief Assert that test_ is true, else return (exit function)
 * @param test_ test that should be true
 * @param ... message arguments
 */
#define U_ASSERT_EXIT(test_, ...)                        \
	{                                                    \
		if (test_) {                                     \
			(void)0;                                     \
		} else {                                         \
			_ubi_intr_dis();                             \
			_ubi_assert(FNAME, __LINE__, ""__VA_ARGS__); \
			_ubi_stuck();                                \
			return;                                      \
		}                                                \
	}

/**
 * @brief Assert that test_ is true, else return ret_
 * @param test_ test that should be true
 * @param ret_ value to return
 * @param ... message arguments
 */
#define U_ASSERT_RET(test_, ret_, ...)                   \
	{                                                    \
		if (test_) {                                     \
			(void)0;                                     \
		} else {                                         \
			_ubi_intr_dis();                             \
			_ubi_assert(FNAME, __LINE__, ""__VA_ARGS__); \
			_ubi_stuck();                                \
			return ret_;                                 \
		}                                                \
	}

/**
 * @brief Assert that test_ is true, else return ret_
 * @param test_ test that should be true
 * @param lbl_ label to go to
 * @param ... message arguments
 */
#define U_ASSERT_GOTO(test_, lbl_, ...)                  \
	{                                                    \
		if (test_) {                                     \
			(void)0;                                     \
		} else {                                         \
			_ubi_intr_dis();                             \
			_ubi_assert(FNAME, __LINE__, ""__VA_ARGS__); \
			_ubi_stuck();                                \
			goto lbl_;                                   \
		}                                                \
	}

#else /* UBI_ASSERT_CHECK_EN */

#define U_ASSERT_COND(test_, ...)       (test_)
#define U_ASSERT_EXIT(test_, ...)       ((void)0)
#define U_ASSERT_RET(test_, ret_, ...)  ((void)0)
#define U_ASSERT_GOTO(test_, lbl_, ...) ((void)0)

#endif /* UBI_ASSERT_CHECK_EN */

#endif /* UBI_ASSERT_H */
