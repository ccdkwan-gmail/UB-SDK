#ifndef PARTITION_TYPES_H
#define PARTITION_TYPES_H

#include "ub_sdk/platform/common.h"

#define PARTITION_NAME_LEN           (8)
#define PARTITION_TABLE_MAGIC_NUMBER "ub_table"

typedef enum __attribute__((packed)) partition_type {
	PARTITION_TYPE_APP = 0,
	PARTITION_TYPE_BOOTLOADER,
	PARTITION_TYPE_DATA,
	PARTITION_TYPE_XIP,
	PARTITION_TYPE_NONE = 0xFF,
} partition_type_t;

typedef enum __attribute__((packed)) partition_subtype {
	PARTITION_SUBTYPE_SLOT_0 = 0,
	PARTITION_SUBTYPE_SLOT_1,
	PARTITION_SUBTYPE_TEXT,
	PARTITION_SUBTYPE_RODATA,
	PARTITION_SUBTYPE_NONE = 0xFF,
} partition_subtype_t;

typedef enum __attribute__((packed)) partition_attributes {
	PARTITION_ATTRIBUTE_MINI = 0,
	PARTITION_ATTRIBUTE_MAIN,
	PARTITION_ATTRIBUTE_NONE = 0xFF,
} partition_attributes_t;

typedef enum __attribute__((packed)) partition_cpu_target {
	PARTITION_CPU_TARGET_0 = 0,
	PARTITION_CPU_TARGET_1,
	PARTITION_CPU_TARGET_NONE = 0xFF,
} partition_cpu_target_t;

typedef enum __attribute__((packed)) partition_bootable {
	PARTITION_BOOTABLE_FLASH = 0,
	PARTITION_BOOTABLE_RRAM,
	PARTITION_BOOTABLE_NONE = 0xFF,
} partition_bootable_t;

#endif /* PARTITION_TYPES_H */
