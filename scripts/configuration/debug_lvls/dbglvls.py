import os

from debug_lvls.dbglvls_blocks import *
from ub_python_utils.py_utils import *

main_dir = os.getcwd()
dbglvls_menu_dir = os.path.join(main_dir, "scripts/configuration/debug_lvls")
dbglvls_menu_path = os.path.join(dbglvls_menu_dir, "dbglvls.kconfig")
dbglvls_blocks_path = os.path.join(dbglvls_menu_dir, "dbglvls_blocks.py")

dbg_main_blk_list = ""
dbg_main_blk_name = ""

menu_dbglvls_config = {
    1: ' BSP debug block',
    2: ' Driver debug block',
    3: ' HW/Peripherals debug block',
    4: ' SW debug block',
    5: ' MAC debug block',
    6: ' Network debug block',
    7: ' Bridge debug block',
    8: ' Host debug block',
    9: ' UI debug block',
    10: 'App debug block',
    11: 'Framework/BL debug block',
    12: 'TB debug block',
    13: 'Go to main menu',
    14: 'Exit',
}

def print_dbglvl_menu():

    print_menu(menu_dbglvls_config)
    dbg_lvl_option = ''

    try:
        while True:
            dbg_lvl_option = int(input('\nEnter your choice: '))

            if dbg_lvl_option == 13: # return to go back to main menu
                return go_back()
            
            elif dbg_lvl_option == 14:
                print('Exiting.')
                break
            
            global dbg_main_blk_list, dbg_main_blk_name

            if dbg_lvl_option == 1:
                dbg_main_blk_list = BSP_BLKS
                dbg_main_blk_name = "BSP_BLKS"
                return 0
            
            elif dbg_lvl_option == 2:
                dbg_main_blk_list = DRIVERS_BLKS
                dbg_main_blk_name = "DRIVERS_BLKS"
                return 0

            elif dbg_lvl_option == 3:
                dbg_main_blk_list = HW_BLKS
                dbg_main_blk_name = "HW_BLKS"
                return 0

            elif dbg_lvl_option == 4:
                dbg_main_blk_list = SW_BLKS
                dbg_main_blk_name = "SW_BLKS"
                return 0

            elif dbg_lvl_option == 5:
                dbg_main_blk_list = MAC_BLKS
                dbg_main_blk_name = "MAC_BLKS"
                return 0
            
            elif dbg_lvl_option == 6:
                dbg_main_blk_list = NETWORK_BLKS
                dbg_main_blk_name = "NETWORK_BLKS"
                return 0

            elif dbg_lvl_option == 7:
                dbg_main_blk_list = WIZNET_BRIDGE_BLKS
                dbg_main_blk_name = "WIZNET_BRIDGE_BLKS"
                return 0

            elif dbg_lvl_option == 8:
                dbg_main_blk_list = HOST_BLKS
                dbg_main_blk_name = "HOST_BLKS"
                return 0

            elif dbg_lvl_option == 9:
                dbg_main_blk_list = UIS_MENUS_BLKS
                dbg_main_blk_name = "UIS_MENUS_BLKS"
                return 0

            elif dbg_lvl_option == 10:
                dbg_main_blk_list = APPS_BLKS
                dbg_main_blk_name = "APPS_BLKS"
                return 0

            elif dbg_lvl_option == 11:
                dbg_main_blk_list = BOOT_FRAMEWORK_BLKS
                dbg_main_blk_name = "BOOT_FRAMEWORK_BLKS"
                return 0

            elif dbg_lvl_option == 12:
                dbg_main_blk_list = TB_BLKS
                dbg_main_blk_name = "TB_BLK"
                return 0

            else:
                print("Invalid option. Please enter a number between 1 and 14.")

    except:
        print('Exiting.')
        exit()
        
    exit()

