#ifndef PORT_DIG_OUT_H
#define PORT_DIG_OUT_H
#include "../../include/Indio_Includer.h"
#include <Wire.h>
#include "../../Data_interfaces/DIG_OUT.h"
#include "../../include/BMS_Error.h"

class Port_DIG_OUT: public DIG_OUT
{
	public:
	Port_DIG_OUT(uint8_t port);
	~Port_DIG_OUT();
	BMS_ERROR Set(bool state);
	void Init();
	
	protected:
	private:
	bool mInitialized;
	uint8_t mPort;
	uint8_t mDirection;
	bool mLatestVal;
};

#endif