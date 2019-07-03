#include "Port_AN_OUT.h"

Port_AN_OUT::Port_AN_OUT(uint8_t port, Mode Signalmode):
    mLatestVal(0),
    mPort(port),
    mMode(Signalmode)
{
	
}

Port_AN_OUT::~Port_AN_OUT()
{
	
}

void Port_AN_OUT::Init()
{
    if(!mInitialized)
    {
        if(mMode == VOLTAGESIGNAL) Indio.analogWriteMode(int(mPort), V10_raw);
        else Indio.analogWriteMode(int(mPort), mA_raw);
        mInitialized = true;
    }
}

BMS_ERROR Port_AN_OUT::Set(uint16_t state)
{
    mLatestVal = state;
    mDAC_Value = (mLatestVal * 4096) / 65536;
    Indio.analogWrite(int(mPort), mDAC_Value, false);
    return ERR_NO_BMS_ERROR;
}