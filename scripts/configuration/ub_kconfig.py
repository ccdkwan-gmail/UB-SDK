
import os
import subprocess
import shutil
import re
import sys

from user_settings.config_cmn import *

config_script_dir = os.path.join(main_dir, "scripts/configuration")

app_dir = ""
app_config_path = ""

def import_app_config():
    if os.path.isfile(get_path_dot_config(app_config_path)):
        shutil.copy2(get_path_dot_config(app_config_path), config_script_dir)
    else:
        if os.path.isfile(get_path_dot_config(os.path.join(app_config_path, "default"))):
            shutil.copy2(get_path_dot_config(os.path.join(app_config_path, "default")), config_script_dir)

    if os.path.isfile(get_path_dot_config_old(app_config_path)):
        shutil.copy2(get_path_dot_config_old(app_config_path), config_script_dir)
    else:
        if os.path.isfile(get_path_dot_config_old(os.path.join(app_config_path, "default"))):
            shutil.copy2(get_path_dot_config_old(os.path.join(app_config_path, "default")), config_script_dir)

    if os.path.isfile(get_path_config_header(app_config_path)):
        shutil.copy2(get_path_config_header(app_config_path), config_script_dir)
    else:
        if os.path.isfile(get_path_config_header(os.path.join(app_config_path, "default"))):
            shutil.copy2(get_path_config_header(os.path.join(app_config_path, "default")), config_script_dir)

def export_app_config():
    if os.path.isfile(get_path_dot_config(config_script_dir)):
        shutil.move(get_path_dot_config(config_script_dir), get_path_dot_config(app_config_path))
    
    if os.path.isfile(get_path_dot_config_old(config_script_dir)):
        shutil.move(get_path_dot_config_old(config_script_dir), get_path_dot_config_old(app_config_path))
    
    if os.path.isfile(get_path_config_header(config_script_dir)):
        shutil.move(get_path_config_header(config_script_dir), get_path_config_header(app_config_path))

def inherit_settings_frm_usr_settings_menu():

    user_config_file_path = os.path.join(config_script_dir, "user_settings/.config")
    user_config_option_to_check = 'CONFIG_TITAN_SOC'

    def check_config_option(file_path, option_to_check):
        try:
            with open(file_path, 'r') as config_file:
                for line in config_file:
                    if line.startswith(option_to_check + '='):
                        value = line.strip().split('=')[1]
                        return True, value
        except FileNotFoundError:
            return False, None

        return False, None

    result, value = check_config_option(user_config_file_path, user_config_option_to_check)

    soc_string_common = '''config TITAN_SOC
bool
'''
    if not result:
        value = 'n'

    soc_string_ = f"default {value}"

    with open(os.path.join(config_script_dir, "board_type.kconfig"), 'w') as board_type_menu:
        board_type_menu.write(soc_string_common)
        board_type_menu.write(soc_string_)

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

def main():
    try:
        # in case we wanna configure a specific app that is not the current active app
        if len(sys.argv) > 1:
            arg=sys.argv[1]
            app_name = arg
            app_dir = os.path.join(apps_path, app_name)
            global app_config_path
            app_config_path = os.path.join(app_dir, "config")
        else:
            app_config_path = get_user_app_name()

        # import its config
        import_app_config()
        # inherit_settings_frm_usr_settings_menu
        
        # make sure kconfiglib is installed
        stream = os.popen('pip list')
        pip_list = stream.read()
        if "kconfiglib" not in pip_list:
            subprocess.check_call([sys.executable, '-m', 'pip', 'install', 'kconfiglib'])

        ub_menuconfig()
        ub_genconfig()
        export_app_config()

        ub_gen_app_cmake_conf()

    except:
        exit()

if __name__ == "__main__":
    main()