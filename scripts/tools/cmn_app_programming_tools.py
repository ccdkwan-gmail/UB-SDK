import sys, os, getopt, shutil
import re 
from datetime import datetime
from shutil import copyfile

from ub_classes import cmn_header
import ctypes, struct
from cmn_tools import calculate_crc8, get_target_version, get_git_describe, get_git_commit
from datetime import datetime

ub_magic_word = 0x55415254
ub_trailer = [0x44, 0x4e, 0x45]

main_dir = os.getcwd()
tools_dir = os.path.join(main_dir, "scripts/tools")
apps_dir = os.path.join(main_dir, "apps")

generated_bin_dir = os.path.join(main_dir, "generated_bins")
ub_flash_path = os.path.join(generated_bin_dir, "ub_flash.txt")

kconfig_flashing_settings = os.path.join(main_dir, "scripts/configuration/user_settings/config.h")

script_one = r'''\
OUTDIR=$PWD/generated_bins
sed -i -r 's/\S+//1' $OUTDIR/ub_flash.txt
tr -d ' \t\n\r' < $OUTDIR/ub_flash.txt > $OUTDIR/output_temp.txt
cp $OUTDIR/output_temp.txt $OUTDIR/ub_flash.txt
rm $OUTDIR/output_temp.txt
'''

main_app_name = ""
mini_app_name = ""

def append_update_log(update_type, update_status, t1, t2):

    if os.path.exists(generated_bin_dir):
        shutil.rmtree(generated_bin_dir)

    # parsing to get the values of main_app_name and mini_app_name
    parse_user_app_selection()

    if main_app_name and mini_app_name:
        apps_names = f"{main_app_name} + {mini_app_name}"
    else:
        apps_names = f"{main_app_name}" if main_app_name else f"{mini_app_name}"

    with open(os.path.join(main_dir, "updates_log.txt"), 'a') as file:
        current_time = datetime.now()
        formatted_time = current_time.strftime("%d-%m-%Y at %I:%M")
        file.write(f"{get_target_version()}: {update_type} update [{apps_names}] on {formatted_time} [{get_git_commit()}] [{get_git_describe()}] [{update_status}]\n")

def pattern_hdr_definition_val_search(content, macro_def, type):
    if type == "int":
        pattern = r'#define\s+' + re.escape(macro_def) + r'\s+("[^"]+"|\b\d+\b)'
    elif type == "str":
        pattern = r'#define\s+' + re.escape(macro_def) + r'\s+"([^"]+)"'

    match = re.search(pattern, content)
    if match:
        return match.group(1)
    else:
        return None

def parse_ota_host_settings_selection():
    host_addr = ""
    host_port = 0

    try:
        with open(kconfig_flashing_settings, 'r') as file:
            content = file.read()
    except:
        print("Unable to read OTA host configutation.")
        exit()

    config_name = "CONFIG_OTA_HOST_ADDR"
    host_addr = pattern_hdr_definition_val_search(content, config_name, "str")

    config_name = "CONFIG_OTA_PORT_NB"
    host_port = pattern_hdr_definition_val_search(content, config_name, "int")

    return host_addr, host_port

def parse_user_slot_selection():
    advanced_option = 0
    selected_slot = 0

    try:
        with open(kconfig_flashing_settings, 'r') as file:
            content = file.read()
    except:
        print("Unable to read application configutation.")
        exit()

    config_name = "CONFIG_ADVANCED_FLASHING_SETTINGS"
    advanced_option = pattern_hdr_definition_val_search(content, config_name, "int")

    if advanced_option:
        config_name = "CONFIG_ADVANED_SLOT_INDEX"
        selected_slot = pattern_hdr_definition_val_search(content, config_name, "int")

    return advanced_option, int(selected_slot)

def get_app_dir():

    try:
        with open(kconfig_flashing_settings, 'r') as file:
            content = file.read()
    except:
        print("Unable to read app selection from application configutation.")
        exit()

    config_name = "CONFIG_APP_NAME"
    app_name = pattern_hdr_definition_val_search(content, config_name, "str")
    if not app_name:
        print("Main application not configured for flashing.")
        exit()

    app_dir = os.path.join(apps_dir, app_name)

    if not app_dir:
        print("Couldn't retrieve app dir")
        exit()
    
    return app_dir

