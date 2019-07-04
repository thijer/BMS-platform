#ifndef PORT_AN_IN_H
#define PORT_AN_IN_H
#include "../PortMode.h"
#include "../../include/Indio_Includer.h"
#include "../../Data_interfaces/AN_IN.h"
#include "../../include/BMS_Error.h"

#define PORT_AN_IN_CURRENTLOOP_LOW_READING 819.2

class Port_AN_IN: public AN_IN
{
	public:
	Port_AN_IN(uint8_t port, Mode mode = VOLTAGESIGNAL);
	~Port_AN_IN();
	void Init();
    void Setmode(Mode mode);
    BMS_ERROR Get(BMS_DATA_TYPE* value);
	
	protected:
	
	private:
	uint8_t mResolution = 12;
	bool mInitialized;
	BMS_DATA_TYPE mLatestVal = 0;
    uint8_t mPort;
    Mode mMode;
};

#endif