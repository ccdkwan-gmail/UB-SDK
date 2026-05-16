import os
import subprocess
import serial

from cmn_tools import serial_ports, choose_serial_port, print_menu, is_usb_port_in_use, color
from cmn_app_programming_tools import parse_user_app_selection, parse_user_slot_selection

main_dir = os.getcwd()
tools_dir = os.path.join(main_dir, "scripts/tools")

remaining_apps=0
mini_app_flash_dir = ""
main_app_flash_dir = ""

port_options = []

jtag_port_menu = {
    1: 'Local',
    2: 'Remote'    
}

def main():

    try:
        try:
            remaining_apps, mini_app_flash_dir, main_app_flash_dir = parse_user_app_selection()
        
        except Exception:
            print("Couldn't retrieve application name. Kindly make sure you have already selected the application(s) to flash.")
            exit()

        try:
            local = 1
            print_menu(jtag_port_menu)
        
            conn_type = ''
            
            try:
                conn_type = int (input('Enter connection type: '))
                            
                if conn_type == 1:
                    local = 1
                    
                elif conn_type == 2:
                    local = 0
                
                if local == 1:
                    port_options = serial_ports()
                    if not port_options:
                        print("No available serial ports found.")
                        exit()

                    chosen_port = choose_serial_port(port_options)
                elif local == 0:
                    chosen_port = str((input('\nRemote USB port: ')))
                    try:
                        ser = serial.Serial(port=chosen_port)
                        ser.close()
                    except Exception:
                        chosen_port = ''
                        print("Invalid port.")
                        exit()    
            except Exception as e:
                print(f"Exception: {e}")
                exit()    
                           
        except Exception as e:
            print(f"Exception {e}")
            exit()

        while is_usb_port_in_use(chosen_port):
            input("\n" + color.BOLD + color.RED + "Kindly close all terminal sessions (minicom, picocom ...) associated with the selected port. Press ENTER to start the flashing process." + color.END + "\n")

        if main_app_flash_dir and mini_app_flash_dir:
            flasher_command = ["python3", str(os.path.join(tools_dir, "uart_app_programmer.py")), "-p", str(chosen_port), "-n", str(remaining_apps), "-M", main_app_flash_dir, "-m", mini_app_flash_dir]
        elif main_app_flash_dir:
            flasher_command = ["python3", str(os.path.join(tools_dir, "uart_app_programmer.py")), "-p", str(chosen_port), "-n", str(remaining_apps), "-M", main_app_flash_dir]
        elif mini_app_flash_dir:
            flasher_command = ["python3", str(os.path.join(tools_dir, "uart_app_programmer.py")), "-p", str(chosen_port), "-n", str(remaining_apps), "-m", mini_app_flash_dir]
        else:
            print("No app selected.")
            exit()
            
        subprocess.run(flasher_command)
    
    except:
        exit()


if __name__ == "__main__":
   main()

