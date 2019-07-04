#ifndef MODBUS_AN_IN_H
#define MODBUS_AN_IN_H
#include "../ModbusDevice/ModbusDevice.h"
#include "../../Data_interfaces/AN_IN.h"
#include "../ModbusResources.h"
#include "../../include/BMS_Error.h"
#include "stdint.h"

class Modbus_AN_IN: public AN_IN
{
	public:
	Modbus_AN_IN(ModbusDevice& Device, uint16_t Register, Register_t RegType, uint8_t nRegs = 1, bool wordshift  = false);
	~Modbus_AN_IN();
	// uint16_t Get();
	BMS_ERROR Get(BMS_DATA_TYPE* value);
	void Init();
	
	protected:
	private:
	bool mInitialized;
	ModbusDevice* mDevice;
	uint16_t mRegister;
	Register_t mRegisterType;
	uint8_t mNRegs;
	bool mWordshift;
};

#endif