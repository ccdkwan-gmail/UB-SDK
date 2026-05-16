#ifndef UTILS_H
#define UTILS_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/platform/cpu_util.h"

#define UTILS_MIN(x, y) (((x) < (y)) ? (x) : (y))
#define UTILS_MAX(x, y) (((x) > (y)) ? (x) : (y))

/**
 * @brief Value Range Selector
 *
 * @param x_  Buffer Extracting from
 * @param startpos_ Starting Offset to extract from the buffer
 * @param endpos_ Ending Offset to extract from the buffer
 *
 */
#define UTILS_RANGE_SELECT(x_, startpos_, endpos_)                \
	(U_ASSERT(((endpos_) >= (startpos_)) && ((startpos_) >= 0) && \
	          ((endpos_) < (sizeof((x_)) << 3))),                 \
	 (((x_) >> (startpos_)) & ((1ULL << ((endpos_) - (startpos_) + 1)) - 1)))

/**
 * @brief Bit Value Extractor
 *
 * @param x_  Buffer Extracting from
 * @param bit_ Bit Index to extract value from
 *
 */
#define UTILS_BIT_SELECT(x_, bit_) (((x_) >> (bit_)) & 1)

#ifndef UTILS_BIT_ULL
/**
 * @brief Unsigned Long Long Bit Left-Shifting Value Getter
 *
 */
#define UTILS_BIT_ULL(x) (1ULL << (x))
#endif

#ifndef UTILS_BIT_INDEX
/**
 * @brief Bit Value Left-Shifting
 *
 */
#define UTILS_BIT_INDEX(x) (1 << (x))
#endif

/**
 * @brief Ceiled Divider
 *
 * @param x Dividend Operand
 * @param y Divisor Operand
 *
 * @return Ceiled Value
 */
#define UTILS_DIV_CEIL(x, y) (x / y + !!(x % y))

/**
 * @brief Round UP Divider
 *
 * @param n Dividend Operand
 * @param d Divisor Operand
 *
 * @return Round UP Divided Value
 */
#define UTILS_DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))

/**
 * @brief Register Bit Setter
 *
 * @param r Register Address
 * @param b Bit Index to set
 *
 */
#define UTILS_REG_BIT_SET(r, b) (SET32(r, GET32(r) | UTILS_BIT_INDEX(b)))

/**
 * @brief Register Bit Clear
 *
 * @param r Register Address
 * @param b Bit Index to clear
 *
 */
#define UTILS_REG_BIT_CLR(r, b) (SET32(r, GET32(r) & ~UTILS_BIT_INDEX(b)))

/**
 * @brief Setting Bits in a bitmap within a given range
 *
 * @param[in] BMP Bitmap to be manipulated
 * @param[in] L_POS Left Bit Position(!=Index) starting from 1
 * @param[in] R_POS Right Bit Position(!=Index) starting from 1
 *
 * @return manipulated Bitmap values where Bits in given range are set
 */
#define UTILS_BIT_SET_RANGE(BMP, L_POS, R_POS)                           \
	({                                                                   \
		int _range_ = (((1 << (L_POS - 1)) - 1) ^ ((1 << (R_POS)) - 1)); \
		_range_     = (BMP | _range_);                                   \
		_range_;                                                         \
	})

/**
 * @brief Set specific value into a bitmap range
 *
 * @param[in] BMP Bitmap to be manipulated
 * @param[in] VAL Value to be set in the given range
 * @param[in] START Start range index, inclusive
 * @param[in] END End range index, inclusive
 *
 * @return manipulated Bitmap values where Bits in given range are set to given
 * value
 */
#define UTILS_BIT_SET_VALUE_RANGE(BMP, VAL, START, END)       \
	({                                                        \
		int    __num_bits__ = END - START + 1;                \
		size_t __bmp__      = BMP;                            \
                                                              \
		size_t __mask__ = ((1 << __num_bits__) - 1) << START; \
		__bmp__ &= ~__mask__;                                 \
		__bmp__ |= (VAL << START) & __mask__;                 \
		__bmp__;                                              \
	})

/**
 * @brief Array Size Getter
 *
 * @param a Array to compute size for
 *
 */
#define UTILS_ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

