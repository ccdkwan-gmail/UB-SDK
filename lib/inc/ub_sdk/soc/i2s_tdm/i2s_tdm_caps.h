#ifndef I2S_TDM_CAPS_H
#define I2S_TDM_CAPS_H

#define I2S_TDM_LL_TX_FIFO_SIZE (256)
#define I2S_TDM_LL_RX_FIFO_SIZE (256)

/* Implementation-Specific Macros, Defined by Ubilite CPU team */

#define I2S_TDM_LL_TXN_PINS_W    (0)
#define I2S_TDM_LL_TXN_CHNS_W    (3)
#define I2S_TDM_LL_TXFIFO_ADDR_W (10)
#define I2S_TDM_LL_RXN_PINS_W    (0)
#define I2S_TDM_LL_RXN_CHNS_W    (3)
#define I2S_TDM_LL_RXFIFO_ADDR_W (10)
#define I2S_TDM_LL_APB_DATA_W    (32)
#define I2S_TDM_LL_APB_ADDR_W    (IOB_I2S_TDM_SWREG_ADDR_W)
#define I2S_TDM_LL_DATA_W        (32)
#define I2S_TDM_LL_ADDR_W        (IOB_I2S_TDM_SWREG_ADDR_W)
#define I2S_TDM_LL_VER           (0x0100)

#endif /* I2S_TDM_CAPS_H */
