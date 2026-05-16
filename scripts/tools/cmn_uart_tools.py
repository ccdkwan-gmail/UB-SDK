from cmn_tools import *

def open_connection(baud_rate, port_nb, port):
	port_nb.baudrate = baud_rate
	port_nb.timeout = 25
	port_nb.port = port
	port_nb.stopbits = serial.STOPBITS_TWO
	port_nb.bytesize = serial.EIGHTBITS
	port_nb.open()

def close_connection(port_nb):
	port_nb.close()
	print("Connection closed.")

def send_data(port_nb, data_arr, data_size, data_verficiation_byte):

	chunk = flash_sector_size # winbond sector size
	new_arr = list(split(data_arr, chunk))

	nb_sectors = int(data_size / flash_sector_size)
	res = int(data_size % flash_sector_size)
	
	if (res):
		nb_sectors = nb_sectors + 1
		
	for d in range(nb_sectors):
		port_nb.write(new_arr[d])
		rcvd = port_nb.read(size=1)
	
	rcvd= port_nb.read(size=1)
	if(int.from_bytes(rcvd, "big") == data_verficiation_byte & 0xFF):
		print("Data sent successfully.")
	else:
		print("Data could not be sent. FW programming failed.")
		return False
		
	rcvd = port_nb.read(size=1)
	if(int.from_bytes(rcvd, "big") == 1):
		print("Writing done and checksum verified.")
	else:
		print("Checksum could not be verified. FW programming failed.")
		return False
