/**
 * @file FIFO_TH.h
 * @author Najib KHEIREDDINE (nkheireddine@ubilite.com)
 * @brief
 * @version 0.1
 * @date 2022-11-21
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef FIFO_TH_H
#define FIFO_TH_H

#include "ub_sdk/FIFO.h"

#include "fifo_listener.h"
#include "fifo_th_log.h"

typedef struct fifo_th_t {
	struct fifo_descriptor super;
	uint16_t               push_mark;
	uint16_t               pop_mark;
	fifo_listener_t       *push_listner;
	fifo_listener_t       *pop_listner;

#if FIFO_LOG_EN /* FIXME put it in kconfig */
	fifo_th_log_t log;
#endif /* FIFO_LOG_EN */

} fifo_th_t;

/**
 * @brief Creates a statically allocated FIFO buffer with push/pop marks.
 *
 * @param me The pointer to the structure holding FIFO data
 * @param buff Pointer to the memory used to store actual fifo items
 * @param count number of items
 * @param size item size
 * @return fifo_th_t*
 */
fifo_th_t *fifo_th_ctor(fifo_th_t *me, void *buff, uint16_t count,
                        uint8_t size);

/**
 * @brief Adds one item to the FIFO buffer
 *
 * This function writes an item to the fifo buffer back. This function affects
 * the write pointer and the stored items counter.
 *
 * @param fifo Pointer to a fifo_descriptor structure.
 * @param item Pointer to a location that holds data to be written to the fifo
 * buffer.
 *
 * @return  Returns true if there is space in the FIFO to add the item. If the
 * buffer is full and no data can be copied it returns false. It calls one of
 * the fifo push events if it respect the conditions
 */
bool fifo_th_add(fifo_th_t *me, const void *item);

/**
 * @brief Obtains one item from the FIFO buffer.
 *
 * This function reads an item from the fifo buffer front. This function
 * affects the read pointer and the stored items counter.
 *
 * The number of bytes to be copied to the provided buffer was defined when the
 * fifo buffer was created with the function fifo_create() (size parameter).
 *
 * @param fifo Pointer to a fifo_descriptor structure.
 * @param item Pointer to a location to hold the data read from the fifo
 * buffer, this buffer should be sized appropiately to accomodate the data.
 *
 * @return  Returns true if there is data available on the fifo buffer to be
 * copied, if the buffer is empty and no data can be read this returns false.
 * It calls one of the fifo pop events if it respect the conditions
 */
bool fifo_th_get(fifo_th_t *me, void *item);

/**
 * @brief Obtains one item from the FIFO buffer.
 *
 * This function reads an item from the fifo buffer front. This function
 * doesn't affects the read pointer and the stored items counter.
 *
 * The number of bytes to be copied to the provided buffer was defined when the
 * fifo buffer was created with the function fifo_create() (size parameter).
 *
 * @param fifo Pointer to a fifo_descriptor structure.
 * @param item Pointer to a location to hold the data read from the fifo
 * buffer, this buffer should be sized appropiately to accomodate the data.
 *
 * @return  Returns true if there is data available on the fifo buffer to be
 * copied, if the buffer is empty and no data can be read this returns false.
 */
bool fifo_th_read(fifo_th_t *me, void *item);

/**
 * @brief Pops one item from the FIFO buffer.
 *
 * This function pops an item from the fifo buffer front. This function
 * doesn't affects the read pointer and the stored items counter if failed.
 *
 * @param fifo Pointer to a fifo_descriptor structure.
 *
 * @return  Returns false if fifo is empty and true if not empty. It calls one
 * of the fifo pop events if it respect the conditions
 */
bool fifo_th_pop(fifo_th_t *me);

/**
 * @brief Checks if the FIFO is full.
 *
 * Check if it can accept one item at least.
 *
 * @param fifo Pointer to a fifo_th_descriptor structure.
 *
 * @return This function returns true if the buffer is full, false otherwise.
 */
bool fifo_th_is_full(fifo_th_t *me);

/**
 * @brief Checks if the FIFO is empty.
 *
 * Check if the buffer has no data stored in it.
 *
 * @param fifo Pointer to a fifo_th_descriptor structure.
 *
 * @return This function returns true if the buffer is empty, false otherwise.
 */
bool fifo_th_is_empty(fifo_th_t *me);

/**
 * @brief Returns how many items still free in the FIFO
 *
 * @param fifo  Pointer to a fifo_descriptor structure.
 * @return This function returns the number of free items in the FIFO.
 */
size_t fifo_th_free_items_get(fifo_th_t *me);

/**
 * @brief  Returns how many stored items in the FIFO.
 *
 * @param fifo  Pointer to a fifo_descriptor structure.
 * @return Returns how many stored items in the FIFO.
 */
size_t fifo_th_items_level(fifo_th_t *me);

/**
 * @brief Returns how many stored bytes in the FIFO
 *
 * @param fifo Pointer to a fifo_descriptor structure.
 * @return Returns how many stored bytes in the FIFO
 */
size_t fifo_th_level(fifo_th_t *me);

/**
 * @brief Returns how many elements the FIFO can contain
 *
 * @param fifo Pointer to a fifo_descriptor structure.
 * @return Returns how many elements the FIFO can contain
 */
uint16_t fifo_th_capacity(fifo_th_t *me);

/**
 * @brief Sets a empty to not empty listener
 *
 * @param me Pointer to a fifo_th_t structure.
 * @param listener Pointer to the listener of empty to not empty event
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_e2ne_set(fifo_th_t *me, fifo_listener_t *listener);

/**
 * @brief Remove the empty to not empty listener
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_e2ne_release(fifo_th_t *me);

/**
 * @brief Sets a full to not full listener
 *
 * @param me Pointer to a fifo_th_t structure.
 * @param listener Pointer to the listener of full to not full event
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_f2nf_set(fifo_th_t *me, fifo_listener_t *listener);

/**
 * @brief Remove the empty to not empty listener
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_f2nf_release(fifo_th_t *me);

/**
 * @brief Sets a listener to a push mark
 *
 * @param me Pointer to a fifo_th_t structure.
 * @param idx the index where the listener should be notified
 * @param listener Pointer to the listener of reaching a push mark event
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_push_mark_set(fifo_th_t *me, uint8_t idx,
                           fifo_listener_t *listener);

/**
 * @brief Remove the push mark listener
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_push_mark_release(fifo_th_t *me);

/**
 * @brief Sets a listener to a pop mark
 *
 * @param me Pointer to a fifo_th_t structure.
 * @param idx the index where the listener should be notified
 * @param listener Pointer to the listener of reaching a pop mark event
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_pop_mark_set(fifo_th_t *me, uint8_t idx,
                          fifo_listener_t *listener);

/**
 * @brief Remove the pop mark listener
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_pop_mark_release(fifo_th_t *me);

/**
 * @brief Remove the listener of empty to empty event
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_release_e2ne(fifo_th_t *me);

/**
 * @brief Remove the listener of full to full event
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_release_f2nf(fifo_th_t *me);

/**
 * @brief Remove the listener of push mark event
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_release_push_mark(fifo_th_t *me);

/**
 * @brief Remove the listener of pop mark event
 *
 * @param me Pointer to a fifo_th_t structure.
 * @return true if SUCCESS
 * @return false if FAILED
 */
bool fifo_th_release_pop_mark(fifo_th_t *me);

#endif /* FIFO_TH_H */
