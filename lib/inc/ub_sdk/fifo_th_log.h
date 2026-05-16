/**
 * @file fifo_th_log.h
 * @author Najib KHEIREDDINE (nkheireddine@ubilite.com)
 * @brief
 * @version 0.1
 * @date 2025-03-20
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef FIFO_TH_LOG_H
#define FIFO_TH_LOG_H

#define FIFO_LOG_EN (0)

#if FIFO_LOG_EN /* FIXME put it in kconfig */

#include "ub_sdk/platform/common.h"

typedef enum fifo_log_action_status_e {
	FIFO_LOG_ACTION_SUCCESS,
	FIFO_LOG_ACTION_FAIL,
} fifo_log_action_status_e;

#define FIFO_TH_LOG_BUFF_SIZE     (50)
#define FIFO_TH_LOG_ASSERT_NONE   (0)
#define FIFO_TH_LOG_ASSERT_SHORT  (1)
#define FIFO_TH_LOG_ASSERT_LONG   (2)
#define FIFO_TH_LOG_ASSERT_METHOD (FIFO_TH_LOG_ASSERT_LONG)

typedef struct fifo_th_log_t {
	uint8_t buff_size;

	uint8_t                  push_idx;
	uint32_t                 push_cntr;
	uint32_t                 push_cntr_pass;
	uint32_t                 push_cntr_fail;
	uint32_t                 pushed_item[FIFO_TH_LOG_BUFF_SIZE];
	fifo_log_action_status_e pushed_item_status[FIFO_TH_LOG_BUFF_SIZE];
	uint32_t                 pushers[FIFO_TH_LOG_BUFF_SIZE];

	uint8_t                  pop_idx;
	uint32_t                 pop_cntr;
	uint32_t                 pop_cntr_pass;
	uint32_t                 pop_cntr_fail;
	uint32_t                 poped_item[FIFO_TH_LOG_BUFF_SIZE];
	fifo_log_action_status_e poped_item_status[FIFO_TH_LOG_BUFF_SIZE];
	uint32_t                 getters[FIFO_TH_LOG_BUFF_SIZE];
} fifo_th_log_t;

void fifo_th_log_ctor(fifo_th_log_t *me, uint8_t size);
// void fifo_th_log_add(fifo_th_log_t *me, uint32_t fbuf);
// void fifo_th_log_pop(fifo_th_log_t *me);

static inline void fifo_th_log_add(fifo_th_log_t *me, uint32_t fbuf)
{
	register uint32_t caller asm("ra");
	// U_ASSERT(me);
	me->push_cntr++;
	me->push_idx                  = (me->push_idx + 1) % FIFO_TH_LOG_BUFF_SIZE;
	me->pushed_item[me->push_idx] = fbuf;
	me->pushers[me->push_idx]     = caller;
}

static inline void fifo_th_log_pop(fifo_th_log_t *me)
{
	register uint32_t caller asm("ra");
	// U_ASSERT(me);
	me->pop_cntr++;
	me->pop_idx              = (me->pop_idx + 1) % FIFO_TH_LOG_BUFF_SIZE;
	me->getters[me->pop_idx] = caller;
}

void fifo_th_log_print(fifo_th_log_t *me);

#if FIFO_TH_LOG_ASSERT_METHOD == FIFO_TH_LOG_ASSERT_NONE
#define FIFO_TH_LOG_ASSERT(...) ((void)0)

#elif FIFO_TH_LOG_ASSERT_METHOD == FIFO_TH_LOG_ASSERT_SHORT
#define FIFO_TH_LOG_ASSERT(me) \
	({ U_ASSERT((me)->push_cntr_pass >= (me)->pop_cntr_pass); })

#elif FIFO_TH_LOG_ASSERT_METHOD == FIFO_TH_LOG_ASSERT_LONG
#define FIFO_TH_LOG_ASSERT(me)                                 \
	({                                                         \
		if ((me)->push_cntr_pass < (me)->pop_cntr_pass) {      \
			if (((me)->pop_cntr_pass - (me)->push_cntr_pass) < \
			    (me)->buff_size) {                             \
				fifo_th_log_print(me);                         \
				U_ASSERT(0);                                   \
			}                                                  \
		}                                                      \
	})
#else
#error "WRONG FIFO ASSERT METHOD"
#endif /* FIFO_TH_LOG_ASSERT_EN */

#define FIFO_TH_LOG_PUSH_UPDATE_CNTR(me, status)           \
	({                                                     \
		(me)->pushed_item_status[(me)->push_idx] = status; \
		if (status == FIFO_LOG_ACTION_FAIL) {              \
			(me)->push_cntr_fail++;                        \
		} else {                                           \
			(me)->push_cntr_pass++;                        \
		}                                                  \
	})

#define FIFO_TH_LOG_POP_UPDATE_CNTR(me, item, status)               \
	({                                                              \
		uint32_t *_item_p                       = (uint32_t *)item; \
		(me)->poped_item_status[(me)->push_idx] = status;           \
		if (status == FIFO_LOG_ACTION_FAIL) {                       \
			(me)->poped_item[(me)->pop_idx] = 0;                    \
			(me)->pop_cntr_fail++;                                  \
		} else {                                                    \
			U_ASSERT(_item_p);                                      \
			(me)->poped_item[(me)->pop_idx] = *_item_p;             \
			(me)->pop_cntr_pass++;                                  \
		}                                                           \
	})

#else

#define fifo_th_log_ctor(...)             ((void)0)
#define fifo_th_log_add(...)              ((void)0)
#define fifo_th_log_pop(...)              ((void)0)
#define FIFO_TH_LOG_ASSERT(...)           ((void)0)
#define FIFO_TH_LOG_PUSH_UPDATE_CNTR(...) ((void)0)
#define FIFO_TH_LOG_POP_UPDATE_CNTR(...)  ((void)0)

#endif /* FIFO_LOG_EN */
#endif /* FIFO_TH_LOG_H */
