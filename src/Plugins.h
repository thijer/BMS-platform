#ifndef PLUGINS_H
#define PLUGINS_H

/*  */


#define BMS_USE_PORTS
#define BMS_USE_MODBUS

#ifdef BMS_USE_PORTS
    #include "Ports/Ports.h"
    // Define here the analog ports and analogboards you want to use
    // MCP3414 base address:    104
    // MCP3424 address range:   8
    // format:                  Port_AN_IN <NAME_OF_PORT>(<ANALOGBOARD_OBJECT>, <BOARD_PORT>);

    // Make sure that when using an Analogboard that the ADC and port expander I2C 
    // addresses correspond with the addresses provided in the analogbaord constructor.
    // Also make sure that the ADC addresses don't interfere with the ADC address used in the IND/I.O
    // The IND/I.O uses I2C address: 104 dec, 68 hex.

    // define here the number of analogboards to be used, to a limit of 3
    #define N_ANALOGBOARDS 1

    // These are the analog ports available on the IND/I.O module. 
    // Set signal mode to either CURRENTLOOP or VOLTAGESIGNAL
    Port_AN_IN AN0(0, CURRENTLOOP);
    Port_AN_IN AN1(1, CURRENTLOOP);
    Port_AN_IN AN2(2, CURRENTLOOP);
    Port_AN_IN AN3(3, CURRENTLOOP);

    #if N_ANALOGBOARDS > 0
    Analogboard Board1(105, 106, 32);
    Port_AN_IN AN4(Board1, 0, CURRENTLOOP);
    Port_AN_IN AN5(Board1, 1, CURRENTLOOP);
    Port_AN_IN AN6(Board1, 2, CURRENTLOOP);
    Port_AN_IN AN7(Board1, 3, CURRENTLOOP);
    Port_AN_IN AN8(Board1, 4, CURRENTLOOP);
    Port_AN_IN AN9(Board1, 5, CURRENTLOOP);
    Port_AN_IN AN10(Board1, 6, CURRENTLOOP);
    Port_AN_IN AN11(Board1, 7, CURRENTLOOP);
    #endif

    #if N_ANALOGBOARDS > 1
    Analogboard Board2(107, 108, 33);

    Port_AN_IN AN12(Board2, 0, CURRENTLOOP);
    Port_AN_IN AN13(Board2, 1, CURRENTLOOP);
    Port_AN_IN AN14(Board2, 2, CURRENTLOOP);
    Port_AN_IN AN15(Board2, 3, CURRENTLOOP);
    Port_AN_IN AN16(Board2, 4, CURRENTLOOP);
    Port_AN_IN AN17(Board2, 5, CURRENTLOOP);
    Port_AN_IN AN18(Board2, 6, CURRENTLOOP);
    Port_AN_IN AN19(Board2, 7, CURRENTLOOP);
    #endif

    #if N_ANALOGBOARDS > 2
    Analogboard Board3(109, 110, 34);

    Port_AN_IN AN20(Board3, 0, CURRENTLOOP);
    Port_AN_IN AN21(Board3, 1, CURRENTLOOP);
    Port_AN_IN AN22(Board3, 2, CURRENTLOOP);
    Port_AN_IN AN23(Board3, 3, CURRENTLOOP);
    Port_AN_IN AN24(Board3, 4, CURRENTLOOP);
    Port_AN_IN AN25(Board3, 5, CURRENTLOOP);
    Port_AN_IN AN26(Board3, 6, CURRENTLOOP);
    Port_AN_IN AN27(Board3, 7, CURRENTLOOP);
    #endif
#endif

#ifdef BMS_USE_MODBUS
    #include "Modbus/Modbusheader.h"
    // Define here the modbus devices and registers you want to access
    
#endif

#endif