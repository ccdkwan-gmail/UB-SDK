import ctypes

class cmn_header(ctypes.Structure):
	_pack_ = 1  # Set packing to 1 byte
	_fields_ = [
        ("header_len", ctypes.c_uint16),
        ("active_app", ctypes.c_uint8),
        ("sw_prog_reset", ctypes.c_uint8),
        ("mini_app_flashed", ctypes.c_uint16),
        ("load_main_app", ctypes.c_uint8),
        ("ub_custom", ctypes.c_uint8),
        ("crc8", ctypes.c_uint8),
    ]

class app_header(ctypes.Structure):
	_pack_ = 1  # Set packing to 1 byte
	_fields_ = [
        ("magic", ctypes.c_uint32),
        ("id", ctypes.c_uint16),
        ("custom_slot", ctypes.c_uint8),
        ("length", ctypes.c_uint32),
        ("checksum", ctypes.c_uint8),
        ("main_app", ctypes.c_uint8),
        ("slot_idx", ctypes.c_uint8),
        ("nb_remaining_apps", ctypes.c_uint8),
		("reserved", ctypes.c_uint8)
    ]
