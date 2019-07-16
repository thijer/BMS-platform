#ifndef BMS_BMS_ERROR_H
#define BMS_BMS_ERROR_H
// This header contains an overview of all the internal errors the BMS might encounter.
// Errors are grouped based on their origin. IE errors origining from the modbus protocol are 
// preceded by ERR_MODBUS_<error type>. all errors are preceded by ERR_, 
// with the exception of the no error error ERR_NO_BMS_ERROR.
// 
// Error format:        ERR_<group>_<error>
// #include "Indio_Includer.h"

#define BMS_DATA_TYPE uint32_t
#define BMS_DATA_MAXVAL UINT32_MAX
#define BMS_DATA_N_WORDS 2
#define BMS_DATA_N_BYTES 4

#define DEBUG SerialUSB

enum BMS_ERROR
{
    ERR_NO_BMS_ERROR,
    // Analogboard
    ERR_ANALOGBOARD_WRONG_PORT,
    // Modbus
    ERR_MODBUS_WRONG_REGISTER_TYPE,
    ERR_MODBUS_ILLEGAL_FUNCTION,
    ERR_MODBUS_ILLEGAL_ADDRESS,
    ERR_MODBUS_ILLEGAL_VALUE,
    ERR_MODBUS_SLAVE_FAILURE,
    ERR_MODBUS_ACKNOWLEDGE,
    ERR_MODBUS_SLAVE_BUSY,
    ERR_MODBUS_NEG_ACKNOWLEDGE,
    
    ERR_MODBUS_MEM_PARITY,
    ERR_MODBUS_GATEWAY_PATH_UNAVAILABLE,
    ERR_MODBUS_NO_RESPONSE_TARGET,
    ERR_MODBUS_INVALID_CRC,
    ERR_MODBUS_INVALID_DATA,
    ERR_MODBUS_INVALID_EXCEPTION,
    ERR_MODBUS_TOO_MUCH_DATA,
    ERR_MODBUS_RESPONSE_NOT_FROM_TARGET,
    ERR_MODBUS_IO,
    ERR_MODBUS_INVALID_ARGUMENT,
    
    ERR_MODBUS_PROTOCOL_UNAVAILABLE,
    ERR_MODBUS_CONNECTION_REFUSED,
    ERR_MODBUS_CONNECTION_TIMEOUT,
    ERR_MODBUS_UNSUPPORTED,
    ERR_MODBUS_UNKNOWN,
    ERR_MODBUS_GENERAL,
    // RS485
    ERR_RS485_START_FAILED,
    // sensor Connections
    ERR_SENSOR_DISCONNECTED,
    // Ethernet
    ERR_ETHERNET_DHCP_RENEW,
    ERR_ETHERNET_DHCP_BIND,
    ERR_ETHERNET_DISCONNECTED

};

#endif