/**
 * @brief Check if FLag is set into Flags
 *
 * @param FLAG Flag to look for
 * @param FLAGS Flags to look into
 *
 * @return true or false
 */
#define UTILS_IS_SET(FLAG, FLAGS) ((FLAGS & FLAG) != 0)

/**
 * @brief set Flag into Flags
 *
 * @param FLAG Flag to be set
 * @param FLAGS Flags to set into
 *
 */
#define UTILS_SET_FLAG(FLAG, FLAGS) (FLAGS |= FLAG)

/**
 * @brief Clear Flag into Flags
 *
 * @param FLAG Flag to be Cleared
 * @param FLAGS Flags to Clear into
 *
 */
#define UTILS_CLR_FLAG(FLAG, FLAGS) (FLAGS &= ~FLAG)

/**
 * @brief Get minimum between two values
 *
 * @param x First Operand
 * @param y Second Operand
 *
 * @return minimum value or y operand if equal
 */
#define UTILS_MIN_GET(x, y) (((x) < (y)) ? (x) : (y))

/**
 * @brief Get maximum between two values
 *
 * @param x First Operand
 * @param y Second Operand
 *
 * @return maximum value or y operand if equal
 */
#define UTILS_MAX_GET(x, y) (((x) > (y)) ? (x) : (y))

/**
 * @brief Convert IEEE TU Timer Format to Micro Seconds
 *
 * @param x TU Value to be converted
 *
 * @return Converted Micro Seconds Value
 */
#define UTILS_TU_TO_US(x) (x << 10)

/**
 * @brief Convert Micro Seconds to IEEE TU Timer Format
 *
 * @param x Micro-Seconds Value to be converted
 *
 * @return Converted IEEE TU Value
 */
#define UTILS_US_TO_TU(x) (x >> 10)

/**
 * @brief Convince Static-Analyzer that argument x is used to eliminate
 * false-warnings
 *
 */
#define UTILS_UNUSED_ARG(x) ((void)x)

/**
 * @brief Convince Static-Analyzer that label x is used to eliminate
 * false-warnings
 *
 */
#define UTILS_UNUSED_LABEL(x) \
	if (false)                \
		goto x;

/**
 * @brief Cast var to type
 *
 */
#define UTILS_UCAST(type, var) ((type)var)
#define UTILS_U8P(var)         UTILS_UCAST(uint8_t *, var)

/**
 * @brief Convert an input integer to an ASCII char
 */
#define UTILS_INT2CHAR(_INT) (char)(_INT + '0')

/**
 * @brief Finds first set bit in 32-bit input
 *
 * @param bmp 32-bit input bitmap
 *
 * @return First set bit index
 * @return (-1) If no bit is set
 */
static inline int8_t utils_ffs_32(uint32_t const bmp)
{
	if (!bmp) {
		return -1;
	}

	extern const int8_t ffs_lut[32];

	return ffs_lut[((uint32_t)((bmp & -bmp) * 0x077CB531U)) >> 27];
}

/**
 * @brief Extract Size of a struct member
 *
 * @param parent member parent Struct Type
 * @param member member of the parent structure
 * @return size of the member in the parent structure
 */
#define UTILS_SIZEOF_STRUCTMEMBER(parent, member) \
	(sizeof(((parent *)0)->member))

/**
 * @brief Invoke Callback if assigned
 *
 */
#define UTILS_CALL_IF_SET(_CB_, ...) \
	({                               \
		if (_CB_)                    \
			_CB_(__VA_ARGS__);       \
	})

/**
 * @brief Get First bit set in LSB Order of an unsigned byte
 *
 * @param bmp BMP to extract from
 * @return int8_t index of the first bit set
 */
int8_t utils_ffs_8(uint8_t const bmp);

/**
 * @brief Extract Leading Bit in registers or alligned addresses
 *
 * @param ls_reg Least Significant Reg
 * @param ms_reg Most Significant Reg
 * @return size_t length in bits
 */
size_t utils_reg_leading_bit_get(uint32_t *ls_reg, uint32_t *ms_reg);

/**
 * @brief Get the minimum Buffer object value pointer
 *
 * @param a1 First Buffer Operand
 * @param a2 Second Buffer Operand
 * @param l Length to look for values in the buffers
 * @param msb Look in MSB Order? true, else false
 * @return uint8_t* Minimum Operand Buffer Pointer
 */
