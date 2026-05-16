class color:
   BLUE = '\033[94m'
   BOLD = '\033[1m'
   UNDERLINE = '\033[4m'
   END = '\033[0m'

def go_back():
    return -1

def new_line_in_menu():
    print("")
    
def print_menu(menu_opt):
    for key in menu_opt.keys():
        print (key, '--', menu_opt[key] )

def set_name(name_prefix):
    name = ''
    try:
        while (not name):
            name = str(input(color.BOLD + color.BLUE + f"{name_prefix} name: " + color.END))
    except:
        print('Unable to set name. Exiting.')
        exit()

    return name

def set_dependencies(dependency_prefix):
    dependency = '' 

    try:
        dependency = str(input(color.BOLD + color.BLUE + f"{dependency_prefix} dependencies (combine dependencies with '&&' for multiple dependencies): " + color.END))
    except:
        print('Unable to set name dependencies. Exiting.')
        exit()

    if dependency == '':
        dependency = None

    return dependency


_types = {
    1: 'bool',
    2: 'int',
    3: 'hex',
    4: 'string'
}

def set_type(type_prefix):
    type = ''
    type_str = ''

    print_menu(_types)

    try:
        while True:
            type = str(input(color.BOLD + color.BLUE +  f"{type_prefix} type: " + color.END))
            if type == "1":
                type_str = "bool"
                break
            elif type == "2":
                type_str = "int"
                break
            elif type == "3":
                type_str = "hex"
                break
            elif type == "4":
                type_str = "string"
                break
            else:
                print('Invalid option. Please enter a number between 1 and 4.')
    except:
        print('Unable to set type. Exiting.')
        exit()

    return type, type_str


def set_default(default_prefix, type):

    default = ''

    try:
        if type == "1":
            details = {
                1: 'y',
                2: 'n',
            }

            print_menu(details)

            try:
                while True:
                    default = str(input(color.BOLD + color.BLUE + f"{default_prefix} default value: " + color.END))

                    if default == "1" or default == "y":
                        default = "y"
                        return default
                    elif default == "2" or default == "n":
                        default = "n"
                        return default
                    else:
                        print('Invalid option. Please enter a number between 1 and 2.')
            except:
                print('Unable to set default value. Exiting.')
                exit()

        elif type == "3":
            try:
                default = str(input(color.BOLD + color.BLUE + f"{default_prefix} default value (0x...)): " + color.END))
            except:
                print('Unable to set default value. Exiting.')
                exit()

        else:
            try:
                default = str(input(color.BOLD + color.BLUE + f"{default_prefix} default value: " + color.END))
            except:
                print('Unable to set default value. Exiting.')
                exit()

    except:
        print('Unable to set default value. Exiting.')
        exit()
    
    return default


def append_to_blk_list(path, main_blk_name, main_blk, blk, blk_dep):
    new_blk = [blk, blk_dep]
    main_blk.append(new_blk)

    with open(path, "r") as file:
        file_content = file.readlines()

    list_start = None
    list_end = None

    already_found = 0

    for i, line in enumerate(file_content):
        if main_blk_name in line and not already_found:
            already_found = 1
            list_start = i
            while not line.strip().endswith("]"):
                i += 1
                line = file_content[i]
            list_end = i

    # Append the new element to the list
    if list_start is not None and list_end is not None:
        file_content.insert(list_end, f"    {str(new_blk)},\n")

    # Write the updated content back to the file
    with open(path, "w") as file:
        file.writelines(file_content)


def flatten_list(nested_list):
    flattened_list = []
    for item in nested_list:
        if isinstance(item, list):
            flattened_list.extend(flatten_list(item))
        else:
            flattened_list.append(item)
    return flattened_list

def get_2d_list_flattened(list):
    flattened_list = flatten_list(list)
    result = [flattened_list[i:i+2] for i in range(0, len(flattened_list), 2)]
    return result