def parse_user_app_selection():

    global mini_app_name, main_app_name
    
    remaining_apps = 0
    mini_app_dir = ""
    mini_app_flash_dir = ""

    main_app_dir = ""
    main_app_flash_dir = ""

    try:
        with open(kconfig_flashing_settings, 'r') as file:
            content = file.read()
    except:
        print("Unable to read app selection from application configutation.")
        exit()

    # main app
    config_name = "CONFIG_APP_NAME"
    main_app_name = pattern_hdr_definition_val_search(content, config_name, "str")
    if not main_app_name:
        print("Main application not configured for flashing.")
        exit()

    remaining_apps += 1
    main_app_dir = os.path.join(apps_dir, main_app_name)
    main_app_flash_dir = os.path.join(main_app_dir, "build/main/reports/UBILITE_APP.flash")

    # check if we need to flash both apps
    config_name = "CONFIG_FLASH_MAIN_MINI"
    flash_mini = pattern_hdr_definition_val_search(content, config_name, "int")

    if flash_mini:
        config_name = "CONFIG_MINI_APP_NAME"
        mini_app_name = pattern_hdr_definition_val_search(content, config_name, "str")

        if mini_app_name:
            remaining_apps += 1
            mini_app_dir = os.path.join(apps_dir, mini_app_name)
            mini_app_flash_dir = os.path.join(mini_app_dir, "build/main/reports/UBILITE_APP.flash")
        
    return int(remaining_apps), mini_app_flash_dir, main_app_flash_dir

def parse_user_hw_ver_selection():

    hw_ver = ""

    try:
        with open(kconfig_flashing_settings, 'r') as file:
            content = file.read()
    except:  # noqa: E722
        print("Unable to read application configutation.")
        exit()

    # main app
    config_name = "CONFIG_FW_TARGET_VERSION"
    _hw_ver = int(pattern_hdr_definition_val_search(content, config_name, "int"))
    
    if _hw_ver == 1:
        hw_ver = "titan"

    elif _hw_ver in (2, 3):
        hw_ver = "luffy"

    elif _hw_ver == 4:
        hw_ver = "nami"

    return hw_ver

def is_ota_enabled():
    
    parse_user_app_selection()
    kconfig_ota_host_settings = os.path.join(main_dir, f"apps/{main_app_name}/config/config.h")

    ota_enabled = 0

    try:
        with open(kconfig_ota_host_settings, 'r') as file:
            content = file.read()
    except:
        print("Unable to read OTA configutation.")
        exit()

    config_name = "CONFIG_OTA_EN"
    ota_enabled = pattern_hdr_definition_val_search(content, config_name, "int")

    return ota_enabled

def update_cmn_hdr(updated_cmn_hdr):

    updated_cmn_hdr.crc8 = calculate_crc8(updated_cmn_hdr, ctypes.sizeof(updated_cmn_hdr) - 1, 1)

    # Accessing the memory of the structure
    hdr_memory = ctypes.cast(ctypes.pointer(updated_cmn_hdr), ctypes.POINTER(ctypes.c_uint8))
    # Summing all bytes
    updated_checksum = sum(hdr_memory[i] for i in range(ctypes.sizeof(updated_cmn_hdr)))

    # Convert the instance to bytes using struct.pack
    data_bytes = struct.pack('=HBBHBBB', *struct.unpack('=HBBHBBB', updated_cmn_hdr))
    return data_bytes, updated_checksum

def get_xip_iflash_result():

    xip_iflash_file = os.path.join(get_app_dir(), "build/main/reports/UBILITE.iflash")

    if not (os.path.isfile(xip_iflash_file)):
        return None    

    if os.path.getsize(xip_iflash_file) == 0:
        return None

    file = open(xip_iflash_file, 'rb')

    array = file.read()
    checksum = sum((array))

    return array, checksum


def get_xip_dflash_result():

    xip_dflash_file = os.path.join(get_app_dir(), "build/main/reports/UBILITE.dflash")

    if not (os.path.isfile(xip_dflash_file)):
        return None
    
    if os.path.getsize(xip_dflash_file) == 0:
        return None

    file = open(xip_dflash_file, 'rb')

    array = file.read()
    checksum = sum((array))

    return array, checksum


def get_partition_results_array():

    sys.path.append(os.path.abspath(os.path.join(tools_dir, parse_user_hw_ver_selection())))

    try:
        from partition_parser import get_partition_table_dict, ub_partition_bin_file

        # get table dict in order to write new partition bin
        get_partition_table_dict()

        # Open the binary file and read all its contents
        with open(ub_partition_bin_file, 'rb') as f:
            data = f.read()

        # Get all bytes except the last one
        partition_array = list(data)

        # Extract the last byte as the checksum
        checksum = sum(partition_array) & 0xFF  # Sum all bytes and limit to byte size (0-255)

        # Return partition array and checksum
        return partition_array, checksum
        
    except Exception as e:
        print(f"Error: {e}")
        return [], 0

    return partition_array, checksum


