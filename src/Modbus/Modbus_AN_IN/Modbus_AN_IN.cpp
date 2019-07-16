#include "Modbus_AN_IN.h"


Modbus_AN_IN::Modbus_AN_IN(ModbusDevice& Device, uint16_t Register, Register_t RegType, uint8_t nRegs, bool wordshift):
    mDevice(&Device),
    mRegister(Register),
    mRegisterType(RegType),
    mNRegs(nRegs),
    mWordshift(wordshift)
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

BMS_ERROR Modbus_AN_IN::Get(BMS_DATA_TYPE* value)
{
    if(mRegisterType == Register_t::HoldingReg)
    {
        if(mNRegs > 1)
        {
            uint16_t WordHigh, WordLow;
            BMS_ERROR tempError = mDevice->GetHoldingRegister(mRegister, &WordHigh);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            tempError = mDevice->GetHoldingRegister(mRegister + 1, &WordLow);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            if(mWordshift)
            {
                *value = ((WordLow << 16) | WordHigh) & BMS_DATA_MAXVAL;
            }
            else
            {
                *value = ((WordHigh << 16) | WordLow) & BMS_DATA_MAXVAL;
            }
            return tempError;
        }
        return mDevice->GetHoldingRegister(mRegister, (uint16_t*)value);
    }
    else if(mRegisterType == Register_t::InputReg)
    {
        if(mNRegs > 1)
        {
            uint16_t WordHigh, WordLow;
            BMS_ERROR tempError = mDevice->GetInputRegister(mRegister, &WordHigh);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            tempError = mDevice->GetInputRegister(mRegister + 1, &WordLow);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            if(mWordshift)
            {
                *value = ((WordLow << 16) | WordHigh) & BMS_DATA_MAXVAL;
            }
            else
            {
                *value = ((WordHigh << 16) | WordLow) & BMS_DATA_MAXVAL;
            }
            return tempError;
        }
        return mDevice->GetInputRegister(mRegister, (uint16_t*)value);
    }
    return ERR_MODBUS_WRONG_REGISTER_TYPE;
}