import os
import csv
import json
import struct
from partition_enums import PartitionType, PartitionSubType, PartitionAttribute, PartitionCpuTarget, PartitionBootable
import traceback
from cmn_tools import calculate_crc8

# Constants
MAX_PARTITIONS = 127  # Max number of partitions (adjust as needed)
MAGIC_NUMBER = b"ub_table"  # Magic number for partition table
VERSION = 1  # Version number for partition table
PARTITION_TABLE_HEADER_FORMAT = "8s I I"
PARTITION_ENTRY_FORMAT = "<8sBBIIIBBB7x"  # Partition entry format with 7 bytes for padding
RAM_MAX_SIZE=0x50000

curr_dir = os.path.dirname(os.path.realpath(__file__))

# Path to the CSV file
ub_partition_csv_file = os.path.join(curr_dir, "../partition/partition_table.csv")
ub_partition_bin_file = os.path.join(curr_dir, "../partition/partition_table.bin")
ub_partition_metadata_file = os.path.join(curr_dir, "../partition/metadata.json")

class Partition:
    def __init__(self, name, ptype, subtype, header_addr, image_addr, size, attributes, cpu, bootable):
        self.name = (name or '')[:8]  # Default to an empty string if None or empty
        # Ensure conversions handle None or empty values by defaulting to appropriate values
        self.ptype = ptype
        self.subtype = subtype
        self.header_addr = int(header_addr, 16) if header_addr else 0
        self.image_addr = int(image_addr, 16) if image_addr else 0
        self.size = int(size, 16) if size else 0
        self.attributes = attributes
        self.cpu = cpu
        self.bootable = bootable

    @staticmethod
    def validate_no_overlap(partitions):
        """
        Validates that no partitions overlap by checking the start and end addresses.
        Assumes partitions is a list of Partition objects.
        """
        # Sort the list of partitions by the start address
        partitions = sorted(partitions, key=lambda p: p.header_addr)

        # Check for overlaps
        for current, next_partition in zip(partitions, partitions[1:]):
            if current.ptype == 0 or current.ptype == 1 and current.image_addr:
                current_end = current.header_addr + 0x1000 - 1
            else:
                current_end = current.header_addr + current.size - 1

            if next_partition.header_addr <= current_end:
                raise ValueError(
                    f"Overlap detected: Partition '{current.name}' ends at 0x{current_end:X}, "
                    f"overlaps with partition '{next_partition.name}' starting at 0x{next_partition.header_addr:X}."
                )
            
        partitions = sorted(partitions, key=lambda p: p.image_addr)
        for current, next_partition in zip(partitions, partitions[1:]):
            if current.ptype == 0 or current.ptype == 1 and current.image_addr:
                current_end = current.image_addr + current.size - 0x1000 - 1
                if next_partition.image_addr and next_partition.image_addr <= current_end:
                    raise ValueError(
                        f"Overlap detected: Partition '{current.name}' ends at 0x{current_end:X}, "
                        f"overlaps with partition '{next_partition.name}' starting at 0x{next_partition.header_addr:X}."
                    )
            
        print("No overlaps detected.")

    def validate_app_partition_size(partitions, max_size=RAM_MAX_SIZE):
        f"""
        Validates that no APP partition exceeds the specified maximum size.

        Args:
            partitions (list[Partition]): List of Partition objects.
            max_size (int): Maximum allowed size for APP partitions (default: {RAM_MAX_SIZE}).

        Raises:
            ValueError: If any APP partition exceeds the maximum size.
        """
        for partition in partitions:
            if partition.ptype == 0 and partition.size > max_size + 0x1000: # because size = RAM + 0x1000 bytes of hdr
                raise ValueError(
                    f"Partition '{partition.name}' of type 'APP' exceeds the allowed size of {max_size:#x}. "
                    f"Current size: {partition.size:#x}."
                )

    def to_binary(self):
        """
        Convert the partition to a fixed-size binary structure.
        Field sizes:
        - name: 8 bytes
        - type: 1 byte
        - subtype: 1 byte
        - header_addr: 4 bytes (uint32_t)
        - image_addr: 4 bytes (uint32_t)
        - size: 4 bytes (uint32_t)
        - attributes: 1 byte
        - cpu: 1 byte
        - bootable: 1 byte
        - padding: 7 bytes
        Total: 32 bytes per partition
        """
        return struct.pack(
            PARTITION_ENTRY_FORMAT,
            self.name.encode("ascii"),
            self.ptype,
            self.subtype,
            self.header_addr,
            self.image_addr,
            self.size,
            self.attributes,
            self.cpu,
            self.bootable,
        )

    def __repr__(self):
        return (f"Partition(name={self.name}, "
                f"type={self.ptype}, "
                f"subtype={self.subtype}, "
                f"header_addr=0x{self.header_addr:X}, "
                f"image_addr=0x{self.image_addr:X}, "
                f"size=0x{self.size:X}, "
                f"attributes={self.attributes}, "
                f"cpu={self.cpu}, "
                f"bootable={self.bootable})")

