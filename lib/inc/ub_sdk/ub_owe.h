#ifndef UB_OWE_H
#define UB_OWE_H

#include "ub_sdk/wlan/wlan_structs.h"

/**
 * @brief Check if UB Scan Entry is OWE AKM
 *
 * @param entry Ubilite Scan Entry
 * @return true if Scan Entry is OWE and OWE Feature is enabled
 * @return false  if Not an OWE Entry or OWE Feature is not enabled yet
 */
bool scan_entry_is_owe(ub_scan_entry_t *entry);

/**
 * @brief OWE(Enhanced-Open) Feature Enable
 *
 */
void owe_feature_enable();

#endif /* UB_OWE_H */
