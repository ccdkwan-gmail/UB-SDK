import sys
import time
import struct

from ub_classes import app_header
from cmn_tools import *
from cmn_uart_tools import *
from cmn_app_programming_tools import *

port = ''
main_app_file_input = ''
mini_app_file_input = ''
total_nb_apps_g = 0

port_nb = serial.Serial()

def uart_prog_failure():
	append_update_log("uart", "failure", main_app_file_input, mini_app_file_input)
	close_connection(port_nb)
	sys.exit(1)

def send_header(id, data_size, checksum):
	
	global data_verficiation_byte
	data_verficiation_byte = 0

	ub_header = app_header(
		magic = ub_magic_word,
		id = id,
		custom_slot = selected_slot if advanced_option else 0xFF,
		length = data_size,
		checksum = checksum,
		main_app = 1 if id in {0, 4, 5} else main_app, # if id = 0 => partition table we dont care about these
		slot_idx = 0 if id in {0, 4, 5} else slot_idx, # if id = 0 => partition table we dont care about these
		nb_remaining_apps = nb_remaining_apps,
		reserved = 0
	)

	# print("Magic:", ub_header.magic)
	# print("ID:", ub_header.id)
	# print("Custom Slot:", ub_header.custom_slot)
	# print("Length:", ub_header.length)
	# print("Checksum:", ub_header.checksum)
	# print("Main App:", ub_header.main_app)
	# print("Slot Index:", ub_header.slot_idx)
	# print("Number of Remaining Apps:", ub_header.nb_remaining_apps)
	# print("Reserved:", ub_header.reserved)

	# Convert data_size to bytes and iterate over the bytes of the length
	data_size_bytes = struct.pack("<I", ub_header.length)
	for byte in data_size_bytes:
		data_verficiation_byte += byte
	
	port_nb.write(ub_header)
	rcvd = port_nb.read(size=1)

	if(int.from_bytes(rcvd, "big") == checksum & 0xFF):
		if id == 1:
			print("Application image: Header successfully sent.")
		elif id == 2:
			print("Application header: Header successfully sent.")
		elif id == 3:
			print("Common header: Header successfully sent.")
	else:
		print("Header failed to send. FW programming failed.")
		return False

def send_trailer():
	port_nb.write(ub_trailer)
	rcvd = port_nb.read(size= 1)

	if(int.from_bytes(rcvd, "big") == 1):
		print("Application successfully programmed.")
	else:
		print("Application programming failed.")
		return False

def write_partition_table():

	get_partition_result = get_partition_results_array()
	if get_partition_result is not None:
		ub_partition_table_data, ub_partition_table_checksum = get_partition_result
	else:
		return False

	if(send_header(0, len(ub_partition_table_data), ub_partition_table_checksum) == False):
		return False
	print("Partition Table: Sending " + str(len(ub_partition_table_data)) + " byte data.")

	if(send_data(port_nb, ub_partition_table_data, len(ub_partition_table_data), data_verficiation_byte) == False):
		return False

def write_xip_flash():
	
	# send iflash
	iflash_result = get_xip_iflash_result()

	if iflash_result is not None:

		print("\n- Writing XIP text")

		ub_xip_iflash_data, ub_xip_iflash_checksum = iflash_result

		if(send_header(4, len(ub_xip_iflash_data), ub_xip_iflash_checksum) == False):
			return False
		
		print("XIP Flash: Sending " + str(len(ub_xip_iflash_data)) + " byte iflash data.")
		if(send_data(port_nb, ub_xip_iflash_data, len(ub_xip_iflash_data), data_verficiation_byte) == False):
			return False


	# send dflash
	dflash_result = get_xip_dflash_result()

	if dflash_result is not None:

		print("\n- Writing XIP data")

		ub_xip_dflash_data, ub_xip_dflash_checksum = dflash_result

		if(send_header(5, len(ub_xip_dflash_data), ub_xip_dflash_checksum) == False):
			return False
		
		print("XIP Flash: Sending " + str(len(ub_xip_dflash_data)) + " byte dflash data.")
		if(send_data(port_nb, ub_xip_dflash_data, len(ub_xip_dflash_data), data_verficiation_byte) == False):
			return False

	return True

def write_image(input_file):

	try:
		parse_result = parse_flash_file(input_file)
		if parse_result is not None:
			ub_flash_data, ub_cmn_hdr, ub_app_hdr, ub_flash_checksum, ub_cmn_hdr_checksum, ub_app_hdr_checksum = parse_result
		else:
			return False

		if(send_header(1, len(ub_flash_data), ub_flash_checksum) == False):
			return False
		print("Application image: Sending "+ str(len(ub_flash_data)) +" byte data.")
		if(send_data(port_nb, ub_flash_data, len(ub_flash_data), data_verficiation_byte) == False):
			return False
		print("Writing app header...")
		if(send_header(2, len(ub_app_hdr), ub_app_hdr_checksum) == False):
			return False
		print("Application header: Sending "+str(len(ub_app_hdr)) +" byte data...")
		if(send_data(port_nb, ub_app_hdr, len(ub_app_hdr), data_verficiation_byte) == False):
			return False
		print("Writing common header...")
		if(send_header(3, len(ub_cmn_hdr), ub_cmn_hdr_checksum) == False):
			return False
		print("Common header: Sending "+ str(len(ub_cmn_hdr)) + " byte data.")
		if(send_data(port_nb, ub_cmn_hdr, len(ub_cmn_hdr), data_verficiation_byte) == False):
			return False
		print("Finishing loading...")
		if(send_trailer() == False):
			return False
		return True
	except Exception as e:
		print(f"Exception writing image: {e}")
		exit()

def load_flash(input_file):
	if(write_image(input_file) == False):
		uart_prog_failure()
	return True

def start_flashing():

	global main_app, slot_idx, nb_remaining_apps
	nb_remaining_apps = total_nb_apps_g

	input_file = ''
	print("Starting connection...")
	baud_rate = 500000
	open_connection(baud_rate, port_nb, port)

	print("USB connected.")
	print("Starting flash upgrade...")

	print("\n- Writing partition table")
	if(write_partition_table() == False):
		uart_prog_failure()
	port_nb.flushInput()
	port_nb.flushOutput()
	time.sleep(0.5)

	if(write_xip_flash() == False):
		uart_prog_failure()
	port_nb.flushInput()
	port_nb.flushOutput()
	time.sleep(0.5)

	if main_app_file_input:
		print("\n- Programming main application")
		nb_remaining_apps = nb_remaining_apps - 1
		input_file = main_app_file_input
		main_app = 1
		slot_idx = 1
		load_flash(input_file)
		port_nb.flushInput()
		port_nb.flushOutput()
		time.sleep(0.5)

	if mini_app_file_input:
		print("\n- Programming mini application")
		nb_remaining_apps= nb_remaining_apps - 1
		input_file = mini_app_file_input
		main_app = 0
		slot_idx = 0
		load_flash(input_file)

	append_update_log("uart", "success", main_app_file_input, mini_app_file_input)
	print("\nSoC programming done.")
	print("Closing connection...")
	close_connection(port_nb)

def main(argv):

	try:
		global port, main_app_file_input, mini_app_file_input, total_nb_apps_g, host_ip_addr
		port, total_nb_apps_g, main_app_file_input, mini_app_file_input, host_ip_addr  = program_settings_from_usr(argv)

		global advanced_option, selected_slot
		advanced_option, selected_slot = parse_user_slot_selection()

		start_flashing()
	
	except Exception as e:
		print(f"Exception {e}")
		exit()

if __name__ == "__main__":
   main(sys.argv[1:])