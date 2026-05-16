#include "ub_sdk/max98091.h"

#include "ub_sdk/platform/common.h"
#include "ub_sdk/i2c.h"


#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_UI
#define BLOCK        "MAX98091"
#include "ub_sdk/debug/dbglog.h"
#include "ub_sdk/debug/ubi_assert.h"

#define MAX98091_I2C_MASTER_EN             (1)
#define MAX98091_I2C_MASTER_CLK_DIV        (50)
#define MAX98091_I2C_MASTER_CLK_EN         (1)
#define MAX98091_I2C_MASTER_SLAVE_REG_SUPP (1)
#define MAX98091_I2C_MASTER_SLAVE_TEN_BIT  (0)

#define MAX98091_I2C_SLAVE_ADDR    (0x10)
#define MAX98091_I2C_SLAVE_EN      (1)
#define MAX98091_I2C_SLAVE_INTR_EN (1)

void max98091_volup()
{
	int8_t         reg_addr      = 0;
	int8_t         data          = 0;
	static uint8_t sent_bytes[1] = { 0x01 };
	static uint8_t read_byte     = 0;
	static int8_t  read_num      = 0;

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);

	// Left Headphone Amplifier Volume Control Register
	reg_addr = 0x2c;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte == 0x1f) ? 0x1f : (read_byte + 1));
	// Right Headphone Amplifier Volume Control Register
	reg_addr = 0x2d;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte == 0x1f) ? 0x1f : (read_byte + 1));

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);
	reg_addr = 0x2D;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2D= 0x%x\n", read_byte);
}

void max98091_voldown()
{
	int8_t         reg_addr  = 0;
	int8_t         data      = 0;
	static uint8_t read_byte = 0;

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);

	// Left Headphone Amplifier Volume Control Register
	reg_addr = 0x2c;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte == 0x0) ? 0x0 : (read_byte - 1));
	// Right Headphone Amplifier Volume Control Register
	reg_addr = 0x2d;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte == 0x0) ? 0x0 : (read_byte - 1));

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);
	reg_addr = 0x2D;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2D= 0x%x\n", read_byte);
}

void max98091_volmute()
{
	int8_t         reg_addr      = 0;
	int8_t         data          = 0;
	static uint8_t sent_bytes[1] = { 0x01 };
	static uint8_t read_byte     = 0;
	static int8_t  read_num      = 0;

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);

	// Left Headphone Amplifier Volume Control Register
	reg_addr = 0x2c;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte | 0x80));
	// Right Headphone Amplifier Volume Control Register
	reg_addr = 0x2d;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte | 0x80));

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);
	reg_addr = 0x2D;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2D= 0x%x\n", read_byte);
}

void max98091_volunmute()
{
	int8_t         reg_addr      = 0;
	int8_t         data          = 0;
	static uint8_t sent_bytes[1] = { 0x01 };
	static uint8_t read_byte     = 0;
	static int8_t  read_num      = 0;

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);

	// Left Headphone Amplifier Volume Control Register
	reg_addr = 0x2c;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte & 0x1F));
	// Right Headphone Amplifier Volume Control Register
	reg_addr = 0x2d;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     (read_byte & 0x1F));

	reg_addr = 0x2C;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2C= 0x%x\n", read_byte);
	reg_addr = 0x2D;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("0x2D= 0x%x\n", read_byte);
}

