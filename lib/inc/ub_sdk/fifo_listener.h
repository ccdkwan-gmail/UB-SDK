/**
 * @file fifo_listener.h
 * @author Najib KHEIREDDINE (nkheireddine@ubilite.com)
 * @brief
 * @version 0.1
 * @date 2024-01-04
 *
 * @copyright Copyright (c) 2024
 *
 */

#ifndef FIFO_LISTENER_H
#define FIFO_LISTENER_H

typedef struct fifo_th_t fifo_th_t;

typedef void (*fifo_handler_t)(void *me, fifo_th_t *fifo);

typedef struct {
	void          *me;
	fifo_handler_t handle;
} fifo_listener_t;

static inline void fifo_listener_ctor(fifo_listener_t *me, void *listener,
                                      fifo_handler_t cb)
{
	if (!me) {
		return;
	}
	me->me     = listener;
	me->handle = cb;
}

static inline void fifo_listener_notify(fifo_listener_t *me, fifo_th_t *fifo)
{
	if (me == NULL) {
		return;
	}
	if (me->handle == NULL) {
		return;
	}
	if (fifo == NULL) {
		return;
	}

	me->handle(me->me, fifo);
}

#endif /* FIFO_LISTENER_H */
