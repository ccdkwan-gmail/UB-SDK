#ifndef CRYPTO_AES_SIV_H
#define CRYPTO_AES_SIV_H
#include "hal/crypto_hal.h"

#include "ub_sdk/crypto/crypto.h"
#include "ub_sdk/crypto/aes.h"

/**
 * @brief AES SIV
 *   https://tools.ietf.org/html/rfc5297#section-2.6
 *   SIV-encrypt takes as input a key of length 256, 384, or 512 bits,
 *   plaintext of arbitrary length, and a vector of associated data AD[ ]
 *   where the number of components in the vector is not greater than 126.
 *   It produces output, which is the concatenation of a 128-bit synthetic
 *   initialization vector and ciphertext whose length is equal to the length
 *   of the plaintext.
 *
 * @param[in] key Encryption Key Variable
 * @param[in] plain Plaintext Variable
 * @param[in] num_aad Number of Elements (Data/Nonces)
 * @param[in] AADs Additional Authentication Data Elements (Data/Nonces)
 * @param[out] cipher  IV||Ciphertext
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_siv_encrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const plain,
                                size_t                     num_aad,
                                const crypt_var_aes *const AADs[],
                                crypt_var_aes *const       cipher);

/**
 * @brief
 *   https://tools.ietf.org/html/rfc5297#section-2.7
 *   SIV-decrypt takes as input a key of length 256, 384, or 512 bits,
 *   iv_crypt, which represents a synthetic initialization vector V
 * concatenated with a ciphertext C, and a vector of associated data AD[ ]
 * where the number of components in the vector is not greater than 126. It
 * produces the original plaintext and checks if the decrypted IV is correct or
 * not
 *
 * @param[in] key Decryption Key Variable
 * @param[in] cipher Ciphertext Variable
 * @param[in] num_elem Number of Elements (Data/Nonces)
 * @param[in] AADs Additional Authentication Data Elements (Data/Nonces)
 * @param[out] plain Decrypted Plaintext Variable
 * @return ub_err_t Error Code
 */
ub_err_t crypto_aes_siv_decrypt(const crypt_var_aes *const key,
                                const crypt_var_aes *const cipher,
                                size_t                     num_elem,
                                const crypt_var_aes *const AADs[],
                                crypt_var_aes *const       plain);

#endif /* CRYPTO_AES_SIV_H */
