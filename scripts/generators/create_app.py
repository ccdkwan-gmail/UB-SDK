import os
import re
import subprocess
import shutil

main_dir = os.getcwd()
scripts_dir =  os.path.join(main_dir, "scripts")
user_settings_config_dir =  os.path.join(scripts_dir, "configuration/user_settings")

apps_dir = os.path.join(main_dir, "apps")
new_app_dir = ""
new_app_config_dir = ""

def create_new_app_dir():
    try:
        os.makedirs(new_app_dir) # app dir
        os.makedirs(new_app_config_dir) # config dir
    except OSError as e:
        print(f"Failed to create directory '{new_app_dir}': {e}")
   
def get_update_user_app_name(app_name):

    global app_dir
    global app_config_path

    cmake_file_path=os.path.join(main_dir, "cmake/Userconfig.cmake")
    variables_to_find = ['CONFIG_APP_NAME', "CONFIG_APP_DIR"]

    # Initialize a dictionary to store the variable values
    variable_values = {}

    with open(cmake_file_path, 'r') as cmake_file:
        for line in cmake_file:
            for variable in variables_to_find:
                match = re.search(r'set\s*\(\s*{}\s*"([^"]+)"\s*\)'.format(re.escape(variable)), line)
                if match:
                    variable_values[variable] = match.group(1)
                    

    global config_active_app
    config_active_app = variable_values.get('CONFIG_APP_NAME')

    # read all file again
    with open(cmake_file_path, 'r') as cmake_file:
        cmake_file_content = cmake_file.read()

    # update content
    cmake_file_content = cmake_file_content.replace(config_active_app, app_name)

    # write updated content
    with open(cmake_file_path, 'w') as cmake_file:
        cmake_file.write(cmake_file_content)

def run_menu_config_to_gen_defaults(app_name):
    try:
        subprocess.run(["python3", os.path.join(scripts_dir, "configuration/ub_kconfig.py"), app_name])
        # move generated config to default
        default_config_directory  = os.path.join(new_app_config_dir, "default")
        os.makedirs(default_config_directory)

        shutil.move(os.path.join(new_app_config_dir, ".config"), os.path.join(default_config_directory, ".config"))
        shutil.move(os.path.join(new_app_config_dir, "config.cmake"), os.path.join(default_config_directory, "config.cmake"))
        
    except subprocess.CalledProcessError as e:
        print(f"Error generating default config: {e}")

def main():

    # get new app name from user
    global new_app_name
    global new_app_dir
    global new_app_config_dir
    
    try:
        new_app_name = input("Enter new application name: ")
    except:
        print("Exiting.")
        exit()

    new_app_dir =  os.path.join(apps_dir, new_app_name)
    new_app_config_dir = os.path.join(new_app_dir, "config")

    for app in sorted(os.listdir(apps_dir)):
        if app == new_app_name:
            raise Exception(f'Application name "{new_app_name}" already exists.')

    # create dir
    create_new_app_dir()
    get_update_user_app_name(new_app_name)
    run_menu_config_to_gen_defaults(new_app_name)

    # generate template cmake
    subprocess.run(["bash", os.path.join(scripts_dir, "generators/gen_block.sh"), new_app_name], cwd = new_app_dir, check=True)
    os.mkdir(os.path.join(new_app_dir, "inc"))
    os.mkdir(os.path.join(new_app_dir, "src"))
    open(os.path.join(new_app_dir, "src/app_main.c"), "a").close()

if __name__ == "__main__":
    main()
