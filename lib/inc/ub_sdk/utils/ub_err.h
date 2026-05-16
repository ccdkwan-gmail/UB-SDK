#ifndef UB_ERR_H
#define UB_ERR_H

#include <ub_sdk/platform/common.h>

typedef enum ub_err_e {
	UB_ERR_MIN = (-128),

	/** Operation aborted */
	UB_ERR_ABORTED,
	/** Device or entity is not found */
	UB_ERR_NOT_FOUND,
	/** Device is not initialized */
	UB_ERR_NOT_INITIALIZED,
	/** Device or response is not ready */
	UB_ERR_NOT_READY,
	/** Operation not allowed */
	UB_ERR_NOT_ALLOWED,
	/** Feature or service not supported */
	UB_ERR_UNSUPPORTED,
	/** No timer available */
	UB_ERR_NOTIMER,
	/** Frame with incorrect content */
	UB_ERR_FMT_FRM,
	/** Unexpected frame received */
	UB_ERR_UNEXP_FRM,
	/** Request queued / Waiting for callback or timeout */
	UB_ERR_QUEUED,
	/** Operation timed out */
	UB_ERR_TIMEOUT,
	/** Insufficient resources available */
	UB_ERR_NO_RESOURCES,
	/** Insufficient memory available */
	UB_ERR_NOMEM,
	/** Illegal value */
	UB_ERR_ILLEGAL_VALUE,
	/** Invalid parameter */
	UB_ERR_INVALID_PARAM,
	/** Checksum Mismatch */
	UB_ERR_CHECKSUM_MISMATCH,

	/** Generic failure */
	UB_ERR_FAILURE = (-1),

	/** No error, operation successful */
	UB_ERR_OK
} ENUM_SHORT ub_err_t;

#define UB_ERR_CHECK(err)                                              \
	do {                                                               \
		if (err != UB_ERR_OK) {                                        \
			DBGLOG_ERROR("File: %s, Line: %d, Error: %d.\n", __FILE__, \
			             __LINE__, err);                               \
		}                                                              \
	} while (0)

#define UB_ERR_CHECK_GOTO(err, lbl)                                    \
	do {                                                               \
		if (err != UB_ERR_OK) {                                        \
			DBGLOG_ERROR("File: %s, Line: %d, Error: %d.\n", __FILE__, \
			             __LINE__, err);                               \
			goto lbl;                                                  \
		}                                                              \
	} while (0)

#define UB_ERR_CHECK_NULL_PARAM(param)                                 \
	do {                                                               \
		if (!(param)) {                                                \
			DBGLOG_ERROR("%s: Invalid parameter (" #param "=NULL)!\n", \
			             __func__);                                    \
			return UB_ERR_INVALID_PARAM;                               \
		}                                                              \
	} while (0)

#endif /* UB_ERR_H */
