#!/bin/bash

# Set the binary file path and keyword
binary_file="build/lib/bootloader/bootloader"
keyword=".bss"

# Get the section headers and loop through them
sections=$(readelf -S "$binary_file")
while IFS= read -r line; do
  # Check if the section name contains the keyword
  if [[ $line == *"$keyword"* ]]; then
    # Extract the section size and print it
    size=$(echo "$line" | awk '{print $7}')
    echo "$keyword section size: $size"
  fi
done <<< "$sections"