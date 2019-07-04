#ifndef PORT_AN_OUT_H
#define PORT_AN_OUT_H
#include "../PortMode.h"
#include "../../Data_interfaces/AN_OUT.h"
#include "../../include/Indio_Includer.h"
#include <Wire.h>
#include "../../include/BMS_Error.h"


class Port_AN_OUT: public AN_OUT
{
	public:
	Port_AN_OUT(uint8_t port, Mode Signalmode = VOLTAGESIGNAL);
	~Port_AN_OUT();
	void Init();
	BMS_ERROR Set(BMS_DATA_TYPE state);
	protected:
	
	private:
	bool mInitialized;
	BMS_DATA_TYPE mLatestVal;
	uint16_t mDAC_Value;
	uint8_t mPort;
	Mode mMode;
};

#endif