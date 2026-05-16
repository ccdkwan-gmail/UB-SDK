import sys, glob, subprocess, os, ctypes, re

flash_sector_size = 4096

try:
	import serial
except:
	subprocess.check_call([sys.executable, '-m', 'pip', 'install', 'pyserial'])
	import serial

try:
	import git
except:
	subprocess.check_call([sys.executable, '-m', 'pip', 'install', 'gitpython', '--break-system-packages'])
	import git

main_dir = os.getcwd()
tools_dir = os.path.join(main_dir, "scripts/tools")

def print_menu(menu_opt):
    for key in menu_opt.keys():
        print (key, '--', menu_opt[key] )

class color:
   PURPLE = '\033[95m'
   CYAN = '\033[96m'
   DARKCYAN = '\033[36m'
   BLUE = '\033[94m'
   GREEN = '\033[92m'
   YELLOW = '\033[93m'
   RED = '\033[91m'
   BOLD = '\033[1m'
   UNDERLINE = '\033[4m'
   END = '\033[0m'
def serial_ports():

    """ Lists serial port names

        :raises EnvironmentError:
            On unsupported or unknown platforms
        :returns:
            A list of the serial ports available on the system
    """
    if sys.platform.startswith('win'):
        ports = ['COM%s' % (i + 1) for i in range(256)]
    elif sys.platform.startswith('linux') or sys.platform.startswith('cygwin'):
        ports = glob.glob('/dev/ttyUSB*') + glob.glob('/dev/ttyFT*')
    elif sys.platform.startswith('darwin'):
        ports = glob.glob('/dev/tty.*')
    else:
        raise EnvironmentError('Unsupported platform')

    global available_ports
    available_ports = []
    for port in ports:
        try:
            s = serial.Serial(port)
            s.close()
            available_ports.append(port)
        except (OSError, serial.SerialException):
            pass

    return available_ports


def choose_serial_port(port_options):

    print("\nChoose a serial port:")
    for i, port in enumerate(port_options):
        print(f"{i + 1}. {port}")

    while True:
        try:
            choice = int(input("Enter the number corresponding to the serial port: "))
            if 1 <= choice <= len(port_options):
                return port_options[choice - 1]
            else:
                print("Invalid choice. Please enter a valid number.")
        except ValueError:
            print("Invalid input. Please enter a number.")

def is_usb_port_in_use(port_name):

    try:
        # Run the fuser command
        if subprocess.run(["fuser", port_name], check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE):
            return True
        else:
            return False

    except subprocess.CalledProcessError:
        # If the command fails (returns a non-zero exit code), no terminal session is open
        pass

def get_variable_value(file_path, variable_name):
    with open(file_path, 'r') as file:
        for line in file:
            # Ignore comments and empty lines
            if line.strip().startswith('#') or not line.strip():
                continue
            # Check if the line contains the variable assignment
            if line.startswith(f'{variable_name} = '):
                # Extract the value after the equal sign
                _, value = line.split('=', 1)
                return value.strip().strip("''")

    # Return None if the variable is not found in the file
    return None

def update_variable_in_file(file_path, variable_name, variable_value):
    with open(file_path, 'a+') as f:
        # Move the cursor to the beginning of the file to check if it's empty
        f.seek(0)

        # Read the content
        content = f.read()

        variable_written = False
        if content:
            # If the file is not empty, update the values
            lines = content.split('\n')
            for i in range(len(lines)):
                if lines[i].startswith(f"{variable_name} = "):
                    if isinstance(variable_value, str):
                        lines[i] = f"{variable_name} = '{variable_value}'"
                    else:
                        lines[i] = f"{variable_name} = {variable_value}"
                    variable_written = True

            if not variable_written:
                # If the variable is not found in the file, append it
                if isinstance(variable_value, str):
                    lines.append(f"{variable_name} = '{variable_value}'")
                else:
                    lines.append(f"{variable_name} = {variable_value}")

            # Write the updated content back to the file
            f.seek(0)
            f.truncate()
            f.write('\n'.join(lines))
        else:
            # If the file is empty, write the values from scratch
            if isinstance(variable_value, str):
                f.write(f"{variable_name} = '{variable_value}'\n")
            else:
                f.write(f"{variable_name} = {variable_value}\n")

def set_host_addr():

    # if value already set, give the user the option to not re-set it
    host_addr_val = get_variable_value(os.path.join(tools_dir, "user_selections.py"), 'host_addr')
    curr_value = ''
    if host_addr_val:
        curr_value = "(" + host_addr_val + ")"

    while True:

        try:
            host_addr = input(f"Enter host ip address {curr_value}: ")
            if(host_addr):
                update_variable_in_file(os.path.join(tools_dir, "user_selections.py"), "host_addr", host_addr)
                return host_addr
            else:
                if host_addr_val:
                    return host_addr_val

                else:
                    print("Invalid input. Please enter an ip address.")
        except:
            print("Failed to set host ip address")

