#ifndef UB_DEVICE_H
#define UB_DEVICE_H

#include "ub_sdk/identity/defs.h"
#include "ub_sdk/utils/ub_err.h"

#define DEVICE_VENDOR           "Ubilite"
#define DEVICE_MODEL            "UB-Titan"
#define DEVICE_VERSION          "UB-1.0"
#define DEVICE_SERIAL_NUM_DUMMY "123abcdef123"

extern uint8_t device_uuid[UUID_LEN];

typedef struct {
	struct {
		uint8_t value[UB_MANUFACTURER_MAX_LEN];
		uint8_t len;
	} manufacturer;

	struct {
		uint8_t value[UB_MODEL_NAME_MAX_LEN];
		uint8_t len;
	} model_name;

	struct {
		uint8_t value[UB_MODEL_NUMBER_MAX_LEN];
		uint8_t len;
	} model_num;

	struct {
		uint8_t value[UB_SERIAL_NUMBER_MAX_LEN];
		uint8_t len;
	} serial_num;

	struct {
		uint8_t value[UB_DEV_NAME_MAX_LEN];
		uint8_t len;
	} device_name;

	uint8_t uuid[UUID_LEN];

} device_identity_t;

/**
 * @brief Device Identity Constructor
 *
 * @param[in] manufacturer Manufacturer Name
 * @param[in] manufacturer_len Manufacturer Name Length of UB_MANUFACTURER_MAX_LEN
 * @param[in] model_name Model Name
 * @param[in] model_name_len Model Name Length of UB_MODEL_NAME_MAX_LEN
 * @param[in] model_num  Model Number
 * @param[in] model_num_len Model Number Length of UB_MODEL_NUMBER_MAX_LEN
 * @param[in] serial_num Serial Number
 * @param[in] serial_num_len Serial Number Length of UB_SERIAL_NUMBER_MAX_LEN
 * @param[in] device_name Device Name
 * @param[in] device_name_len  Device Name Length of UB_DEV_NAME_MAX_LEN
 * @param[in] uuid UUID of 16B Length
 * @param[out] identity Constructed Identity
 * @return ub_err_t Error Code
 */
ub_err_t device_identity_ctor(
	const uint8_t *const manufacturer, const uint8_t manufacturer_len,
	const uint8_t *const model_name, const uint8_t model_name_len,
	const uint8_t *const model_num, const uint8_t model_num_len,
	const uint8_t *const serial_num, const uint8_t serial_num_len,
	const uint8_t *const device_name, const uint8_t device_name_len,
	const uint8_t *const uuid, device_identity_t *identity);

/**
 * @brief Device Identity Getter
 *
 * @return device_identity_t* Pointer to Local Device Identity
 */
device_identity_t *device_identity_get();

/**
 * @brief Device Identity Pointer Setter
 *
 * @param[in] identity Constructed Identity to be set
 * @return ub_err_t Error Code
 */
ub_err_t device_identity_set(device_identity_t *identity);

enum device_states_e {
	DEVICE_STATE_SLEEP1,
	DEVICE_STATE_SLEEP2,
	DEVICE_STATE_SLEEP3,
	DEVICE_STATE_SLEEP4,
	DEVICE_STATE_NUM
};

/**
 * @brief device state
 * @sa enum device_states_e
 */
typedef uint8_t device_states_t;

extern device_states_t device_wu_state;

/**
 * @brief Restarts soc from sleep2 state
 */
void device_restart();

#endif /* UB_DEVICE_H */
