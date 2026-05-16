#ifndef PARTITION_STRUCTS_H
#define PARTITION_STRUCTS_H

#include "ub_sdk/platform/common.h"

/**
 * @enum partition_entry_t
 *
 * Members:
 * - `name`: Partition name
 * - `type`: Type of the partition
 * - `subtype`: SubType of the partition
 * - `header_addr`: header start addr
 * - `start_addr`: image start addr in case of app/bl types which contains app
 * images
 * - `size`: Size of the partition
 * - `attributes`: Attributes (optional)
 * - `cpu_target`: 0 for CPU0, 1 for CPU1, 0xFF for none
 * - `bootable`: 0 for flash, 1 for rram, 0xFF for none
 */
typedef STRUCT_PACKED_BEGIN struct partition_entry_t {
	char                   name[PARTITION_NAME_LEN];
	partition_type_t       type;
	partition_subtype_t    subtype;
	uint32_t               header_addr;
	uint32_t               start_addr;
	uint32_t               size;
	partition_attributes_t attributes;
	partition_cpu_target_t cpu_target;
	partition_bootable_t   bootable;
	uint8_t                reserved[7];
} STRUCT_PACKED_STRUCT partition_entry_;

/**
 * @enum partition_table_t
 *
 * Members:
 * - `magic_number`: Identifier for validation
 * - `version`: Version of the partition table format
 * - `num_partitions`: Number of partitions in use
 */
typedef STRUCT_PACKED_BEGIN struct {
	char     magic_number[8];
	uint32_t version;
	uint32_t num_partitions;
} STRUCT_PACKED_STRUCT partition_table_header_t;

#endif /* PARTITION_STRUCTS_H */
