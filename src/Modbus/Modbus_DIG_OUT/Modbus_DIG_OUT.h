#ifndef MODBUS_DIG_OUT_H
#define MODBUS_DIG_OUT_H
#include "../ModbusDevice/ModbusDevice.h"
#include "../../Data_interfaces/DIG_OUT.h"
#include "../ModbusResources.h"
#include "../../include/BMS_Error.h"

class Modbus_DIG_OUT: public DIG_OUT
{
	public:
	Modbus_DIG_OUT(ModbusDevice& Device, uint16_t Register);
	~Modbus_DIG_OUT();
	// void Set(bool state);
	BMS_ERROR Set(bool state);
	void Init();
	
	protected:
	private:
	bool mInitialized;
	ModbusDevice* mDevice;
	uint16_t mRegister;
	
};

#endif