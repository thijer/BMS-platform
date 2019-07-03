#include "Modbus_DIG_IN.h"

Modbus_DIG_IN::Modbus_DIG_IN(ModbusDevice& Device, uint16_t Register, Register_t RegType):
    mDevice(&Device),
    mRegister(Register),
    mRegisterType(RegType)
{
	
}

Modbus_DIG_IN::~Modbus_DIG_IN()
{
	
}

void Modbus_DIG_IN::Init()
{
    if(!mInitialized)
    {
        mInitialized = true;
    }
}

BMS_ERROR Modbus_DIG_IN::Get(bool* value)
{
    if(mRegisterType == Register_t::CoilReg) 
    {
        return mDevice->GetCoilRegister(mRegister, value);
    }
    else if(mRegisterType == Register_t::DiscreteReg)
    {
        return mDevice->GetDiscreteRegister(mRegister, value);
    }
    else
    {
        return ERR_MODBUS_WRONG_REGISTER_TYPE;
    }
}