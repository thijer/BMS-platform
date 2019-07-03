#ifndef MODBUSRTUINITIALIZER_H
#define MODBUSRTUINITIALIZER_H
#include "../../Entity/Entity.h"
#include "../../include/BMS_Error.h"
#include <errno.h>
#include "../../ArduinoModbus/src/ModbusRTUClient.h"

#ifndef BMS_MODBUSRTU_BAUD
	#define BMS_MODBUSRTU_BAUD 19200
#endif

/* Wrapper class for the ModbsuRTUclient class, to initialize modbus RTU in the BMS handler */
class ModbusRTUInitializer: public Entity
{
	public:
	ModbusRTUInitializer();
	~ModbusRTUInitializer();
	void Init();
	void Update();
	void Maintain();
	BMS_ERROR GetError();
	protected:
	
	private:
	BMS_ERROR mLastError;
	BMS_ERROR ProcessError();
};

#endif