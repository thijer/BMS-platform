#include "ModbusDevice.h"

ModbusDevice::ModbusDevice(uint8_t Address):
    mAddress(Address),
    mModbusType(MODBUSRTU)
{
	ModbusRTUClientClass* tempPtr = &ModbusRTUClient;
    mClient = (ModbusClient*) tempPtr;
}

ModbusDevice::ModbusDevice(Client& client, IPAddress IP, uint16_t Port):
    mInterface(&client),
    mIPAddress(IP),
    mPort(Port),
    mModbusType(MODBUSTCP)
{
    ModbusTCPClient* tempModbus = new ModbusTCPClient(*mInterface);
    mClient = (ModbusClient*)tempModbus;
}

ModbusDevice::~ModbusDevice()
{
	if(mModbusType == MODBUSTCP)
    {
        delete (ModbusTCPClient*)mClient;
    }
}

void ModbusDevice::Init()
{
    if(!mInitialized)
    {
        if(mModbusType == MODBUSTCP)
        {
            // ModbusTCP initialization here
            ModbusTCPClient* ptr = (ModbusTCPClient*)mClient;
            if(!ptr->begin(mIPAddress))
            {
                mLastError = ProcessError();
            }
        }
        else
        {
            // ModbusRTU initialization here
        }
    }
}

void ModbusDevice::Maintain()
{
    if(mModbusType == MODBUSTCP)
    {
        ModbusTCPClient* tempPtr = (ModbusTCPClient*)mClient;
        if(!tempPtr->connected())
        {
            //is not connected to modbus device
            if(!tempPtr->begin(mIPAddress, mPort))
            {
                //unable to connect to the device
                //process error
                mLastError = ProcessError();
            }
        }
        else
        {
            // mLastError = ERR_NO_BMS_ERROR;
        } 
    }
    else
    {
        // mLastError = ERR_NO_BMS_ERROR;
    }
}

// void ModbusDevice::Update()
// {

// }

BMS_ERROR ModbusDevice::GetError()
{
    return mLastError;
}

BMS_ERROR ModbusDevice::GetCoilRegister(uint16_t Register, bool* value)
{
    int temp;
    if(mModbusType == MODBUSRTU)
    {
        temp = mClient->coilRead(mAddress, Register);
    }
    else
    {
        temp = mClient->coilRead(Register);
    }
    if(temp < 0)
    {
        //shit happened. What?
        const char* error = mClient->lastError();
        //do something with this error
        return ProcessError();
    }
    *value = bool(temp);
    return ERR_NO_BMS_ERROR;
}

BMS_ERROR ModbusDevice::GetDiscreteRegister(uint16_t Register, bool* value)
{
    int temp;
    if(mModbusType == MODBUSRTU)
    {
        temp = mClient->discreteInputRead(mAddress, Register);
    }
    else
    {
        temp = mClient->discreteInputRead(Register);
    }
    if(temp < 0)
    {
        //shit happened. What?
        return ProcessError();
    }
    *value = bool(temp);
    return ERR_NO_BMS_ERROR;
}

BMS_ERROR ModbusDevice::GetHoldingRegister(uint16_t Register, uint16_t* value)
{
    long temp;
    if(mModbusType == MODBUSRTU)
    {
        temp = mClient->holdingRegisterRead(mAddress, Register);
    }
    else
    {
        temp = mClient->holdingRegisterRead(Register);
    }
    if(temp < 0)
    {
        //shit happened. What?
        return ProcessError();
    }
    *value = uint16_t(temp);
    return ERR_NO_BMS_ERROR;
}

BMS_ERROR ModbusDevice::GetInputRegister(uint16_t Register, uint16_t* value)
{
    long temp;
    if(mModbusType == MODBUSRTU)
    {
        temp = mClient->inputRegisterRead(mAddress, Register);
    }
    else
    {
        temp = mClient->inputRegisterRead(Register);
    }
    
    if(temp < 0)
    {
        //shit happened. What?
        return ProcessError();
    }
    *value = uint16_t(temp);
    return ERR_NO_BMS_ERROR;
}

BMS_ERROR ModbusDevice::SetCoilRegister(uint16_t Register, bool state)
{
    int result;
    if(mModbusType == MODBUSRTU)
    {
        result = mClient->coilWrite(mAddress, Register, state);
    }
    else
    {
        result = mClient->coilWrite(Register, state);
    }
    
    if(result <= 0)
    {
        //shit happened. What?
        return ProcessError();
    }
    return ERR_NO_BMS_ERROR;
}

BMS_ERROR ModbusDevice::SetHoldingRegister(uint16_t Register, uint16_t state)
{
    int result;
    if(mModbusType == MODBUSRTU)
    {
        result = mClient->holdingRegisterWrite(mAddress, Register, state);
    }
    else
    {
        result = mClient->holdingRegisterWrite(Register, state);
    }
    
    if(result <= 0)
    {
        //shit happened. What?
        return ProcessError();
    }
    return ERR_NO_BMS_ERROR;
}

BMS_ERROR ModbusDevice::ProcessError()
{
    //do something specific with this error here
    if(errno == 0)                  return ERR_NO_BMS_ERROR;
    else if(errno == EMBXILFUN)     return ERR_MODBUS_ILLEGAL_FUNCTION;
    else if(errno == EMBXILADD)     return ERR_MODBUS_ILLEGAL_ADDRESS;
    else if(errno == EMBXILVAL)     return ERR_MODBUS_ILLEGAL_VALUE;
    else if(errno == EMBXSFAIL)     return ERR_MODBUS_SLAVE_FAILURE;
    else if(errno == EMBXACK)       return ERR_MODBUS_ACKNOWLEDGE;
    else if(errno == EMBXSBUSY)     return ERR_MODBUS_SLAVE_BUSY;
    else if(errno == EMBXNACK)      return ERR_MODBUS_NEG_ACKNOWLEDGE;
    else if(errno == EMBXMEMPAR)    return ERR_MODBUS_MEM_PARITY;
    else if(errno == EMBXGPATH)     return ERR_MODBUS_GATEWAY_PATH_UNAVAILABLE;
    else if(errno == EMBXGTAR)      return ERR_MODBUS_NO_RESPONSE_TARGET;
    else if(errno == EMBBADCRC)     return ERR_MODBUS_INVALID_CRC;
    else if(errno == EMBBADDATA)    return ERR_MODBUS_INVALID_DATA;
    else if(errno == EMBBADEXC)     return ERR_MODBUS_INVALID_EXCEPTION;
    else if(errno == EMBMDATA)      return ERR_MODBUS_TOO_MUCH_DATA;
    else if(errno == EMBBADSLAVE)   return ERR_MODBUS_RESPONSE_NOT_FROM_TARGET;
    else if(errno == EIO)           return ERR_MODBUS_IO;
    else if(errno == EINVAL)        return ERR_MODBUS_INVALID_ARGUMENT;
    else if(errno == ENOPROTOOPT)   return ERR_MODBUS_PROTOCOL_UNAVAILABLE;
    else if(errno == ECONNREFUSED)  return ERR_MODBUS_CONNECTION_REFUSED;
    else if(errno == ETIMEDOUT)     return ERR_MODBUS_CONNECTION_TIMEOUT;
    else if(errno == ENOTSUP)       return ERR_MODBUS_UNSUPPORTED;
    else                            return ERR_MODBUS_GENERAL;
}