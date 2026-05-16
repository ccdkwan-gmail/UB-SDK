#ifndef UB_SDK_MMU_H
#define UB_SDK_MMU_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/utils/ub_err.h"

/**
 * @brief Allocate @p n bytes from FMEM
 *
 * @param n number of bytes to allocate
 * @return pointer to allocated buffer
 */
void *fmem_alloc(size_t n);

/**
 * @brief Free allocate FMEM pointer by @p p
 *
 * @param p pointer to allocated FMEM
 * @return error code
 *         - UB_ERR_OK on success
 *         - UB_ERR_FAILURE on failure
 */
ub_err_t fmem_free(const void *p);

#endif /* UB_SDK_MMU_H */
