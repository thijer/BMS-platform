#ifndef PERIPHERALS_H
#define PERIPHERALS_H

#include "Sensor/Sensor.h"
#include "Actuator/Actuator.h"

#include "Handler/Handler.h"

Handler BMS;

// define here the number of analogboards to be used, to a limit of 3
// comment out the features not used in the BMS
// for the analogboard, specify the number of analogboards to be used in the BMS, 
// in the range 0-3
#define N_ANALOGBOARDS 1
#define BMS_INDUSTRUINO
#define BMS_MODBUS
// #define BMS_MODBUSTCP
// #define BMS_MODBUSRTU
#define DATAVISUALIZATION

#ifdef DATAVISUALIZATION
	#include <Thing.h>
	// Thingsboard data visualization required objects
	EthernetClient HMIclient;
	// const char* accesstoken = "L1hz0JFxReGQ7TUn5VQs";
	Thing HMI("192.168.0.100", "L1hz0JFxReGQ7TUn5VQs");

	DoubleProperty Pres1("Pressure Salt (mBar)", TELEMETRY);
	DoubleProperty Pres2("Pressure Acid (mBar)", TELEMETRY);
    StringProperty Henk1("Henk1", TELEMETRY);
    
#endif

#ifdef BMS_INDUSTRUINO
    #include "Ports/Ports.h"
    //These are the analog input ports available on the IND/I.O module.
    Port_AN_IN AN0(1, CURRENTLOOP);
    Port_AN_IN AN1(2, CURRENTLOOP);
    Port_AN_IN AN2(3, CURRENTLOOP);
    Port_AN_IN AN3(4, CURRENTLOOP);

    // These are the analog output ports available on the IND/I.objects
    Port_AN_OUT ANOUT0(1, VOLTAGESIGNAL);
    Port_AN_OUT ANOUT1(2, VOLTAGESIGNAL);

    // The digital ports on the IND/I.O can be set to input or output, 
    // and are therefore shared with both Port_DIG_IN and Port_DIG_OUT.
    // Be careful to not define 2 different ports on the same pin.
    Port_DIG_OUT DIG_OUT_1(1);
    Port_DIG_OUT DIG_OUT_2(2);
    Port_DIG_OUT DIG_OUT_3(3);
    Port_DIG_OUT DIG_OUT_4(4);

    Port_DIG_IN DIG_IN_5(5);
    Port_DIG_IN DIG_IN_6(6);
    Port_DIG_IN DIG_IN_7(7);
    Port_DIG_IN DIG_IN_8(8);
#endif

// MCP3414 base address:    104
// MCP3424 address range:   8
// format:                  AnalogPort_AN_IN <NAME_OF_PORT>(<ANALOGBOARD_OBJECT>, <BOARD_PORT>, <SIGNALMODE>);

// Make sure that when using an Analogboard that the ADC and port expander I2C 
// addresses correspond with the addresses provided in the analogboard constructor.
// Also make sure that the ADC addresses don't interfere with the ADC address used in the IND/I.O
// The IND/I.O uses I2C address: 104 dec, 68 hex.

#if N_ANALOGBOARDS > 0
    #include "AnalogPort/AnalogPort.h"
    Analogboard Board1(105, 106, 32);
    AnalogPort_AN_IN AN4(Board1, 0, VOLTAGESIGNAL);
    AnalogPort_AN_IN AN5(Board1, 1, CURRENTLOOP);
    AnalogPort_AN_IN AN6(Board1, 2, CURRENTLOOP);
    AnalogPort_AN_IN AN7(Board1, 3, CURRENTLOOP);
    AnalogPort_AN_IN AN8(Board1, 4, CURRENTLOOP);
    AnalogPort_AN_IN AN9(Board1, 5, CURRENTLOOP);
    AnalogPort_AN_IN AN10(Board1, 6, CURRENTLOOP);
    AnalogPort_AN_IN AN11(Board1, 7, CURRENTLOOP);
#endif