def parse_flash_file(flash_filepath):
    #check if file exists
    if (os.path.exists(flash_filepath) is False):
        print("File doesn't exist.")
        return None
        
    #check if file extension is flash	
    os.path.dirname(flash_filepath)
    file_name, file_extension = os.path.splitext(os.path.basename(flash_filepath))
    if (file_extension != '.flash'):
        print("Wrong file format!")
        return None

    try:
        os.makedirs(generated_bin_dir)
    except FileExistsError:
        # directory already exists
        pass

    #run postbuild script to modify flash file format
    copyfile(flash_filepath, ub_flash_path)
    os.system(script_one)

    ub_flash_data = []
    ub_cmn_hdr = []
    ub_app_hdr = []

    ub_flash_checksum = 0
    ub_cmn_hdr_checksum = 0
    ub_app_hdr_checksum = 0

    # clear lists
    ub_flash_data.clear()
    ub_cmn_hdr.clear()
    ub_app_hdr.clear()

    file = open(ub_flash_path)
    file_stats = os.stat(ub_flash_path)
    file_size_bytes = file_stats.st_size / 2

    cmn_hdr_size_bytes=4096
    app_hdr_size_bytes=768
    app_size_bytes = int(file_size_bytes - cmn_hdr_size_bytes - app_hdr_size_bytes)
    # print('Application size (bytes) = ', app_size_bytes)
    # print('Common header size (bytes) = ', cmn_hdr_size_bytes)
    # print('Application header size (bytes) = ',app_hdr_size_bytes )
    
    byte = 0

    for x in range (app_size_bytes): 
        byte = file.read(2)
        hex_byte = int(byte, 16)
        ub_flash_data.append(hex_byte)
        ub_flash_checksum = ub_flash_checksum + hex_byte	

    for x in range (cmn_hdr_size_bytes): 
        byte = file.read(2)
        hex_byte = int(byte, 16)
        ub_cmn_hdr.append(hex_byte)
        ub_cmn_hdr_checksum = ub_cmn_hdr_checksum + hex_byte

    advanced_option, selected_slot = parse_user_slot_selection()
    if advanced_option:
        # new cmn hdr 
        updated_cmn_hdr = cmn_header()
        # Pack the first 8 bytes of ub_cmn_hdr into the class updated_cmn_hdr
        ctypes.memmove(ctypes.addressof(updated_cmn_hdr), (ctypes.c_uint8 * len(ub_cmn_hdr))(*ub_cmn_hdr), ctypes.sizeof(updated_cmn_hdr))
        # update the values
        updated_cmn_hdr.active_app = selected_slot
        updated_cmn_hdr.ub_custom = selected_slot
        ub_cmn_hdr_, ub_cmn_hdr_checksum = update_cmn_hdr(updated_cmn_hdr)
        ub_cmn_hdr[:len(ub_cmn_hdr_)] = ub_cmn_hdr_
    
    for x in range (app_hdr_size_bytes):
        byte = file.read(2)
        if(byte == ''):
            break;
        hex_byte = int(byte, 16)
        ub_app_hdr.append(hex_byte)
        ub_app_hdr_checksum = ub_app_hdr_checksum + hex_byte
        
    os.remove(ub_flash_path)
    return ub_flash_data, ub_cmn_hdr, ub_app_hdr, ub_flash_checksum, ub_cmn_hdr_checksum, ub_app_hdr_checksum

def program_settings_from_usr(argv):
    
    l_nb_remaining_apps_g = 0
    l_port = ""
    l_main_app_file_input = ""
    l_mini_app_file_input = ""
    l_host_address = ''
    
    try:
        opts, args = getopt.getopt(argv,"hp:n:M:m:a:",["port=", "nb_remaining_apps", "mainapp_file_input=", "miniapp_file_input=", "host_address"])
    except getopt.GetoptError as e:
        print (f"Exception: {e}")
        sys.exit(2)
    for opt, arg in opts:
        if opt == '-h':
            print ('program_settings_from_usr.py -p <port> -n <app nb> -M <main app flash file> -m <mini app flash file> -a <destination ip address>')
            sys.exit()
        elif opt in ("-p", "--port"):
            l_port = arg
        elif opt in ("-n", "--nb_remaining_apps"):
            l_nb_remaining_apps_g = int(arg)
        elif opt in ("-M", "--mainapp_file_input"):
            l_main_app_file_input = arg
            if not os.path.exists(l_main_app_file_input):
                print(f"{l_main_app_file_input} doesn't exist.")
        elif opt in ("-m", "--miniapp_file_input"):
            l_mini_app_file_input = arg
            if not os.path.exists(l_mini_app_file_input):
                print(f"{l_mini_app_file_input} doesn't exist.")
        elif opt in ("-a", "--dest_ip_address"):
            l_host_address = arg

    return l_port, l_nb_remaining_apps_g, l_main_app_file_input, l_mini_app_file_input, l_host_address