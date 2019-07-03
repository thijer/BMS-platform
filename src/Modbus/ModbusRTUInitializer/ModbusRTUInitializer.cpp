#include "ModbusRTUInitializer.h"

ModbusRTUInitializer::ModbusRTUInitializer()
{
	
}

ModbusRTUInitializer::~ModbusRTUInitializer()
{
	
}

void ModbusRTUInitializer::Init()
{
    if(!ModbusRTUClient.begin(BMS_MODBUSRTU_BAUD))
    {
        mLastError = ProcessError();
    }
}

void ModbusRTUInitializer::Maintain()
{
}

void ModbusRTUInitializer::Update()
{
    
}

BMS_ERROR ModbusRTUInitializer::GetError()
{
    return mLastError;
}

BMS_ERROR ModbusRTUInitializer::ProcessError()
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