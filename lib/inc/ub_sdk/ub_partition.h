#ifndef UB_PARTITION_H
#define UB_PARTITION_H

#include "ub_sdk/partition/partition_types.h"
#include "ub_sdk/partition/partition_structs.h"

typedef struct partition_entry_t partition_entry_t;

/**
 * @brief 
 * 
 * @param cpu_num 
 * @return partition_entry_t* 
 */
partition_entry_t *partition_get_cmn_header(uint8_t cpu_num);

/**
 * @brief 
 * 
 * @param cpu_num 
 * @return partition_entry_t* 
 */
partition_entry_t *partition_get_pkey(uint8_t cpu_num);

/**
 * @brief
 *
 * @return partition_entry_t*
 */
partition_entry_t *partition_get_user_data();

/**
 * @brief
 *
 * @return partition_entry_t*
 */
partition_entry_t *partition_get_prov_data();

#endif /* UB_PARTITION_H */