uint8_t *utils_min_buff_get(const uint8_t *a1, const uint8_t *a2,
                            const uint16_t l, const uint8_t msb);

/**
 * @brief Check if given buffer is set of zeroes
 *
 * @param a Buffer to look into
 * @param n number of Bytes to look for
 * @return true if buffer is clear
 * @return false if buffer is not clear
 */
static inline bool utils_buff_is_zeroes(const uint8_t a[], const size_t n)
{
	size_t i;
	for (i = 0; i < n; i++) {
		if (a[i] != 0) {
			return false;
		}
	}
	return true;
}

/**
 * @brief swap two bytes
 *
 * @param x First Byte
 * @param y Second Byte
 */

static inline void utils_byte_swap(char *x, char *y)
{
	char t = *x;
	*x     = *y;
	*y     = t;
}

/**
 * @brief Reverse Buffer Upside-Down
 *
 * @param[in,out] buffer Buffer to be reversed
 * @param[in] i starting offset to reverse from
 * @param[in] j ending offset to reverse to
 * @return char* reversed buffer
 */
static inline char *utils_buff_reverse(char *buffer, int i, int j)
{
	while (i < j) {
		utils_byte_swap(&buffer[i++], &buffer[j--]);
	}

	return buffer;
}

/**
 * @brief reverses input array @p in and saves the result in @p out
 *
 * @param in
 * @param out
 * @param len
 * @return char*
 */

/**
 * @brief Reverse Buffer from Byte Order to opposite into another buffer
 *
 * @param in Input Buffer to be reversed
 * @param out Reversed Output Buffer
 * @param len Length of the buffer to be reversed
 * @return char* Pointer to the reversed buffer
 */
static inline char *utils_buff_reverse_into(const char *in, char *const out,
                                            const size_t len)
{
	for (size_t i = 0; i < len; i++) {
		out[len - 1 - i] = in[i];
	}
	return out;
}

/* Memory Allignment Exception-Free Single-Precision Compare */

/**
 * @brief Check if Pointer dereference is equal to a value
 *
 * @details used to eliminate memory allignment issues in single precision
 * dereferencing
 *
 * @param a_p Pointer to be dereferenced
 * @param value Value to be checked for
 *
 * @return is_eql shall be checked for false or true
 */
#define UTILS_ISEQL_LOOP_OF_BYTES(a_p, value)              \
	bool is_eql = true;                                    \
	for (int i = 0; i < (int)sizeof(typeof(value)); i++) { \
		if (a_p[i] != (((uint8_t *)(&value))[i])) {        \
			is_eql = false;                                \
			break;                                         \
		}                                                  \
	}

/**
 * @brief Check if Pointer dereference is Smaller than a value
 *
 * @details used to eliminate memory allignment issues in single precision
 * dereferencing
 *
 * @param a_p Pointer to be dereferenced
 * @param value Value to be checked for
 *
 * @return is_a_min shall be checked for false or true
 */
#define UTILS_GETMIN_LOOP_OF_BYTES(a_p, value)                          \
	bool is_a_min = true;                                               \
	for (int i = 0; i < (int)sizeof(typeof(value)); i++) {              \
		if (a_p[i] != (((uint8_t *)(&value))[i])) {                     \
			is_a_min = (a_p[i] >= (uint8_t)(&value)[i]) ? false : true; \
			break;                                                      \
		}                                                               \
	}

/**
 * @brief Static Inline Function Definition Constructor for ISEQL of bit_len
 *
 * @param bit_len Length of bit operation to execute
 *
 */
#define UTILS_ISEQL_CTOR(bit_len)                                     \
	static inline bool UTILS_ISEQL_##bit_len(const uint8_t    *a,     \
	                                         uint##bit_len##_t value) \
	{                                                                 \
		UTILS_ISEQL_LOOP_OF_BYTES(a, value);                          \
		return is_eql;                                                \
	}

/**
 * @brief Static Inline Function Definition Constructor for is_A_MIN of bit_len
 *
 * @param bit_len Length of bit operation to execute
 *
 */
