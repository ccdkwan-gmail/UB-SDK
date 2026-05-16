#ifndef I2C_MASTER_TYPES_H
#define I2C_MASTER_TYPES_H

#include "ub_sdk/platform/common.h"

typedef enum {
	I2C_TRANS_READ = 0,
	I2C_TRANS_WRITE,
	I2C_TRANS_NUM
} i2c_trans_t;

typedef enum {
	I2C_INTR_CMD_FIFO_EMPTY = 0,
	I2C_INTR_DATA_FIFO_NOT_EMPTY,
	I2C_INTR_NACK_ERR,
	I2C_INTR_BUS_ERR,
	I2C_INTR_BUS_IDLE,
} i2c_intr_t;

typedef enum {
	I2C_INTR_DMA_DONE = 0,
} i2c_dmac_intr_t;

#endif /* I2C_MASTER_TYPES_H */