def parse_csv(csv_file):
    """
    Parses the CSV file into a list of Partition objects.
    """
    if not os.path.exists(csv_file):
        raise FileNotFoundError(f"The file '{csv_file}' does not exist.")

    partition_type_map = {
        "app": PartitionType.APP,
        "bootloader": PartitionType.BOOTLOADER,
        "data": PartitionType.DATA,
        "xip": PartitionType.XIP,
    }

    partition_subtype_map = {
        "slot0": PartitionSubType.SLOT0,
        "slot1": PartitionSubType.SLOT1,
        "text": PartitionSubType.TEXT,
        "rodata": PartitionSubType.RODATA,
    }

    partition_attributes_map = {
        "mini": PartitionAttribute.MINI,
        "main": PartitionAttribute.MAIN,
    }

    partition_cputarget_map = {
        "cpu0": PartitionCpuTarget.CPU0,
        "cpu1": PartitionCpuTarget.CPU1,
    }

    partition_bootable_map = {
        "flash": PartitionBootable.FLASH,
        "rram": PartitionBootable.RRAM,
    }


    partitions_dict = {}  # Dictionary to store partitions by name
    global partitions
    partitions = []  # List to store Partition objects

    def get_partition_value(mapping, key, default):
        """Helper function to get a partition value from the map with a default"""
        return mapping.get(key.lower(), default)

    with open(csv_file, mode="r") as file:
        reader = csv.DictReader(file)
        for row in reader:
            partition = Partition(
                name=row.get("Partition Name", ""),
                ptype=get_partition_value(partition_type_map, row.get("Partition Type", ""), PartitionType.NONE).value,
                subtype=get_partition_value(partition_subtype_map, row.get("Partition SubType", ""), PartitionSubType.NONE).value,
                header_addr=row.get("Header Start Address (Hex)", ""),
                image_addr=row.get("Image Start Address (Hex)", ""),
                size=row.get("Size (Hex)", ""),
                attributes=get_partition_value(partition_attributes_map, row.get("Attributes", ""), PartitionAttribute.NONE).value,
                cpu=get_partition_value(partition_cputarget_map, row.get("CPU Target", ""), PartitionCpuTarget.NONE).value,
                bootable=get_partition_value(partition_bootable_map, row.get("Bootable", ""), PartitionBootable.NONE).value,
            )
             # Create a unique key combining the name and attribute so that 2 entries of same name are not overridden if partitions_dict[partition.name]
            unique_key = f"{partition.name}_{partition.ptype}{partition.subtype}{partition.header_addr}{partition.image_addr}{partition.size}{partition.attributes}{partition.cpu}{partition.bootable}"
            partitions_dict[unique_key] = partition  # Store partition by its name
            partitions.append(partition)

        Partition.validate_no_overlap(partitions)
        Partition.validate_app_partition_size(partitions)

        return partitions_dict

def calculate_checksum(data):
    """
    Calculates a 8-bit checksum for the given data.
    """

    _len = len(data)
    return calculate_crc8(data, _len, 0) & 0xFF

def write_partition_table_to_bin(partitions):
    """
    Writes the partition table to a binary file.
    """

    num_partitions = len(partitions)
    if num_partitions > MAX_PARTITIONS:
        raise ValueError(f"Number of partitions ({num_partitions}) exceeds maximum allowed ({MAX_PARTITIONS}).")

    # Step 1: Create the table header
    table_header = struct.pack(PARTITION_TABLE_HEADER_FORMAT, MAGIC_NUMBER, VERSION, num_partitions)

    partition_data = b"".join(partition.to_binary() for partition in partitions.values())

    # Step 3: Calculate checksum
    checksum = calculate_checksum(partition_data)

    # Step 4: Append checksum to the table
    table_with_checksum = table_header + partition_data + struct.pack("B", checksum)

    # Step 5: Write to binary file
    with open(ub_partition_bin_file, "wb") as f:
        f.write(table_with_checksum)

    print(f"Partition table written to {ub_partition_bin_file}")

def get_config(var1, var2):
    with open(ub_partition_metadata_file, "r") as file:
        config = json.load(file)
        data = config[var1][var2]
        return int(data, 16)  # Convert hex string to integer

def read_flash_size():
    return get_config('flash_size', 'total_flash_size')

def validate_flash_partitions_sizes(partitions_dict):
    """
    Validates if the total partition sizes fit within the flash size.
    """

    flash_size = read_flash_size()
    total_used = sum(partition.size for partition in partitions_dict.values())

    if total_used > flash_size:
        raise ValueError(f"Total partition size (0x{total_used:X}) exceeds flash size (0x{flash_size:X}).")
    print(f"\nTotal used: 0x{total_used:X} of 0x{flash_size:X} (Flash size).")

def get_partition_table_dict():
    """
    Returns the partition table as a dictionary.
    """
    try:
        partitions_dict = parse_csv(ub_partition_csv_file)
        validate_flash_partitions_sizes(partitions_dict)
        write_partition_table_to_bin(partitions_dict)
        return partitions_dict
    
    except Exception as e:
        print(f"Error: {e}")
        traceback.print_exc()
        return {}

def get_partition_table_binary():
    """
    Generate the partition table binary from the CSV file and return it as bytes.
    """
    try:
        partitions_dict = parse_csv(ub_partition_csv_file)
        validate_flash_partitions_sizes(partitions_dict)
        write_partition_table_to_bin(partitions_dict)
        return partitions

    except Exception as e:
        print(f"Error: {e}")
        traceback.print_exc()

def get_partition_by_name(partition_dict, partition_name):
    for key, partition in partition_dict.items():
        if partition.name == partition_name:
            return partition
    return None  # Return None if the partition name is not found
    
def main():
    """
    Main function to parse the partition table, validate, and write to binary.
    """

    try:
        # Parse partitions from the CSV file
        partitions = parse_csv(ub_partition_csv_file)
        
        # Validate flash usage
        validate_flash_partitions_sizes(partitions)

        # Write partition table to binary file
        write_partition_table_to_bin(partitions)

    except Exception as e:
        print(f"Error: {e}")
        traceback.print_exc()


if __name__ == "__main__":
    main()
