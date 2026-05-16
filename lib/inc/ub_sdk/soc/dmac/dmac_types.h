#ifndef DMAC_TYPES_H
#define DMAC_TYPES_H

#define DMAC_LL_BITSIZE_8  (0)
#define DMAC_LL_BITSIZE_16 (1)
#define DMAC_LL_BITSIZE_32 (2)
#define DMAC_LL_BITSIZE_40 (3)
#define DMAC_LL_BITSIZE_48 (4)
#define DMAC_LL_BITSIZE_64 (5)

#define DMAC_LL_XFER_MEM2PER (0)
#define DMAC_LL_XFER_PER2MEM (1)

typedef enum {
	DMAC_DIR_PER2MEM = 0,
	DMAC_DIR_MEM2PER
} dmac_dir_t;

typedef enum {
	DMAC_INTR_I2C = 0,
	DMAC_INTR_I2S
} dmac_intr_t;

typedef struct dmac_config_s {
	uint8_t contiguous : 1;
	uint8_t direction  : 1;
	uint8_t freeze     : 1;
	uint8_t interrupt  : 1;
	uint8_t sample_size;
} dmac_config_t;

#endif /* DMAC_TYPES_H */