#define UTILS_IS_A_MIN_CTOR(bit_len)                                     \
	static inline bool UTILS_IS_A_MIN_##bit_len(const uint8_t    *a,     \
	                                            uint##bit_len##_t value) \
	{                                                                    \
		UTILS_GETMIN_LOOP_OF_BYTES(a, value);                            \
		return is_a_min;                                                 \
	}

/**
 * @brief Static Inline Function Definition Constructor for Comparision of
 * bit_len
 *
 * @param bit_len Length of bit operation to execute
 *
 */
#define UTILS_CMP_CTOR(bit_len)                                       \
	static inline int8_t UTILS_CMP_##bit_len(const uint8_t    *a,     \
	                                         uint##bit_len##_t value) \
	{                                                                 \
		UTILS_ISEQL_LOOP_OF_BYTES(a, value);                          \
		if (is_eql) {                                                 \
			return 0;                                                 \
		} else {                                                      \
			UTILS_GETMIN_LOOP_OF_BYTES(a, value);                     \
			return (is_a_min ? -1 : 1);                               \
		}                                                             \
	}

/**
 * @brief Constructed ISEQL of bit Length 16
 *
 */
UTILS_ISEQL_CTOR(16)

/**
 * @brief Constructed ISEQL of bit Length 32
 *
 */
UTILS_ISEQL_CTOR(32)

/**
 * @brief Constructed IS_A_MIN of bit Length 16
 *
 */
UTILS_IS_A_MIN_CTOR(16)

/**
 * @brief Constructed IS_A_MIN of bit Length 32
 *
 */
UTILS_IS_A_MIN_CTOR(32)

/**
 * @brief Constructed CMP of bit Length 16
 *
 */
UTILS_CMP_CTOR(16)

/**
 * @brief Constructed CMP of bit Length 32
 *
 */
UTILS_CMP_CTOR(32)

/* Memory Allignment Exception-Free Getters & Setters */

/**
 * @brief Big Endianness 16 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint16_t unsigned 16b value
 */
static inline uint16_t UTILS_GET_BE16(const uint8_t *a)
{
	return (a[0] << 8) | a[1];
}

/**
 * @brief Little Endianness 16 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint16_t unsigned 16b value
 */
static inline uint16_t UTILS_GET_LE16(const uint8_t *a)
{
	return (a[1] << 8) | a[0];
}

/**
 * @brief Big Endianness 24 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint32_t unsigned 24b value
 */
static inline uint32_t UTILS_GET_BE24(const uint8_t *a)
{
	return (a[0] << 16) | (a[1] << 8) | a[2];
}

/**
 * @brief Little Endianness 24 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint32_t unsigned 24b value
 */
static inline uint32_t UTILS_GET_LE24(const uint8_t *a)
{
	return (a[2] << 16) | (a[1] << 8) | a[0];
}

/**
 * @brief Big Endianness 32 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint32_t unsigned 24b value
 */
static inline uint32_t UTILS_GET_BE32(const uint8_t *a)
{
	return ((uint32_t)a[0] << 24) | (a[1] << 16) | (a[2] << 8) | a[3];
}

/**
 * @brief Little Endianness 32 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint32_t unsigned 24b value
 */
static inline uint32_t UTILS_GET_LE32(const uint8_t *a)
{
	return ((uint32_t)a[3] << 24) | (a[2] << 16) | (a[1] << 8) | a[0];
}

/**
 * @brief Big Endianness 64 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint64_t unsigned 64b value
 */
static inline uint64_t UTILS_GET_BE64(const uint8_t *a)
{
	return (((uint64_t)a[0]) << 56) | (((uint64_t)a[1]) << 48) |
	       (((uint64_t)a[2]) << 40) | (((uint64_t)a[3]) << 32) |
	       (((uint64_t)a[4]) << 24) | (((uint64_t)a[5]) << 16) |
	       (((uint64_t)a[6]) << 8) | ((uint64_t)a[7]);
}

/**
 * @brief Little Endianness 64 Bits Getter
 *
 * @param a Pointer to Get from
 * @return uint64_t unsigned 64b value
 */
static inline uint64_t UTILS_GET_LE64(const uint8_t *a)
{
	return (((uint64_t)a[7]) << 56) | (((uint64_t)a[6]) << 48) |
	       (((uint64_t)a[5]) << 40) | (((uint64_t)a[4]) << 32) |
	       (((uint64_t)a[3]) << 24) | (((uint64_t)a[2]) << 16) |
	       (((uint64_t)a[1]) << 8) | ((uint64_t)a[0]);
}

