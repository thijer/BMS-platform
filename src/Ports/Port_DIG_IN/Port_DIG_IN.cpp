#include "Port_DIG_IN.h"

Port_DIG_IN::Port_DIG_IN(uint8_t port):
    mPort(port)
{
	
}

Port_DIG_IN::~Port_DIG_IN()
{
	
}

void Port_DIG_IN::Init()
{
    if(!mInitialized)
    {
        Indio.digitalMode(int(mPort), INPUT);
        mInitialized = true;
    }
    
}

BMS_ERROR Port_DIG_IN::Get(bool* value)
{
    mLatestVal = bool(Indio.digitalRead(int(mPort)));
    *value = mLatestVal;
    return ERR_NO_BMS_ERROR;
}