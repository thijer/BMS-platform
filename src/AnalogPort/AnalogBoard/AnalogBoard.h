#ifndef ANALOGBOARD_H
#define ANALOGBOARD_H

#include <Wire.h>
// #include "../AnalogPortMode.h"
#include "../../include/BMS_Error.h"
#include "../../Entity/Entity.h"
#include "../PortMode.h"
// #include "stdint.h"
/* 
 * This library is used for interaction with a custom made board for reading out 
 * industrial level sensors using 4-20mA or 0-10V signals. Communication
 * with an MCU is done using the two-wire bus. The ADC's are 2x MCP3424. Signal mode selction
 * (0-10V  or 4-20mA) is done using the PCA9554 two wire port expander.
 *  */

#define SETTING_RDY 7
#define SETTING_CH 5
#define SETTING_CVM 4
#define SETTING_SPR 2
#define SETTING_GN 0

#define SET_CHANNEL(channel, reg) (reg |= ((channel & 0b00000011) << SETTING_CH))
#define SET_SPR(rate, reg) (reg |= ((rate & 0b00000011) << SETTING_SPR))
#define SET_GAIN(gain, reg) (reg |= ((gain & 0b00000011) << SETTING_GN))
#define SET_CONVMODE(conm, reg) (reg |= ((conm & 0b00000001) << SETTING_CVM))
#define SET_CONVERSION(conv, reg) (reg |= ((conv & 0b00000001) << SETTING_RDY))

#define SET_FLAG(val, register, mask, pos) (reg |= ((val & mask) << pos))

#define MS_REG_INP 0
#define MS_REG_OUT 1
#define MS_REG_POL 2
#define MS_REG_CTRL 3

enum ConvType { ONE_SHOT, CONTINUOUS };
// enum Channel { CH1, CH2, CH3, CH4 };
enum SampleRate { SR12B, SR14B, SR16B, SR18B };
enum Gain { GAINx1, GAINx2, GAINx4, GAINx8 };
enum PinType { PIN_LOW, PIN_HIGH, PIN_FLOAT };
enum ConvStatus { R_OK, R_UNDERFLOW, R_OVERFLOW, R_I2C, R_IN_PROGRESS, R_TIMEOUT };
enum GCall_t { GC_LATCH=0x04, GC_RESET=0x06, GC_CONVERSION=0x08 };

class Analogboard: public Entity
{
    public:
    Analogboard(uint8_t adc1_addr, uint8_t adc2_addr, uint8_t mode_addr);
    ~Analogboard();
    
    // Entity interface specializations
    void Init();
    void Maintain();
    void Update();
    BMS_ERROR GetError();

    BMS_ERROR Get(uint8_t port, BMS_DATA_TYPE* value);
    void Setmode(uint8_t port, Mode mode);      // Change input mode (4-20mA / 0-10V)
    Mode Getmode(uint8_t port);                 // Returns the current input mode.
    // bool SetConfig();
    
    private:
    
    uint8_t mADC1_addr = 0;     //I2C address of the first MCP3424 ADC
    uint8_t mADC2_addr = 0;     //I2C address of the second MCP3424 ADC
    uint8_t mMode_addr = 0;     //I2C address of the PCA9554 port expander
    
    // uint8_t output_config = 0;
    
    // These arrays map the virtual port of the software to the physical pins 
    // on the port expander and the adc. Refer to the pcb design to change the port mappings
    const uint8_t ModeSelect_pins[8] = {3, 2, 1, 0, 7, 6, 5, 4};    //maps the physical port expander pins to a port
    const uint8_t ADC_pins[4] = {2,3,0,1};                          //maps the physical adc pins to a port
    
    uint8_t mADC_addr[8];       //holds the corresponding adc i2c address for a specific port
    uint8_t mADC_config[8];     //holds the configuration of the adc for a specific port
    
    uint8_t mMS_register;       //holds sensor mode settings of all analog inputs
    uint8_t mMS_pinconfig;      //holds pin input/output configuration settings. defaults to all output.
};

#endif