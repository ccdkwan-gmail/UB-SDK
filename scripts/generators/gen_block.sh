#!/bin/bash

current_dir=$(pwd)
app_name=$1

# Use the SCRIPT_DIR variable to reference files or directories relative to the script's location
echo "Generating new CMakeLists.txt in $current_dir"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
# Traverse up the directory tree until we find the root directory
while [ "$SCRIPT_DIR" != "/" ]; do
    if [ -d "$SCRIPT_DIR/cmake" ]; then
        # Found the root directory!
        break
    fi
    SCRIPT_DIR="$(dirname "$SCRIPT_DIR")"
done

root_dir=$SCRIPT_DIR
SCRIPT_DIR=$(cd $(dirname $0) && pwd)
cat $root_dir/cmake/template.cmake >$current_dir/CMakeLists.txt
sed -i "s/set(LNAME)/set(LNAME $app_name)/" "$current_dir/CMakeLists.txt"