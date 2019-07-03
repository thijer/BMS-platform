#include "Port_DIG_OUT.h"

Port_DIG_OUT::Port_DIG_OUT(uint8_t port):
    mPort(port)
{
	
}

Port_DIG_OUT::~Port_DIG_OUT()
{
	
}

void Port_DIG_OUT::Init()
{
    if(!mInitialized) 
    {
        Indio.digitalMode(int(mPort), OUTPUT);
        mInitialized = true;
    }
}

BMS_ERROR Port_DIG_OUT::Set(bool state)
{
    mLatestVal = state;
    Indio.digitalWrite(int(mPort), state);
    return ERR_NO_BMS_ERROR;
}