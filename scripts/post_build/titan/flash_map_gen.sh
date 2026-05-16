#!/bin/bash

# Function to print the table header
print_header() {
    printf "| %-17s | %-17s | %-13s | %-23s |\n" "Start Address" "End Address" "Length" "Description"
    printf "|-------------------|-------------------|---------------|-------------------------|\n"
}

# Function to print a table row
print_row() {
    printf "| %-17s | %-17s | %-13s | %-23s |\n" "$1" "$2" "$3" "$4"
}

# Main script
print_header >"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00000000" "0x4FFFF" "0x50000" "APP 1 main FW" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00050000" "0x50FFF" "0x1000" "SW BL HEADER 1" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00051000" "0x51FFF" "0x1000" "SW BL HEADER 2" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00052000" "0x52FFF" "0x1000" "SW BL Public Key" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00053000" "0x53FFF" "0x1000" "APP FW COMMON HEADER" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00054000" "0x54FFF" "0x1000" "APP 1 HEADER" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00055000" "0x55FFF" "0x1000" "APP 2 HEADER" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00056000" "0x56FFF" "0x1000" "App 1 miniFW Header" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00057000" "0x66FFF" "0x10000" "App 1 miniFW" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00067000" "0x67FFF" "0x1000" "App 2 miniFW Header" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00068000" "0x77FFF" "0x10000" "App 2 miniFW" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00078000" "0x78FFF" "0x1000" "Operation mode" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00079000" "0x79FFF" "0x1000" "User specific section" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x00080000" "0x9FFFF" "0x20000" "SW BL FW" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
print_row "0x000A0000" "0xEFFFF" "0x50000" "APP 2 main FW" >>"$FW_BUILD_REPORTS_DIR/FLASH_MAP"
