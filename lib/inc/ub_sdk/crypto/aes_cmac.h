#ifndef CRYPTO_AES_CMAC_H
#define CRYPTO_AES_CMAC_H

#include "ub_sdk/crypto/crypto.h"
#include "ub_sdk/crypto/aes.h"

/**
 * @brief One-Key CBC MAC (OMAC1) hash with AES
 *
 * @param[in] key: Key for the hash operation
 * @param[in] msg: Pointer to the data area
 * @param[out] out: Buffer for MAC (128 bits, i.e., 16 bytes)
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_cmac(const crypt_var_aes *const key,
                         const crypt_var_aes *const msg,
                         crypt_var_aes *const       out);

#endif /* CRYPTO_AES_CMAC_H */
