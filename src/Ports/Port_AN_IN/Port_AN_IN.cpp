#include "Port_AN_IN.h"

// Port_AN_IN::Port_AN_IN(Analogboard& board, uint8_t port, Mode mode):
//     mBoard(&board),
//     mPort(port),
//     mMode(mode)
// {
//     mBoard->Setmode(mPort, mMode);
// }

Port_AN_IN::Port_AN_IN(uint8_t port, Mode mode):
    mPort(port),
    mMode(mode)
{

}

Port_AN_IN::~Port_AN_IN()
{
	
}

void Port_AN_IN::Setmode(Mode mode)
{
    mMode = mode;
    Indio.setADCResolution(mResolution);
    if(mMode == VOLTAGESIGNAL) Indio.analogReadMode(mPort, V10_raw);
    else Indio.analogReadMode(mPort, mA_raw);   
}

void Port_AN_IN::Init()
{
    if(!mInitialized)
    {
        // DEBUG.println("Indio initialization");
        Indio.setADCResolution(mResolution);
        if(mMode == VOLTAGESIGNAL) Indio.analogReadMode(mPort, V10_raw);
        else Indio.analogReadMode(mPort, mA_raw);
        mInitialized = true;
    }
    
}

BMS_ERROR Port_AN_IN::Get(BMS_DATA_TYPE* value)
{
    double temp = Indio.analogRead(mPort);
    double UpperRange = double(UINT16_MAX);
    // DEBUG.print("Indio Port:\t");
    // DEBUG.println(temp);
    if(mMode == CURRENTLOOP)
    {
        if(temp < PORT_AN_IN_CURRENTLOOP_LOW_READING)
        {
            return ERR_SENSOR_DISCONNECTED;
            mLatestVal = 0;
            *value = mLatestVal;
        }
        else
        {
            mLatestVal = BMS_DATA_TYPE(((temp - PORT_AN_IN_CURRENTLOOP_LOW_READING) * double(BMS_DATA_MAXVAL)) / (4096.0 - PORT_AN_IN_CURRENTLOOP_LOW_READING));
            *value = mLatestVal;
        }
    }
    return ERR_NO_BMS_ERROR;
}