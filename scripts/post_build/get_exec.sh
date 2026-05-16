#!/bin/bash

TARGET_NAME=$1
BUILD_DIR=$PWD
REPORTS=$BUILD_DIR/reports

if [ -f "$BUILD_DIR/$TARGET_NAME" ]; then
    TARGET_EXEC_PATH="$BUILD_DIR/$TARGET_NAME"
elif [ -f "$BUILD_DIR/$TARGET_NAME.elf" ]; then
    TARGET_EXEC_PATH="$BUILD_DIR/$TARGET_NAME.elf"
else
    echo "TARGET not found"
    exit -1
fi

TARGET_LIB_PATH=$BUILD_DIR/lib$TARGET_NAME.a
