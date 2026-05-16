#!/bin/bash

exit 0

source get_exec.sh

# RISCV
PREFIX="riscv32-unknown-elf-"

# Tools
CC=$PREFIX"gcc"
AR=$PREFIX"ar"
NM=$PREFIX"nm"
READELF=$PREFIX"readelf"
SIZE=$PREFIX"size"
OBJDUMP=$PREFIX"objdump"
OBJCOPY=$PREFIX"objcopy"

mkdir -p $REPORTS

echo "  - Generating symbols report"
$NM $TARGET_LIB_PATH > $REPORTS/$TARGET_NAME.sym

echo "  - Generating size report"
$SIZE -A -x $TARGET_LIB_PATH
$SIZE -A $TARGET_LIB_PATH > $REPORTS/$TARGET_NAME.size

echo "  - Generating disassembly"
$OBJDUMP -d -M numeric $TARGET_LIB_PATH > $REPORTS/$TARGET_NAME.dis
