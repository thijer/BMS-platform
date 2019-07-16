#ifndef MODBUSDEVICE_H
#define MODBUSDEVICE_H
#include "../../ArduinoRS485/src/ArduinoRS485.h"
#include "../../ArduinoModbus/src/ArduinoModbus.h"
#include <errno.h>
#include "stdint.h"
#include "../../Entity/Entity.h"
#include "../ModbusResources.h"
#include "../../include/BMS_Error.h"
#include <Client.h>

#define MODBUSTCP 1
#define MODBUSRTU 0
#define MODBUS_DEFAULT_PORT 502

class ModbusDevice: public Entity
{
	public:
	ModbusDevice(uint8_t Address);
	ModbusDevice(Client& client, IPAddress IP, uint16_t Port = MODBUS_DEFAULT_PORT);
	~ModbusDevice();
	BMS_ERROR GetCoilRegister(uint16_t Register, bool* value);
	BMS_ERROR GetDiscreteRegister(uint16_t Register, bool* value);
	BMS_ERROR GetHoldingRegister(uint16_t Register, uint16_t* value);
	BMS_ERROR GetInputRegister(uint16_t Register, uint16_t* value);
	BMS_ERROR SetCoilRegister(uint16_t Register, bool state);
	BMS_ERROR SetHoldingRegister(uint16_t Register, uint16_t state);
	BMS_ERROR ProcessError();
	
	// Entity interface specializations
    void Init();
	void Maintain();
	// void Update();
	BMS_ERROR GetError();
	
	protected:
	
	private:
	bool mInitialized;
	Client* mInterface;
	ModbusClient* mClient;
	bool mModbusType;
	uint8_t mAddress;
	IPAddress mIPAddress;
	uint16_t mPort;
	BMS_ERROR mLastError;
};

#endif