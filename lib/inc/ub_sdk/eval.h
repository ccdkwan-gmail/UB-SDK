#ifndef EVAL_H
#define EVAL_H

#include "ub_sdk/platform/common.h"

/**
 * @brief Initializes evaluation menu
 * @note The evaluation menu is interactive and extensible.
 * It works by handling UART interrupt when the user enters a character from
 * the keyboard. This API inits all the necessary components from statemachine
 * to UART interrupt and calls @p app_eval_init which is application-specific
 * and written by the user
 */
void eval_init();

/**
 * @brief Application-specific evaluation menu
 * @note This has to be implemented by the user application and is called from
 * @p eval_init
 */
void app_eval_init();

/** 
 * Declarations for some pre-defined menus 
 */

/**
 * @brief Main menu
 * @param opt input option
 */
void main_eval_menu(char opt);

/**
 * @brief Station evaluation menu
 * @param opt input option
 */
void sta_eval_menu(char opt);

/**
 * @brief Bridge evaluation menu
 * @param opt input option
 */
void brg_eval_menu(char opt);

/**
 * @brief SoftAP evaluation menu
 * @param opt input option
 */
void softap_eval_menu(char opt);

/**
 * @brief Hosted evaluation menu
 * @param opt input option
 */
void hosted_eval_menu(char opt);

#endif /* EVAL_H */
