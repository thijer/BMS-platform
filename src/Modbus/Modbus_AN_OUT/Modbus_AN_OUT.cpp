#include "Modbus_AN_OUT.h"

Modbus_AN_OUT::Modbus_AN_OUT(ModbusDevice& Device, uint16_t Register):
    mDevice(&Device),
    mRegister(Register)
{
	
}

Modbus_AN_OUT::~Modbus_AN_OUT()
{
	
}

void Modbus_AN_OUT::Init()
{
    if(!mInitialized)
    {
        mInitialized = true;
    }
}

// void Modbus_AN_OUT::Set(uint16_t state)
// {
//     mDevice->SetHoldingRegister(mRegister, state);
// }

BMS_ERROR Modbus_AN_OUT::Set(uint16_t state)
{
    return mDevice->SetHoldingRegister(mRegister, state);
}