/* PUT Little Endianness */

/**
 * @brief Little Endianness 16 Bits Setter
 *
 * @param a Address to be set into
 * @param val Value to set
 */
static inline void UTILS_PUT_LE16(uint8_t *a, uint16_t val)
{
	a[1] = val >> 8;
	a[0] = val & 0xff;
}

/**
 * @brief Little Endianness 32 Bits Setter
 *
 * @param a Address to be set into
 * @param val Value to set
 */
static inline void UTILS_PUT_LE32(uint8_t *a, uint32_t val)
{
	a[3] = (val >> 24) & 0xff;
	a[2] = (val >> 16) & 0xff;
	a[1] = (val >> 8) & 0xff;
	a[0] = val & 0xff;
}

/**
 * @brief Little Endianness 64 Bits Setter
 *
 * @param a Address to be set into
 * @param val Value to set
 */
static inline void UTILS_PUT_LE64(uint8_t *a, uint64_t val)
{
	a[7] = val >> 56;
	a[6] = val >> 48;
	a[5] = val >> 40;
	a[4] = val >> 32;
	a[3] = val >> 24;
	a[2] = val >> 16;
	a[1] = val >> 8;
	a[0] = val & 0xff;
}

/* PUT BIG ENDIANNESS */

/**
 * @brief Big Endianness 16 Bits Setter
 *
 * @param a Address to be set into
 * @param val Value to set
 */
static inline void UTILS_PUT_BE16(uint8_t *a, uint16_t val)
{
	a[0] = val >> 8;
	a[1] = val & 0xff;
}

/**
 * @brief Big Endianness 32 Bits Setter
 *
 * @param a Address to be set into
 * @param val Value to set
 */
static inline void UTILS_PUT_BE32(uint8_t *a, uint32_t val)
{
	a[0] = (val >> 24) & 0xff;
	a[1] = (val >> 16) & 0xff;
	a[2] = (val >> 8) & 0xff;
	a[3] = val & 0xff;
}

/**
 * @brief Big Endianness 64 Bits Setter
 *
 * @param a Address to be set into
 * @param val Value to set
 */
static inline void UTILS_PUT_BE64(uint8_t *a, uint64_t val)
{
	a[0] = val >> 56;
	a[1] = val >> 48;
	a[2] = val >> 40;
	a[3] = val >> 32;
	a[4] = val >> 24;
	a[5] = val >> 16;
	a[6] = val >> 8;
	a[7] = val & 0xff;
}

/**
 * @brief              Find the greatest common divisor of 2 unsigned integers
 *
 * @param  n1          first operand
 * @param  n2          second operand
 * @return             GCD(n1, n2)
 */
static inline uint32_t utils_math_gcd(uint32_t n1, uint32_t n2)
{
	while (n1 != n2) {
		if (n1 > n2)
			n1 -= n2;
		else
			n2 -= n1;
	}
	return n1;
}

/**
 * @brief PRNG Seed Setter
 *
 * @param[in] seed PRNG 50-bits Seed Value
 */
void utils_prng_seed_set(uint64_t seed);

/**
 * @brief Give a 32-bit PRNG value
 *
 * @return 32-bit PRNG-based Value
 */
uint32_t utils_prng_rand32();

/**
 * @brief True Random Number Generator
 *
 * @return uint32_t TRNG Value
 */
uint32_t utils_trng32();

/**
 * @brief ASCII String to Integer Convertor
 *
 * @param[in] str Input ASCII String
 * @return int Converted Integer Value
 */
int utils_atoi(char const *const str);

/**
 * @brief ASCII String to 64-Integer Convertor
 *
 * @param[in] str Input ASCII String
 * @return int Converted 64-Integer Value
 */
int64_t utils_atoi64(char const *const str);

/**
 * @brief Check if Character is Hex-Based ASCII Value
 *
 * @param[in] c character to be checked
 * @return uint8_t true or false
 */
uint8_t utils_ascii_ishex(const char c);

