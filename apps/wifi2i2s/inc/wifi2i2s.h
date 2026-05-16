#ifndef WIFI2I2S_H_H
#define WIFI2I2S_H_H

#include "ub_sdk/config/active_config.h"

#define WIFI2I2S_TCP_PORT (60001)
#define WIFI2I2S_FIFO_SIZE (25)
#define WIFI2I2S_FIFO_THRE (15)

/**
 * Define this macro to enable a version of the application where a sample data
 * of (currently) 256-bytes of 0x01 then 256-bytes of 0x02....etc until 0x0a is
 * sent over I2S each will a DMA transfer without Wi-Fi or any dependencies.
 */
#define WIFI2I2S_PATTERN_TEST

void wifi2i2s_init();

void wifi2i2s_start();

void wifi2i2s_deinit();

#endif /* WIFI2I2S_H_H */
