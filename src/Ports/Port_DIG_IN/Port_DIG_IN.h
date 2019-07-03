#ifndef PORT_DIG_IN_H
#define PORT_DIG_IN_H
#include "../../include/Indio_Includer.h"
#include <Wire.h>
#include "../../Data_interfaces/DIG_IN.h"
#include "../../include/BMS_Error.h"

class Port_DIG_IN: public DIG_IN
{
	public:
	Port_DIG_IN(uint8_t port);
	~Port_DIG_IN();
	BMS_ERROR Get(bool* value);
	void Init();
	protected:
	private:
	bool mInitialized;
	uint8_t mPort;
	uint8_t mDirection;
	bool mLatestVal;
};

#endif