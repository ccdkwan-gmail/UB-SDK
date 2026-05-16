#ifndef I2C_TYPES_H
#define I2C_TYPES_H

typedef uint32_t i2c_word_t;
/**
 * @brief                              i2c transfer direction
 * @param i2c_XFER_DIR_TX              transmit
 * @param i2c_XFER_DIR_RX              receive
 */
typedef enum
{
	I2C_XFER_DIR_TX = 0,
	I2C_XFER_DIR_RX,
} i2c_xfer_dir_t;

#endif /* I2C_TYPES_H */
