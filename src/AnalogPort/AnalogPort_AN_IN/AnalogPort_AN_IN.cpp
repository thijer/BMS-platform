#include "AnalogPort_AN_IN.h"

AnalogPort_AN_IN::AnalogPort_AN_IN(Analogboard& board, uint8_t port, Mode mode):
    mBoard(&board),
    mPort(port),
    mMode(mode)
{

}

AnalogPort_AN_IN::~AnalogPort_AN_IN()
{
	
}

void AnalogPort_AN_IN::Setmode(Mode mode)
{
    mMode = mode;
    mBoard->Setmode(mPort, mode);
}

void AnalogPort_AN_IN::Init()
{
    mBoard->Setmode(mPort, mMode);
}

BMS_ERROR AnalogPort_AN_IN::Get(BMS_DATA_TYPE* value)
{
    BMS_DATA_TYPE tempValue;
    BMS_ERROR tempError = mBoard->Get(mPort, &tempValue);
    if(tempError == ERR_NO_BMS_ERROR)
    {
        *value = tempValue;
    }
    return tempError;
}