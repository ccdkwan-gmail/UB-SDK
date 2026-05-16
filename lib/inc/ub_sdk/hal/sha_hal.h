#ifndef SHA_HAL_H
#define SHA_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/sha/sha_caps.h"
#include "ub_sdk/soc/sha/sha_types.h"

#define RSA_LEN        (2048)
#define PKEY_LEN       (RSA_LEN >> 3)
#define HASH_LEN       (RSA_LEN >> 6)
#define HASH_LEN_WORDS (RSA_LEN >> 8)

/**
 * @brief
 *
 * @param image_len
 */
void sha_hal_reset(uint32_t image_len);

/**
 * @brief Initializes SHA USPI and DMA
 *
 * @param image_len length of the message to hash
 */
void sha_hal_init(uint32_t image_len);

/**
 * @brief Checks if SHA is done
 *
 * @return true
 * @return false
 */

bool sha_hal_is_done();

/**
 * @brief Writes to SHA register the message to be hashed
 *
 * @param sha_data SHA message
 * @param length_in_words SHA message length in words
 */
void sha_hal_data_write(uint32_t *sha_data, uint32_t length_in_words);

/**
 * @brief Reads SHA digest
 *
 * @param sha_result SHA result (digest)
 * @param length_in_words SHA digest length in words
 */
void sha_hal_get_result(uint32_t *sha_result, uint32_t length_in_words);

#endif /* SHA_HAL_H */
