#!/bin/bash

# Define the input file and output files
input_size_file=$1
input_sym_file=$2
output_dram=""
output_iram=""
in_iram_section=false
in_dram_section=false

# Retrieve IRAM DRAM and FLASH start addresses
iram_start=$(awk '/RAM_IMEM_ORIGIN/ {print "0x"$1}' "$input_sym_file")
dram_start=$(awk '/RAM_DMEM_ORIGIN/ {print "0x"$1}' "$input_sym_file")
iram_len=$(awk '$3 == "RAM_IMEM_LENGTH" {print "0x"$1}' "$input_sym_file")
dram_len=$(awk '$3 == "RAM_DMEM_LENGTH" {print "0x"$1}' "$input_sym_file")
xip_iflash_start=$(awk '/XIP_IFLASH_BASE_ADDRESS/ {print "0x"$1}' "$input_sym_file")
xip_iflash_end=$(awk '/xip_iflash_end/ {print "0x"$1}' "$input_sym_file")
xip_dflash_start=$(awk '/XIP_DFLASH_BASE_ADDRESS/ {print "0x"$1}' "$input_sym_file")
xip_dflash_end=$(awk '/xip_dflash_end/ {print "0x"$1}' "$input_sym_file")
flash_start=$(awk '/_flash_data_start/ {print "0x"$1}' "$input_sym_file")

# Loop through each line in the input file, skipping the first two lines
while read -r line; do
  # Extract the name (first field)
  name=$(echo "$line" | awk '{print $1}')
  address=$(echo "$line" | awk '{print $3}')
  # Check if we should be in the IRAM section
  if [[ "$address" -ge $xip_iflash_start ]] && [[ "$address" -lt $xip_iflash_end ]]; then
    in_iram_section=false
    in_dram_section=false
  elif [[ "$address" -ge $xip_dflash_start ]] && [[ "$address" -lt $xip_dflash_end ]]; then
    in_iram_section=false
    in_dram_section=false
  elif [[ "$address" -ge $iram_start ]] && [[ "$address" -lt $((iram_start + iram_len)) ]]; then
    in_iram_section=true
    in_dram_section=false
  elif [[ "$address" -ge $dram_start ]] && [[ "$address" -lt $((dram_start + dram_len)) ]]; then
    in_iram_section=false
    in_dram_section=true
  else
    # continue
    # break because in case of dmem then rmem then .debug => .debug will be calculated as dmem
    break
  fi

  # Break if end of sections
  if [[ "$name" =~ ^Total ]]; then
    break
  fi

  # Filter sections
  if $in_iram_section; then
    # Append to IRAM output file
    output_iram+="-j $name "
  elif $in_dram_section; then
    # Append to DRAM output file
    output_dram+="-j $name "
  fi
done < <(awk 'NR > 2' "$input_size_file")

echo "  - Generating iram file"
$OBJCOPY -S $output_iram -O binary $BUILD_DIR/$TARGET_NAME $REPORTS/$TARGET_NAME.iram

echo "  - Generating dram file"
$OBJCOPY -S $output_dram -O binary $BUILD_DIR/$TARGET_NAME $REPORTS/$TARGET_NAME.dram