def set_host_port():

    # if value already set, give the user the option to not re-set it
    curr_value = ''
    host_port_val = get_variable_value(os.path.join(tools_dir, "user_selections.py"), 'host_port')
    if host_port_val:
        curr_value = "(" + host_port_val + ")"

    while True:

        try:

            host_port = input(f'Enter host port number {curr_value}: ')
            if(host_port):
                host_port = int(host_port)
                update_variable_in_file(os.path.join(tools_dir, "user_selections.py"), "host_port", host_port)

                return host_port

            else:
                if host_port_val:
                    return host_port_val

                else:
                    print("Invalid input. Please enter an ip address.")
        except:
            print("Failed to set host port number")


def split(list_a, chunk_size):
    for i in range(0, len(list_a), chunk_size):
        yield list_a[i:i + chunk_size]

def calculate_crc8(data, len, _ctypes):

    crc8_tbl = [
        0,   7,   14,  9,   28,  27,  18,  21,  56,  63,  54,  49,  36,  35,  42,  45,
        112, 119, 126, 121, 108, 107, 98,  101, 72,  79,  70,  65,  84,  83,  90,  93,
        224, 231, 238, 233, 252, 251, 242, 245, 216, 223, 214, 209, 196, 195, 202, 205,
        144, 151, 158, 153, 140, 139, 130, 133, 168, 175, 166, 161, 180, 179, 186, 189,
        199, 192, 201, 206, 219, 220, 213, 210, 255, 248, 241, 246, 227, 228, 237, 234,
        183, 176, 185, 190, 171, 172, 165, 162, 143, 136, 129, 134, 147, 148, 157, 154,
        39,  32,  41,  46,  59,  60,  53,  50,  31,  24,  17,  22,  3,   4,   13,  10,
        87,  80,  89,  94,  75,  76,  69,  66,  111, 104, 97,  102, 115, 116, 125, 122,
        137, 142, 135, 128, 149, 146, 155, 156, 177, 182, 191, 184, 173, 170, 163, 164,
        249, 254, 247, 240, 229, 226, 235, 236, 193, 198, 207, 200, 221, 218, 211, 212,
        105, 110, 103, 96,  117, 114, 123, 124, 81,  86,  95,  88,  77,  74,  67,  68,
        25,  30,  23,  16,  5,   2,   11,  12,  33,  38,  47,  40,  61,  58,  51,  52,
        78,  73,  64,  71,  82,  85,  92,  91,  118, 113, 120, 127, 106, 109, 100, 99,
        62,  57,  48,  55,  34,  37,  44,  43,  6,   1,   8,   15,  26,  29,  20,  19,
        174, 169, 160, 167, 178, 181, 188, 187, 150, 145, 152, 159, 138, 141, 132, 131,
        222, 217, 208, 215, 194, 197, 204, 203, 230, 225, 232, 239, 250, 253, 244, 243
    ]

    crc8_res = 0

    if _ctypes:
        data_list = []

        # Create a ctypes array from data_list
        ctypes_array = (ctypes.c_uint8 * ctypes.sizeof(data))(*data_list)
        # Call memmove
        ctypes.memmove(ctypes_array, ctypes.addressof(data), ctypes.sizeof(data))

        for i in range(len):
            crc8_res = crc8_tbl[crc8_res ^ ctypes_array[i]]

    else:
        for i in range(len):
            crc8_res = crc8_tbl[crc8_res ^ data[i]]

    return crc8_res

def get_target_version():
	pattern = r'set\(USER_TARGET_VERSION\s+\${(.*?)}\)'
	cmake_file_path = os.path.join(main_dir, "cmake/Userconfig.cmake")

	# Read the content of the CMake file
	with open(cmake_file_path, 'r') as file:
		cmake_content = file.read()

	match = re.search(pattern, cmake_content)
	if match:
		user_target_version = match.group(1)
		return user_target_version.lower()

def get_git_describe():
    describe_output = ""
    try:
        repo = git.Repo(search_parent_directories=True)
        describe_output = repo.git.describe()
    except:
        describe_output = "no-tags"
    return describe_output

def get_git_commit():
    current_commit_hash = ""
    try:
        result = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], stdout=subprocess.PIPE)
        # Decode the output and return
        current_commit_hash = result.stdout.decode('utf-8').strip()
    except:
        current_commit_hash = "no-commit-hash"
    return current_commit_hash

# Specify the patterns you want to search for
jtag_patterns_to_search = [
    r'ERROR: Could not connect to target.',
    r'ERROR: Timeout while waiting for core to halt after reset and halt request',
    r'Verify failed',
    r'Failed to open listener port',
    r'Connecting to target failed'
]

def search_patterns_in_jtag_log(log_file_path, patterns):
    try:
        # Open the log file
        with open(log_file_path, 'r') as log_file:
            # Read lines from the log file
            lines = log_file.readlines()

            # Search for patterns in each line
            for pattern in patterns:
                matching_lines = [line.strip() for line in lines if re.search(pattern, line)]

                if matching_lines:
                    return False

            return True
    except FileNotFoundError:
        print(f"Error: File '{log_file_path}' not found.")
    except Exception as e:
        print("An error occurred while reading the log file:", e)

tabs = []
tabs_arr_len = 10
for i in range(tabs_arr_len):
    tabs.append('\t' * i)