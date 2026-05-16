
import os
import subprocess
import shutil
import sys

from config_cmn import *

main_dir = os.getcwd()
config_script_dir = os.path.join(main_dir, "scripts/configuration/user_settings")
cmake_config_dir = os.path.join(main_dir, "cmake")
cmake_config_path = os.path.join(cmake_config_dir, "Userconfig.cmake")

kernel_config = {}

def ub_menuconfig():
    try:
        # Run 'menuconfig' with the specified environment variable
        subprocess.run(["menuconfig"], cwd=config_script_dir, check=True)
    except subprocess.CalledProcessError as e:
        print(f"Error running 'menuconfig': {e}")

def ub_genconfig():
    try:
        subprocess.run(["genconfig"], cwd=config_script_dir, check=True, env=os.environ)
    except subprocess.CalledProcessError as e:
        print(f"Error running the 'genconfig' command: {e}")

def ub_dot_config_parser(dir):
    global kernel_config
    with open(get_path_dot_config(dir), "r") as config_file:
        for line in config_file:
            if line.startswith("CONFIG_"):
                parts = line.strip().split("=")
                if len(parts) == 2:
                    key, value = parts
                    kernel_config[key] = value


# remove lines with set(CONFIG_ prefix
def ub_rmv_userconfig_old_config():
    open(cmake_config_path, 'w').close()


# Generate CMake configuration
def ub_gen_new_userconfig_config():
    with open(cmake_config_path, "a") as cmake_config_file:
        for key, value in kernel_config.items():
            if value == "y":
                value = "true"
            cmake_config_file.write(f"set({key} {value})\n")

def update_rom_list():
    # Update apps first
    command = ["python3", os.path.join(config_script_dir, "rom_v_fetch.py")]

    try:
        # Call the script and wait for it to complete
        subprocess.run(command, check=True)
    except subprocess.CalledProcessError as e:
        print(f"App discovery script failed with error code {e.returncode}")
    except Exception as e:
        print(f"An error occurred: {e}")

def update_apps_list():
    # Update apps first
    command = ["python3", os.path.join(config_script_dir, "apps_fetch.py")]

    try:
        # Call the script and wait for it to complete
        subprocess.run(command, check=True)
    except subprocess.CalledProcessError as e:
        print(f"App discovery script failed with error code {e.returncode}")
    except Exception as e:
        print(f"An error occurred: {e}")


def ub_cp_default_to_active():
    if os.path.isfile(get_path_dot_config(os.path.join(config_script_dir, "default"))):
        shutil.copy2(get_path_dot_config((os.path.join(config_script_dir, "default"))), config_script_dir)

    if os.path.isfile(get_path_config_header(os.path.join(config_script_dir, "default"))):
        shutil.copy2(get_path_config_header((os.path.join(config_script_dir, "default"))), config_script_dir)

# Function to extract board names from header file
def extract_board_names(header_file):
    board_names = []
    with open(header_file, 'r') as file:
        for line in file:
            if line.strip().startswith('extern board_settings_t BOARD_TITAN_') or line.strip().startswith('extern board_settings_t BOARD_ZORO_'):
                board_name = line.strip().split()[2]
                board_name = board_name.rstrip(';')
                board_names.append(board_name)

    return board_names

def update_boards_menu(soc_name, board_settings_hdr_file):

    board_names = extract_board_names(board_settings_hdr_file)
    boards_menu = os.path.join(config_script_dir, f"{soc_name}_boards.kconfig")
    soc_name_upper = soc_name.upper()

    with open(boards_menu, "w") as boards_file:
        boards_file.write("choice\n")
        boards_file.write(f"\tdepends on {soc_name_upper}_SOC\n")
        boards_file.write('\tprompt "SoC number"\n\n')

        for board in board_names:
            boards_file.write(f'\t\tconfig {board}\n')
            boards_file.write(f'\t\tbool "{"_".join(board.split("_")[-2:])}"\n\n')

        boards_file.write("endchoice\n\n")

        boards_file.write(f"config {soc_name_upper}_BOARD\n")
        boards_file.write("string\n")
        boards_file.write(f'default "BOARD_NONE" if !{soc_name_upper}_SOC\n')
        for board in board_names:
            boards_file.write(f'default "{board}" if {board}\n')

def update_boards_list():
   
    board_settings_hdr_file = os.path.join(main_dir, "lib/inc/ub_sdk/ub_board_settings.h")
    update_boards_menu("titan", board_settings_hdr_file)

# update board list
update_boards_list()

# Get latest apps
update_apps_list()

# Check if 1st configuration (GEN_DEFAULT is set) => use default
arg=sys.argv[1]
if arg == "GEN_DEFAULT":
    ub_dot_config_parser(os.path.join(config_script_dir, "default"))
    ub_cp_default_to_active()
    ub_gen_new_userconfig_config()

else: # Generate new configs from menu
    ub_rmv_userconfig_old_config()

    # make sure kconfiglib is installed
    stream = os.popen('pip list')
    pip_list = stream.read()
    if "kconfiglib" not in pip_list:
        subprocess.check_call([sys.executable, '-m', 'pip', 'install', 'kconfiglib'])

    ub_menuconfig()
    ub_genconfig()
    ub_dot_config_parser(config_script_dir)
    ub_gen_new_userconfig_config()