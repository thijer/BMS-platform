#ifndef MODBUS_AN_OUT_H
#define MODBUS_AN_OUT_H
#include "../ModbusDevice/ModbusDevice.h"
#include "../../Data_interfaces/AN_OUT.h"
#include "../ModbusResources.h"
#include "../../include/BMS_Error.h"

class Modbus_AN_OUT: public AN_OUT
{
	public:
	Modbus_AN_OUT(ModbusDevice& Device, uint16_t Register);
	~Modbus_AN_OUT();
	// void Set(uint16_t state);
	BMS_ERROR Set(uint16_t state);
	void Init();
	
	protected:
	private:
	bool mInitialized;
	ModbusDevice* mDevice;
	uint16_t mRegister;
};

#endif