#if N_ANALOGBOARDS > 1
    Analogboard Board2(107, 108, 33);

    AnalogPort_AN_IN AN12(Board2, 0, CURRENTLOOP);
    AnalogPort_AN_IN AN13(Board2, 1, CURRENTLOOP);
    AnalogPort_AN_IN AN14(Board2, 2, CURRENTLOOP);
    AnalogPort_AN_IN AN15(Board2, 3, CURRENTLOOP);
    AnalogPort_AN_IN AN16(Board2, 4, CURRENTLOOP);
    AnalogPort_AN_IN AN17(Board2, 5, CURRENTLOOP);
    AnalogPort_AN_IN AN18(Board2, 6, CURRENTLOOP);
    AnalogPort_AN_IN AN19(Board2, 7, CURRENTLOOP);
#endif

#if N_ANALOGBOARDS > 2
    Analogboard Board3(109, 110, 34);

    AnalogPort_AN_IN AN20(Board3, 0, CURRENTLOOP);
    AnalogPort_AN_IN AN21(Board3, 1, CURRENTLOOP);
    AnalogPort_AN_IN AN22(Board3, 2, CURRENTLOOP);
    AnalogPort_AN_IN AN23(Board3, 3, CURRENTLOOP);
    AnalogPort_AN_IN AN24(Board3, 4, CURRENTLOOP);
    AnalogPort_AN_IN AN25(Board3, 5, CURRENTLOOP);
    AnalogPort_AN_IN AN26(Board3, 6, CURRENTLOOP);
    AnalogPort_AN_IN AN27(Board3, 7, CURRENTLOOP);
#endif

#if defined(BMS_MODBUSRTU) || defined(BMS_MODBUSTCP)

#endif

#ifdef BMS_MODBUS
    #include "Network_Definitions.h"
    #include "IPAddress.h"
    #include "Modbus/BMS_Modbus.h"
    #include "Modbus/ModbusRTUInitializer/ModbusRTUInitializer.h"
    
    #define BMS_MODBUSRTU_BAUD 19200
    ModbusDevice ConductivityUnit(1);
    
    // HMI
        // all required registers from the conductivity unit
        // Modbus_AN_IN HOLDINGREG1(HMIUnit, 400001, HoldingReg);
    // 

    // all required registers from the conductivity unit
        Modbus_AN_IN ANALYSIS1(ConductivityUnit, 5701, HoldingReg, 2, true);
        Sensor Conduct1("Cond. Base (mS/cm)", ANALYSIS1, 4000, 0, false);
    //
#endif

// Define here all the sensor objects to be used in the BMS
// Sensor LT101("LT101", AN4, 4000.0, 0.0);
// Sensor CT201("CT201", AN5, 5000.0, 0.0);

// Actuator AV201("AV201", DIG_OUT_1);
Sensor Pressure1("Pressure1 (mBar)", AN0, 1600, 0);
Sensor Pressure2("Pressure2 (mBar)", AN1, 1600, 0);
Sensor Pressure3("Pressure3 (mBar)", AN2, 1600, 0);
Sensor Pressure4("Pressure4 (mBar)", AN3, 1600, 0);

Sensor Flow201("FT201 (mBar)", AN0, 32000, 1800);

// call this function in void setup();
void RegisterComponents()
{
    #if defined(BMS_MODBUS) || defined(DATAVISUALIZATION)
        BMS.Add(EthInterface);
    #endif

    #ifdef DATAVISUALIZATION
		HMI.Init(HMIclient);
		HMI.Register(Pres1);
		HMI.Register(Pres2);
	#endif
    
    #ifdef BMS_MODBUS
        ModbusRTUClient.begin(BMS_MODBUSRTU_BAUD);
        // BMS.Add(HMIUnit);
        BMS.Add(ConductivityUnit);
        BMS.Add(Conduct1);
    #endif

    #if N_ANALOGBOARDS > 0
        BMS.Add(Board1);
        BMS.Add(FT201);
    #endif

    #if N_ANALOGBOARDS > 1
        BMS.Add(Board2);
    #endif
    
    #if N_ANALOGBOARDS > 2
        BMS.Add(Board3);
    #endif
    
    BMS.Add(Pressure1);
    BMS.Add(Pressure2);
    BMS.Add(Pressure3);
    BMS.Add(Pressure4);
}


#endif