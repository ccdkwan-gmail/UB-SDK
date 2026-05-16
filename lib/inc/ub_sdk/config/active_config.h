#ifndef ACTIVE_CONFIG_H
#define ACTIVE_CONFIG_H

#include "ub_sdk/config/mib_config.h"

#if !CONFIG_ASSERT_EN
#define Q_NASSERT
#endif

/* QP lib flags */
#if CONFIG_QSPY_EN
#define Q_SPY
#endif
#ifdef Q_SPY
#define Q_SPY_EN    true
#define Q_RX_SPY_EN false
#else
#define Q_SPY_EN    false
#define Q_RX_SPY_EN false
#endif

#if (CONFIG_HW_PRESENT_EN &&                                           \
     (CONFIG_UART_CMD_EN || CONFIG_HOST_UB_UART_EN || !defined(U_RELEASE) || \
      Q_SPY_EN || CONFIG_HOST_AT_UART_EN))
#define UART_EN true
#else
#define UART_EN false
#endif

#if UART_EN
#define PRINTF_EN      true
#define PRINTF_SW_UART false
#else
#define PRINTF_EN      true
#define PRINTF_SW_UART false
#endif

#endif /* ACTIVE_CONFIG_H */
