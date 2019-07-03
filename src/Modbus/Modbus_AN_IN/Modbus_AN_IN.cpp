#include "Modbus_AN_IN.h"


Modbus_AN_IN::Modbus_AN_IN(ModbusDevice& Device, uint16_t Register, Register_t RegType):
    mDevice(&Device),
    mRegister(Register),
    mRegisterType(RegType)
{
	
}

Modbus_AN_IN::~Modbus_AN_IN()
{
	
}

void Modbus_AN_IN::Init()
{
    if(!mInitialized)
    {
        mInitialized = true;
    }
}

// uint16_t Modbus_AN_IN::Get()
// {
//     uint16_t temp;
//     if(mRegisterType == WordRegister::Holding)
//     {
//         temp = mDevice->GetHoldingRegister(mRegister);
//     }
//     else if(mRegisterType == WordRegister::Input)
//     {
//         temp = mDevice->GetInputRegister(mRegister);
//     }
//     return temp;
// }

BMS_ERROR Modbus_AN_IN::Get(uint16_t* value)
{
    if(mRegisterType == Register_t::HoldingReg)
    {
        return mDevice->GetHoldingRegister(mRegister, value);
    }
    else if(mRegisterType == Register_t::InputReg)
    {
        return mDevice->GetInputRegister(mRegister, value);
    }
    return ERR_MODBUS_WRONG_REGISTER_TYPE;
}