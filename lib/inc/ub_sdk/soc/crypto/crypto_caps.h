#ifndef CRYPTO_CAPS_H
#define CRYPTO_CAPS_H

#include "ub_sdk/platform/common.h"

#define CRYPTO_TIMEOUT          (90000000)
#define CRYPTO_MSG_NUM_MAX      (15)
#define CRYPTO_MESSAGE_SIZE_MAX (2047)
#define CRYPTO_CAPS_FIFO_SIZE   (256)

#define CRYPTO_HAS_HW_CHECKSUM

#define CRYPTO_ECC_COORDINATE_LEN (32)
#define CRYPTO_ECC_PARITY_LEN     (1)

#define CRYPTO_ECC_MP_MOD_MAX_LEN (32)

/* ME Specifications */
#define CRYPTO_ME_MAX_EXPONENT_LEN (32)
#define CRYPTO_ME_MAX_MODULAR_LEN  (512)
#define CRYPTO_ME_MAX_BASE_LEN     (512)
#define CRYPTO_ME_MIN_MODULAR_LEN  (24)
#define CRYPTO_ME_MIN_BASE_LEN     (24)
#define CRYPTO_ME_PADDING          (16)
#define CRYPTO_ME_INTR_PARAMS_NUM  (2)

/* MP BN Operations Specifications */
#define CRYPTO_MLT_REQUIRES_PADDING (3)
#define CRYPTO_ADD_MAX_OPERAND_LEN  (254)
#define CRYPTO_SUB_MAX_OPERAND_LEN  (255)
#define CRYPTO_MLT_MAX_OPERAND_LEN  (71)
#define CRYPTO_ADDMOD_OPERAND_LEN   (32)
#define CRYPTO_SUBMOD_OPERAND_LEN   (32)
#define CRYPTO_MLTMOD_OPERAND_LEN   (32)
#define CRYPTO_MLT2MOD_OPERAND_LEN  (32)
#define CRYPTO_SQRT_OPERAND_LEN     (32)
#define CRYPTO_CMP_OPERANDS_SUM_LEN (256)

/* AES Specifications */
#define CRYPTO_AES_AKW_MAX_MSG_LEN  (256)
#define CRYPTO_AES_CBC_MAX_MSG_LEN  (2032)
#define CRYPTO_AES_CTR_MAX_MSG_LEN  (2032)
#define CRYPTO_AES_CMAC_MAX_MSG_LEN (2032)
#define CRYPTO_AES_CMAC_MAX_MSG_LEN (2032)

/* DES Specifications */
#define CRYPTO_DES_CBC_MAX_MSG_LEN  (2040)
#define CRYPTO_3DES_CBC_MAX_MSG_LEN (2040)

/* CHACHA20 Specifications */
#define CRYPTO_CHACHA20_MAX_MSG_LEN (512 * 2)

/* Hash Specifications */
#define CRYPTO_HASH_MAX_MSG_LEN        (2047)
#define CRYPTO_HMAC_MD4_KEY_MAX_LEN    (64)
#define CRYPTO_HMAC_MD5_KEY_MAX_LEN    (64)
#define CRYPTO_HMAC_SHA1_KEY_MAX_LEN   (64)
#define CRYPTO_HMAC_SHA256_KEY_MAX_LEN (64)
#define CRYPTO_HMAC_SHA384_KEY_MAX_LEN (128)
#define CRYPTO_HMAC_SHA512_KEY_MAX_LEN (128)

/* KDF Specifications */
#define CRYPTO_KDF_MSG_MAX_LEN     (2047)
#define CRYPTO_KDF_PRF_PADDING     (1)
#define CRYPTO_KDF_HKDF_PADDING    (1)
#define CRYPTO_KDF_IEEEKDF_PADDING (2)
#define CRYPTO_KDF_KDFD_PADDING    (4)
#define CRYPTO_KDF_PBKDF2_PADDING  (4)
#define CRYPTO_KDF_KEY_MAX_LEN     (32)

/**
 * @brief WPS KDF HW Implementation Requires that Desired Output Derived Key to
 * be a pre-set value such as 16/24/32/48/64/88
 *
 */
#define CRYPTO_KDFD_PRESET_OUT_LEN_REQUIRED

/**
 * @brief H-Kdf RFC 5869 Modes have Presets Output Length, otherwise won't work
 * properly
 *
 */
#define CRYPTO_HKDF_PRESET_OUT_LEN_REQUIRED

/**
 * @brief Crypto HW PRNG Expect a defined length of seed
 *
 */
#define CRYPTO_PRNG_PRESET_SEED_LEN (8)

/**
 * @brief Crypto HW Checksum Shall be given Result Register Values, otherwise,
 * undesired writings will occurs as per given cached register value
 *
 */
#define CRYPTO_CKS_REQUIRES_RSL_REG

#endif /* CRYPTO_CAPS_H */
