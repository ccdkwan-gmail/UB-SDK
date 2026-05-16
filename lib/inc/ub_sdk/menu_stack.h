#ifndef MENU_STACK_H
#define MENU_STACK_H

/**
 * @brief Pushes the menu function address to the menu stack
 * 
 * @param item function address
 */
void  menu_stack_push(void *item);

/**
 * @brief pops the menu function address from the menu stack
 * 
 * @return void* function address
 */
void *menu_stack_pop(void);

#endif /* MENU_STACK_H */