bool max98091_setup(uint32_t samplerate, uint32_t samplewidth)
{
	int8_t         reg_addr      = 0;
	int8_t         data          = 0;
	static uint8_t sent_bytes[1] = { 0x01 };
	static uint8_t read_byte     = 0;
	static int8_t  read_num      = 0;

	union {
		struct {
			uint16_t low  : 8;
			uint16_t high : 8;
		};
		uint16_t val;
	} MI;

	union {
		struct {
			uint16_t low  : 8;
			uint16_t high : 7;
		};
		uint16_t val;
	} NI;

	union {
		struct {
			uint8_t bsel : 3;
			uint8_t rsvd : 4;
			uint8_t mas  : 1;
		};
		uint8_t val;
	} MasterModeReg;

	union {
		struct {
			uint8_t ws  : 2;
			uint8_t dly : 1;
			uint8_t bci : 1;
			uint8_t wci : 1;
			uint8_t rj  : 1;
		};
		uint8_t val;
	} DAI_FormatConfReg;

	union {
		struct {
			uint8_t ADCHP     : 1;
			uint8_t ADCDITHER : 1;
			uint8_t OSR128    : 1;
		};
		uint8_t val;
	} ADCPerfReg;

	ADCPerfReg.ADCHP     = 0;
	ADCPerfReg.ADCDITHER = 1;

	uint32_t OSR = 128;

	if (samplerate > 48000) {
		OSR               = 64;
		ADCPerfReg.OSR128 = 0;
	} else {
		OSR               = 128;
		ADCPerfReg.OSR128 = 1;
	}

	uint32_t fPCLK = 13000000;
	uint32_t fOSR  = samplerate * OSR;
	MI.val         = fPCLK / utils_math_gcd(fPCLK, fOSR);
	NI.val         = ((fOSR / 1000) * MI.val) / (fPCLK / 1000);

	MasterModeReg.mas = 1;

	switch (samplewidth) {
	case 8: // NOTE: override the settings for MI, NI and OSR
		OSR                = 128;
		ADCPerfReg.OSR128  = 1;
		MI.val             = 16;
		NI.val             = 128;
		MasterModeReg.bsel = 0b111; // fBCLK = fPCLK/16
		break;
	case 16:
		MasterModeReg.bsel = 0b001;
		break;
	case 20: // NOTE: override the settings for MI, NI and OSR
		OSR                = 64;
		ADCPerfReg.OSR128  = 0;
		MI.val             = 100;
		NI.val             = 10;
		MasterModeReg.bsel = 0b111; // fBCLK = fPCLK/16
		break;
	case 24:
		MasterModeReg.bsel = 0b010;
		break;
	case 32:
		MasterModeReg.bsel = 0b011;
		break;
	default:
		MasterModeReg.bsel = 0;
		break;
	}

	DBGLOG_DEBUG("samplerate = %d\n", samplerate);
	DBGLOG_DEBUG("samplewidth = %d\n", samplewidth);
	DBGLOG_DEBUG("fPCLK = %d\n", fPCLK);
	DBGLOG_DEBUG("OSR = %d\n", OSR);
	DBGLOG_DEBUG("fOSR = %d\n", fOSR);
	DBGLOG_DEBUG("MI = %d\n", MI.val);
	DBGLOG_DEBUG("NI = %d\n", NI.val);
	DBGLOG_DEBUG("MI high = %x\n", MI.high);
	DBGLOG_DEBUG("NI high = %x\n", NI.high);
	DBGLOG_DEBUG("MI low = %x\n", MI.low);
	DBGLOG_DEBUG("NI low = %x\n", NI.low);
	DBGLOG_DEBUG("MasterModeReg = %d\n", MasterModeReg.val);

	// Write ADC Performance Mode Control Register
	reg_addr = 0x44;
	data     = ADCPerfReg.val;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);

	// Write 0 To Shutdown Register
	reg_addr = 0x45;
	data     = 0x0;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// System Master Clock (MCLK) Prescaler Configuration Register
	// SET TO 01: fPCLK = fMCLK/1, 10MHz ≤ fMCLK ≤ 20MHz
	reg_addr = 0x1B;
	data     = 0x10;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// Clock Mode Configuration Register
	// MI is set to the value of MI[15:0]
	reg_addr = 0x1C;
	data     = 0x1;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// Manual Clock Ratio Configuration Register (NI MSB)
	// set NI[14:8]
	reg_addr = 0x1d;
	data     = NI.high;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// set NI[7:0]
	reg_addr = 0x1e;
	data     = NI.low;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);

	// Manual Clock Ratio Configuration Register (MI MSB)
	// set MI[15:8]
	reg_addr = 0x1f;
	data     = MI.high;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// set MI[7:0]
	reg_addr = 0x20;
	data     = MI.low;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// Master Mode Clock Configuration Register
	reg_addr = 0x21;
	data     = MasterModeReg.val;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// DAI INTERFACE REGISTER
	reg_addr              = 0x22;
	DAI_FormatConfReg.val = 0;
	DAI_FormatConfReg.dly = 1;
	DAI_FormatConfReg.bci = 1;
	data                  = DAI_FormatConfReg.val;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// I/O CONFIGURATION REGISTER
	reg_addr = 0x25;
	data     = 0x1;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// Output Enable Register
	reg_addr = 0x3f;
	data     = 0xc3;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);

	// Left Headphone Amplifier Volume Control Register
	// Unmute
	reg_addr = 0x2c;
	data     = 0x1a;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);
	// Right Headphone Amplifier Volume Control Register
	// Unmute
	reg_addr = 0x2d;
	data     = 0x1a;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);

	// READ CLOCK CONFIGURATION REGISTERS
	reg_addr = 0x1B;
	for (int i = 0; i <= 13; i++) {
		i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
		                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
		                     &read_byte);
		DBGLOG_DEBUG("REG=0x%x = 0x%x\n", reg_addr, read_byte);
		reg_addr += 1;
	}

	// READ HEADPHONE/SPEAKER CONFIGURATION REGISTERS
	reg_addr = 0x29;
	for (int i = 0; i <= 9; i++) {
		i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
		                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
		                     &read_byte);
		DBGLOG_DEBUG("REG=0x%x = 0x%x\n", reg_addr, read_byte);
		reg_addr += 1;
	}

	// READ JACK CONFIGURATION REGISTERS
	reg_addr = 0x3D;
	for (int i = 0; i <= 2; i++) {
		i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
		                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
		                     &read_byte);
		DBGLOG_DEBUG("REG=0x%x = 0x%x\n", reg_addr, read_byte);
		reg_addr += 1;
	}

	// WRITE 1 TO SHUTDOWN REGISTER
	reg_addr = 0x45;
	data     = 0x80;
	i2c_master_byte_send(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr, data);

	// READ SHUTDOWN REGISTER
	reg_addr = 0x45;
	i2c_master_byte_recv(MAX98091_I2C_SLAVE_ADDR,
	                     MAX98091_I2C_MASTER_SLAVE_TEN_BIT, reg_addr,
	                     &read_byte);
	DBGLOG_DEBUG("REG=0x%x = 0x%x\n", reg_addr, read_byte);

	return true;
}
