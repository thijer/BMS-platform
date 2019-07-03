#ifndef MODBUS_DIG_IN_H
#define MODBUS_DIG_IN_H
#include "../ModbusDevice/ModbusDevice.h"
#include "../../Data_interfaces/DIG_IN.h"
#include "../ModbusResources.h"
#include "stdint.h"
#include "../../include/BMS_Error.h"

class Modbus_DIG_IN
{
	public:
	Modbus_DIG_IN(ModbusDevice& Device, uint16_t Register, Register_t RegType);
	~Modbus_DIG_IN();
	BMS_ERROR Get(bool* value);
	void Init();
	
	protected:
	
	private:
	bool mInitialized;
	ModbusDevice* mDevice;
	uint16_t mRegister;
	Register_t mRegisterType;
};
#endif