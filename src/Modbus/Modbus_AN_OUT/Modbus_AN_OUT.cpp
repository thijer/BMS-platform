#include "Modbus_AN_OUT.h"

Modbus_AN_OUT::Modbus_AN_OUT(ModbusDevice& Device, uint16_t Register, uint8_t nRegs, bool wordshift):
    mDevice(&Device),
    mRegister(Register),
    mWordshift(wordshift)
{
	// hardcoded limit for 
    if(nRegs > 2) mNRegs = 2;
    else mNRegs = nRegs;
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

BMS_ERROR Modbus_AN_OUT::Set(BMS_DATA_TYPE state)
{
    // more code for 16 bit - 32 bit conversion required here
    // if(state >= (1 << 16))
    // {
    //     // 
    // }
    BMS_ERROR tempError;
    if(mNRegs > 1)
    {
        if(mWordshift)
        {
            tempError = mDevice->SetHoldingRegister(mRegister, (state) & UINT16_MAX);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            tempError = mDevice->SetHoldingRegister(mRegister + 1, (state >> 16) & UINT16_MAX);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            
        }
        else
        {
            tempError = mDevice->SetHoldingRegister(mRegister, (state >> 16) & UINT16_MAX);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            tempError = mDevice->SetHoldingRegister(mRegister + 1, (state) & UINT16_MAX);
            if(tempError != ERR_NO_BMS_ERROR) return tempError;
            
        }
    }
    return mDevice->SetHoldingRegister(mRegister, state);
}