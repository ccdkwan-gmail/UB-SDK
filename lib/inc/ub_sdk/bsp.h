#ifndef BSP_H
#define BSP_H

#include "ub_sdk/platform/common.h"

/**
 * @brief Initialize BSP
 */
void bsp_init();

/**
 * Increase RX gain
 */
void analog_rx_gain_inc(uint8_t step);

/**
 * Decrease RX gain
 */
void analog_rx_gain_dec(uint8_t step);

void analog_adi_tx_delay_update(int step);
void analog_adi_rx_delay_update(int step);
void analog_adi_set_tx_clk_data_delay(uint8_t data);
void analog_adi_set_rx_clk_data_delay(uint8_t data);
void analog_adi_bist_loopback(int xx);
void analog_adi_init();
/**
 * Auto fix RX gain
 */
void analog_rx_gain_auto();

void fmem_enable();
void datapath_enable();
void switch_to_xtal();

#endif /* BSP_H */