/**
 * @brief Check if Character is Digit ASCII Value
 *
 * @param[in] c character to be checked
 * @return uint8_t true or false
 */
uint8_t utils_ascii_isdigit(const char c);

/**
 * @brief  Convert one decimal character to integer (0 to 9)
 *
 * @param c
 * @return uint8_t
 */
uint8_t utils_ascii_digit2int(const char c);

/**
 * @brief Converts one hexadecimal character to integer (0 to 15)
 *
 * @param c Hex-value cahracter to decimal convertor
 * @return uint8_t decimal converted hex ascii value
 */
uint8_t utils_ascii_ub_hex2int(const char c);

/**
 * @brief Converts hexadecimal string to unsigned 32-bit
 *
 * @param s Convert HEx-Based Value to Unsigned 32Bits
 * @return uint32_t Converted 32Bits
 */
uint32_t utils_ascii_hex2u32(const char *s);

/**
 * @brief Converts an integer value to a null-terminated string using the
 * specified base and stores the result in the array given by str parameter.
 *
 * @details   If base is 10 and value is negative, the resulting string is
 * preceded with a minus sign (-). With any other base, value is always
 * considered unsigned.
 *
 * @note   str should be an array long enough to contain any possible value:
 *  (sizeof(int)*8+1) for radix=2, i.e. 17 bytes in 16-bits platforms and 33 in
 *  32-bits platforms.
 *
 * @param value Integer value to be converted unto ascii integer value
 * @param buffer buffer to convert value into
 * @param base Base of conversion, either Base-2, Base-16 or Base-10
 * @return char* Converted to ASCII Buffer
 */
char *utils_ascii_itoa(int value, char *buffer, int base);

/**
 * @brief Absolute Value of input integer value
 *
 * @param val Integer Number Value
 * @return int Absolute Number
 */
int utils_math_abs(int val);

/**
 * @brief Align Pointer to next Modulo 8 Pointer
 *
 * @param ptr Pointer to be aligned
 * @return size_t value of performed alignments in Bytes
 */
size_t utils_align_pointer(void **ptr);

/**
 * @brief Extract Leading Bit index in a buffer in MSB Order
 *
 * @param buffer Buffer to be examinated
 * @param size Lenght of the buffer
 * @return size_t Index of the Leading Bit in MSB Order
 */
size_t utils_extractLeadingBitIndex(uint8_t *buffer, size_t size);

/**
 * @brief Convert ASCII hex string into binary data
 *
 * @param hex ASCII hex string (e.g., "01ab")
 * @param buf Buffer for the binary data
 * @param len of the text to convert in bytes (of buf); hex will be
 * double this size Returns: 0 on success, -1 on failure (invalid hex string)
 *
 * @return int 0 on success, -1 on failure (invalid hex string)
 */
int utils_ascii_hexstr2bin(const char *hex, uint8_t *buf, size_t len);

/**
 * @brief Convert Binary Data(Byte Array) to ASCII Hex String
 *
 * @param bytearr Byte Array Value Pointer
 * @param bytearr_len Byte Array Length
 * @param hexstr Converted Hex String with Allocated Buffer of  (bytearr_len *
 * 2) + 1
 * @return int 0 on sucess, -1 on input error failure
 */
int utils_ascii_bin2hexstr(uint8_t *bytearr, size_t bytearr_len,
                           uint8_t *hexstr);

/**
 * @brief Counts the number of set bits in the given 32-bit number using Brian
 * Kernighan's algorithm.
 *
 * This function efficiently counts the set bits in a 32-bit number by
 * repeatedly clearing the least significant bit set in the number until it
 * becomes zero.
 *
 * @param value The 32-bit number
 *
 * @return The number of set bits
 */
static inline int utils_count_set_bits(uint32_t value)
{
	int count = 0;
	while (value) {
		value &= (value - 1);
		count++;
	}
	return count;
}

/*
 *Right-shift: X >>= count
 */
int utils_arr_rshift_bit(uint8_t *buf_in, uint16_t len, uint8_t *buf_out,
                         const uint16_t count);

/*
 *Left-shift: X <<= count
 */
int utils_arr_lshift_bit(uint8_t *buf_in, uint16_t *len_p, uint8_t *buf_out,
                         const uint16_t count);

#endif /* UTILS_H */