def gen_blk_dbglvl_mainmenu(menu_path, menu_name, BLK_NAME, MENU_DEPENDENCY):
    
    try:
        with open(menu_path, 'a') as output_menu:
            output_menu.write(f'menu "{menu_name}"\n\n')

            if MENU_DEPENDENCY:
                output_menu.write(f'    depends on {MENU_DEPENDENCY}\n\n')

            for blk, blk_dependency in BLK_NAME:
                output_menu.write(f'    choice\n')

                if blk_dependency:
                    output_menu.write(f'    depends on {blk_dependency}\n')

                output_menu.write(f'    prompt "{blk}"\n')

                output_menu.write(f'        config {blk}_NON\n')
                output_menu.write(f'            bool "LVL_NON"\n')
                output_menu.write(f'        config {blk}_CRI\n')
                output_menu.write(f'            bool "LVL_CRI"\n')
                output_menu.write(f'        config {blk}_ERR\n')
                output_menu.write(f'            bool "LVL_ERR"\n')
                output_menu.write(f'        config {blk}_WRN\n')
                output_menu.write(f'            bool "LVL_WRN"\n')
                output_menu.write(f'        config {blk}_INF\n')
                output_menu.write(f'            bool "LVL_INF"\n')
                output_menu.write(f'        config {blk}_DBG\n')
                output_menu.write(f'            bool "LVL_DBG"\n')
                output_menu.write(f'        config {blk}_VRB\n')
                output_menu.write(f'            bool "LVL_VRB"\n')
                output_menu.write(f'        config {blk}_TRC\n')
                output_menu.write(f'            bool "LVL_TRC"\n')   

                output_menu.write(f'    endchoice\n\n')

                output_menu.write(f'    config {blk}\n')
                output_menu.write(f'    int\n')
                output_menu.write(f'    default 0 if {blk}_NON\n')
                output_menu.write(f'    default 1 if {blk}_CRI\n')
                output_menu.write(f'    default 2 if {blk}_ERR\n')
                output_menu.write(f'    default 3 if {blk}_WRN\n')
                output_menu.write(f'    default 4 if {blk}_INF\n')
                output_menu.write(f'    default 5 if {blk}_DBG\n')
                output_menu.write(f'    default 6 if {blk}_VRB\n')
                output_menu.write(f'    default 7 if {blk}_TRC\n')

                output_menu.write(f'\n')

            output_menu.write(f'endmenu\n\n')

    except:
        print("Failed to generate debug logs menu.")
        exit()

def dbglvl_main():

    if print_dbglvl_menu() == go_back():
        return

    global blk_name, blk_dependency
    blk_name = set_name("Debug block")
    blk_dependency = set_dependencies("Debug block")

    append_to_blk_list(dbglvls_blocks_path, dbg_main_blk_name, dbg_main_blk_list, blk_name, blk_dependency)

def update_dbglvl_kconfig():
    # open then close to clear
    open(dbglvls_menu_path, 'w').close()

    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "BSP Logs", BSP_BLKS, None)
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "Drivers Logs", DRIVERS_BLKS, None)
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "HW Components Logs", HW_BLKS, None)
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "SW Components Logs", SW_BLKS, None)
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "MAC Logs", MAC_BLKS, None)
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "Network Logs", NETWORK_BLKS, "NETWORK_EN")
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "Wiznet & Bridge Logs", WIZNET_BRIDGE_BLKS, "WIZNET_EN || BRIDGE_EN")
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "Host Logs", HOST_BLKS, "HOST_EN")
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "UIs & Menus Logs", UIS_MENUS_BLKS, None)
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "Applications Logs", APPS_BLKS, None)
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "Booting & Framework Logs", BOOT_FRAMEWORK_BLKS, "BL_AVAILABLE || QF_EN")
    gen_blk_dbglvl_mainmenu(dbglvls_menu_path, "TB Logs", TB_BLKS, "TB_EN || TB_AUTO_EN")

    print("Updated debug blocks in menu.\n")
