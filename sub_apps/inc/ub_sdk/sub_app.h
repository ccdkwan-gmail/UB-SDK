#include "ub_sdk/platform/common.h"
#include "ub_sdk/menu.h"

/**
 * @brief IPv4 Parser from UART Input
 *
 * @param z Entered ASCII Character
 */
void ipv4_from_uart_menu(char z);

/**
 * @brief Gets unsigned integer from the UART menu in the non-blocking manner
 * and without disabling the interupts
 *
 * @param z A character from the UART menu
 *
 * @note Gets an unsigned integer up to 32-bit
 */
void uint_from_uart_menu(char z);

/**
 * @brief Gets unsigned 64-bit integer from the UART menu in the non-blocking
 * manner and without disabling the interupts
 *
 * @param z A character from the UART menu
 *
 * @note Gets an unsigned integer up to 64-bit
 */
void uint64_from_uart_menu(char z);

/**
 * @brief Evaluation Menu, Application Register
 *
 * @param menu_char Menu Entry Character
 * @param menu Menu Pointer
 * @param label  Menu Table Label of Maximum Size MENU_APP_LABEL_MAX_LEN
 */
void eval_app_register(char menu_char, menu_t menu, char *label);

/**
 * @brief UI Eval Menu Character Getter
 *
 * @return char Menu Entry Character Value
 */
char ui_menu_app_char_get();

/**
 * @brief UI Eval Menu Getter
 *
 * @return menu_t MENU Pointer
 */
menu_t ui_menu_app_menu_get();

/**
 * @brief UI Eval Menu Label getter
 *
 * @return char* const Menu Label Char Array of maximum length
 * MENU_APP_LABEL_MAX_LEN
 */
char *const ui_menu_app_menu_label_get();
