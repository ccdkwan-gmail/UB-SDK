#!/bin/bash

THIS_SCRIPT_DIR=$(dirname "$0")
PROJECT_ROOT=$2
XIP_EN=$3

source $THIS_SCRIPT_DIR/get_exec.sh

# RISCV
PREFIX="riscv32-unknown-elf-"
SCRIPTSDIR=$PROJECT_ROOT/scripts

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
$NM --defined-only --numeric-sort $TARGET_EXEC_PATH >$REPORTS/$TARGET_NAME.sym

echo "  - Generating symbol map report"
$NM --print-size --size-sort --reverse-sort --radix=d $TARGET_EXEC_PATH >$REPORTS/$TARGET_NAME\_sorted.map

echo "  - Generating sorted text symbol map report"
$NM --print-size --size-sort --reverse-sort --radix=d $TARGET_EXEC_PATH | grep -i " t " >$REPORTS/$TARGET_NAME\_text_sorted.map

echo "  - Generating sorted data symbol map report"
$NM --print-size --size-sort --reverse-sort --radix=d $TARGET_EXEC_PATH | grep -i " d " >$REPORTS/$TARGET_NAME\_data_sorted.map

echo "  - Generating sorted bss symbol map report"
$NM --print-size --size-sort --reverse-sort --radix=d $TARGET_EXEC_PATH | grep -i " b " >$REPORTS/$TARGET_NAME\_bss_sorted.map

echo "  - Generating size report"
$SIZE -A -x $TARGET_EXEC_PATH
$SIZE -A -x $TARGET_EXEC_PATH >$REPORTS/$TARGET_NAME.size

echo "  - Generating disassembly"
$OBJDUMP -d -M numeric $TARGET_EXEC_PATH >$REPORTS/$TARGET_NAME.dis

echo "  - Creating binary"
$OBJCOPY -O binary $TARGET_EXEC_PATH $REPORTS/$TARGET_NAME.bin

echo "  - Generating irom file"
$OBJCOPY -S -j .irom.* -O binary $TARGET_EXEC_PATH $REPORTS/$TARGET_NAME.irom

echo "  - Generating drom rodata file"
$OBJCOPY -S -j .drom.* -O binary $TARGET_EXEC_PATH $REPORTS/$TARGET_NAME.drom_ro

echo "  - Generating xip iflash file"
$OBJCOPY -S -j .iram.xip.text -O binary $TARGET_EXEC_PATH $REPORTS/$TARGET_NAME.iflash

echo "  - Generating xip dflash file"
$OBJCOPY -S -j .dram.xip.data -O binary $TARGET_EXEC_PATH $REPORTS/$TARGET_NAME.dflash

echo "  - Generation iram and dram files"
source $SCRIPTSDIR/post_build/generate_sections.sh $REPORTS/$TARGET_NAME.size $REPORTS/$TARGET_NAME.sym

sym_iram_start="0x$(awk '$3 == "_init_start" {print $1}' $REPORTS/$TARGET_NAME.sym)"
sym_iram_end="0x$(awk '$3 == "_iram_other_text_end" {print $1}' $REPORTS/$TARGET_NAME.sym)"
sym_dram_start="0x$(awk '$3 == "_dram_data_start" {print $1}' $REPORTS/$TARGET_NAME.sym)"
sym_dram_end="0x$(awk '$3 == "_dram_data_end" {print $1}' $REPORTS/$TARGET_NAME.sym)"

iram_start=$((sym_iram_start))
iram_end=$((sym_iram_end))
dram_start=$((sym_dram_start))
dram_end=$((sym_dram_end))

iram_full_size=$((iram_end - iram_start))
dram_full_size=$((dram_end - dram_start))

total_memory=0x50000

echo
echo "RAM usage"
echo "*********"
echo

echo "IRAM used size = $iram_full_size bytes"
echo "DRAM used size = $dram_full_size bytes"

used_memory=$((iram_full_size + dram_full_size))
percentage_used=$((used_memory * 100 / total_memory))
echo "RAM memory used for this application: $used_memory bytes"
echo "RAM % used for this application: $percentage_used%"
echo

echo " - Generating dbg file"
$OBJCOPY --only-keep-debug $TARGET_EXEC_PATH $REPORTS/$TARGET_NAME\_dbg

echo " - Removing xip sections from elf"

if [ "$XIP_EN" = "true" ]; then
    $OBJCOPY -R .iram.xip.text $TARGET_EXEC_PATH
    $OBJCOPY -R .dram.xip.data $TARGET_EXEC_PATH
fi
