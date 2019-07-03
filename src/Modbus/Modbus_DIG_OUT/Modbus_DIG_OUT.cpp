#include "Modbus_DIG_OUT.h"

Modbus_DIG_OUT::Modbus_DIG_OUT(ModbusDevice& Device, uint16_t Register):
    mDevice(&Device),
    mRegister(Register)
{
	
}

Modbus_DIG_OUT::~Modbus_DIG_OUT()
{
	
}

void Modbus_DIG_OUT::Init()
{
    if(!mInitialized)
    {
        mInitialized = true;
    }
}

// void Modbus_DIG_OUT::Set(bool state)
// {
//     mDevice->SetCoilRegister(mRegister, state);
// }

BMS_ERROR Modbus_DIG_OUT::Set(bool state)
{
    return mDevice->SetCoilRegister(mRegister, state);
}