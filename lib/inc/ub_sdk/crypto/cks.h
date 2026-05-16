#ifndef CRYPTO_CKS_H
#define CRYPTO_CKS_H

#include "ub_sdk/crypto/crypto.h"

/**
 * @brief Computes the 2Bytes checksum
 *
 * @param data input data value
 * @param data_len input data length
 * @return uint16_t final hw checksum value
 */
uint16_t crypto_cks(const void *data, int data_len);

#endif /* CRYPTO_CKS_H */
