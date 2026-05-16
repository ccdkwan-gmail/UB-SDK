import os

main_dir = os.getcwd()
apps_dir = os.path.join(main_dir, "apps")
apps_menu_kconfig_dir = os.path.join(main_dir, "scripts/configuration/user_settings")
main_apps_menu_kconfig_path = os.path.join(apps_menu_kconfig_dir, "apps_menu.kconfig")
mini_apps_menu_kconfig_path = os.path.join(apps_menu_kconfig_dir, "apps_menu_mini.kconfig")

# Remove existing Kconfig files if they exist
for kconfig_path in [main_apps_menu_kconfig_path, mini_apps_menu_kconfig_path]:
    if os.path.isfile(kconfig_path):
        os.remove(kconfig_path)

tabs = [ '\t' * i for i in range(10) ]

def cpu1_supported(marker_cpus_file):
    if not os.path.exists(marker_cpus_file):
        return False
    with open(marker_cpus_file, "r") as f:
        return "cpu1" in f.read().strip().split(", ")

def write_choice(kconfig_file, title, prompt, condition=None):
    kconfig_file.write(f'\n{tabs[1]}choice\n{tabs[1]}prompt "{prompt}"\n')
    for app_name in sorted(os.listdir(apps_dir)):
        app_path = os.path.join(apps_dir, app_name)
        if os.path.isdir(app_path):
            kconfig_file.write(f'\n{tabs[2]}config {app_name}_{title}\n{tabs[2]}bool "{app_name}"\n')
            if cpu1_supported(os.path.join(app_path, "SUPPORTED_CPUS")):
                kconfig_file.write(f'{tabs[2]}imply CPU1_COMPATIBLE\n')
            if app_name in ["tb_digital", "tb_analog"]:
                kconfig_file.write(f'{tabs[2]}depends on TITAN_SOC\n')
            if condition:
                kconfig_file.write(f'{tabs[2]}depends on {condition}\n')
            kconfig_file.write(f'{tabs[2]}help\n{tabs[3]}Enable {app_name} app\n')
    kconfig_file.write(f'{tabs[1]}endchoice\n')

def write_config(kconfig_file, config_name, config_type, default_value=None, condition=None):
    kconfig_file.write(f'\n{tabs[1]}config {config_name}\n{tabs[1]}{config_type}\n')
    if condition:
        kconfig_file.write(f'{tabs[1]}depends on {condition}\n')
    if default_value:
        kconfig_file.write(f'{tabs[1]}default {default_value}\n')

def write_subdirectories(kconfig_file, config_name):
    for subdir in [f.path for f in os.scandir(apps_dir) if f.is_dir()]:
        app_name = os.path.basename(subdir)
        relative_path = os.path.relpath(subdir, main_dir)
        kconfig_file.write(f'{tabs[1]}default "${{FW_ROOT_DIR}}/{relative_path}" if {app_name}_{config_name}\n')

def create_main_apps_kconfig():
    with open(main_apps_menu_kconfig_path, "w") as kconfig_file:
        write_choice(kconfig_file, "main", "Main application")
        write_config(kconfig_file, "APP_NAME", "string")

        for app_name in os.listdir(apps_dir):
            if os.path.isdir(os.path.join(apps_dir, app_name)):
                kconfig_file.write(f'{tabs[1]}default "{app_name}" if {app_name}_main\n')

        write_config(kconfig_file, "APP_DIR", "string")
        write_subdirectories(kconfig_file, "main")

        write_config(kconfig_file, "TCXO_CTRL_EN", "bool 'TCXO_CTRL_EN'", "y", "digital_matter_beaconing_main || digital_matter_beaconing_mini || digital_matter_command_main || digital_matter_command_mini")
        write_config(kconfig_file, "CPU1", "bool 'Build For CPU1'", "n", "CPU1_COMPATIBLE")

def create_mini_apps_kconfig():
    with open(mini_apps_menu_kconfig_path, "w") as kconfig_file:
        write_config(kconfig_file, "FLASH_MAIN_MINI", "bool 'Flash mini application alongside the main application'", "n")

        kconfig_file.write(f'\n{tabs[1]}choice\n{tabs[1]}depends on FLASH_MAIN_MINI\n{tabs[1]}prompt "Mini application"\n')

        kconfig_file.write(f'\n{tabs[2]}config mini_app_none\n{tabs[2]}bool "None"\n')
        for app_name in sorted(os.listdir(apps_dir)):
            if os.path.isdir(os.path.join(apps_dir, app_name)):
                kconfig_file.write(f'\n{tabs[2]}config {app_name}_mini\n{tabs[2]}depends on !{app_name}_main\n{tabs[2]}bool "{app_name}"\n')
                if app_name in ["tb_digital", "tb_analog"]:
                    kconfig_file.write(f'{tabs[2]}depends on TITAN_SOC\n')
                kconfig_file.write(f'{tabs[2]}help\n{tabs[3]}Enable {app_name} app\n')

        kconfig_file.write(f'{tabs[1]}endchoice\n')
        write_config(kconfig_file, "MINI_APP_NAME", "string", condition="!mini_app_none")
        
        for app_name in sorted(os.listdir(apps_dir)):
            if os.path.isdir(os.path.join(apps_dir, app_name)):
                kconfig_file.write(f'{tabs[1]}default "{app_name}" if {app_name}_mini\n')

        write_config(kconfig_file, "MINI_APP_DIR", "string", condition="!mini_app_none")
        write_subdirectories(kconfig_file, "mini")

create_main_apps_kconfig()
create_mini_apps_kconfig()
