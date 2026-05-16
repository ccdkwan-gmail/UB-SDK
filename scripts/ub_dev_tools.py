import os
import subprocess

from configuration.ub_python_utils.py_utils import *

main_dir = os.getcwd()
scripts_dir = os.path.join(main_dir, "scripts")
config_script_dir = os.path.join(scripts_dir, "configuration")
flashing_scripts = os.path.join(scripts_dir, "tools")
gen_script_dir = os.path.join(scripts_dir, "generators")

main_dev_menu = {
    1: 'Create a new application',
    2: 'Flash application',
    3: 'Exit',
}

def dev_main():

    while(True):

        print_menu(main_dev_menu)

        option = ''

        try:
            option = int (input('\nEnter your choice: '))
        except:
            print("Exiting.")
            exit()

        if option == 3:
                print('Exiting.')
                exit()
            
        elif option == 1:
            try:
                subprocess.run(["python", os.path.join(gen_script_dir, "create_app.py")], cwd=main_dir)
                print("")          
            except: 
                print("Unable to create new app.")

        elif option == 2:
            try:
                subprocess.run(["python", os.path.join(flashing_scripts, "apps_uart_flasher.py")], check=True, cwd=main_dir) 
            except: 
                print("Unable to program new app.")
                
        else:
            print('Invalid option. Please enter a number between 1 and 8.')

        print("")
        

dev_main()