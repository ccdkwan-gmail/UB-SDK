import os, re

main_dir = os.getcwd()
apps_path = os.path.join(main_dir, "apps")

# Set the MENUCONFIG_STYLE environment variable
os.environ["MENUCONFIG_STYLE"] = "aquatic"

def get_path_dot_config(_main_path):
    return os.path.join(_main_path, ".config")
    
def get_path_dot_config_old(_main_path):
    return os.path.join(_main_path, ".config.old")

def get_path_config_header(_main_path):
    return os.path.join(_main_path, "config.h")

def get_path_config_cmake(_main_path):
    return os.path.join(_main_path, "config.cmake")

def get_user_app_name():

    global app_dir
    global app_config_path

    cmake_file_path=os.path.join(main_dir, "cmake/Userconfig.cmake")
    variables_to_find = ['CONFIG_APP_NAME']

    # Initialize a dictionary to store the variable values
    variable_values = {}

    with open(cmake_file_path, 'r') as cmake_file:
        for line in cmake_file:
            # Search for lines that use the set command with the specified variables
            for variable in variables_to_find:
                match = re.search(r'set\s*\(\s*{}\s*"([^"]+)"\s*\)'.format(re.escape(variable)), line)
                if match:
                    variable_values[variable] = match.group(1)

    # Store the extracted values in variables
    global config_active_app
    config_active_app = variable_values.get('CONFIG_APP_NAME')

    app_dir=os.path.join(apps_path, config_active_app)
    app_config_path = os.path.join(app_dir, "config")

    # Check if config dir exists
    if not os.path.exists(app_config_path):
        # If the dir doesn't exist, create it
        os.makedirs(app_config_path)

    return app_config_path

def ub_gen_app_cmake_conf():

    get_user_app_name()
    kernel_config = {}
    in_comp_link_menu = False
    with open(get_path_dot_config(app_config_path), "r") as config_file:
        for line in config_file:
            if line.startswith("# Compiler Options") or line.startswith("# Linker Options"):
                in_comp_link_menu = True
            elif line.startswith("# end of Compiler Options ") and in_comp_link_menu == True:
                in_comp_link_menu = False
            elif line.startswith("CONFIG_"):
                parts = line.strip().split("=")
                if len(parts) == 2:
                    key, value = parts
                    if in_comp_link_menu == True:
                        value = re.sub(r'"', '', value)
                    kernel_config[key] = value

    # Generate CMake configuration
    with open(get_path_config_cmake(app_config_path), "w") as cmake_config_file:
        for key, value in kernel_config.items():
            if value == "y":
                value = "true"
            cmake_config_file.write(f"set({key} {value})\n")