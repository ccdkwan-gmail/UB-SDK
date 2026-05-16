#ifndef MIB_CONFIG_H
#define MIB_CONFIG_H

#include "ub_sdk/platform/common.h"

/* High Throughput */
#define dot11HighThroughputOptionImplemented CONFIG_HT_EN

/* RSNA */
#define dot11RSNAOptionImplemented CONFIG_RSNA_EN

/* FTM */
#define dot11FineTimingMsmtInitActivated CONFIG_FineTimingMsmtInitActivated

/* RSNA protected management frames */
#define dot11RSNAProtectedManagementFramesActivated CONFIG_PMF_EN

#endif /* MIB_CONFIG_H */
