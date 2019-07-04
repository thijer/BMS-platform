#include "AnalogBoard.h"

Analogboard::Analogboard(uint8_t adc1_addr, uint8_t adc2_addr, uint8_t mode_addr):
    mADC1_addr(adc1_addr),
    mADC2_addr(adc2_addr),
    mMode_addr(mode_addr)
{
    
}

void Analogboard::Init()
{
    for(uint8_t i = 0; i < 4; i++)
    {
        SET_CHANNEL(ADC_pins[i], mADC_config[i]);
        SET_SPR(2, mADC_config[i]);
        SET_CONVMODE(0, mADC_config[i]);
        SET_GAIN(0, mADC_config[i]);
        mADC_addr[i] = mADC1_addr;
    }
    for(uint8_t i = 4; i < 8; i++)
    {
        SET_CHANNEL(ADC_pins[i-4], mADC_config[i]);
        SET_SPR(2, mADC_config[i]);
        SET_CONVMODE(0, mADC_config[i]);
        SET_GAIN(0, mADC_config[i]);
        mADC_addr[i] = mADC2_addr;
    }
    // set all Mode selector pins to output mode
    mMS_pinconfig = 0;
    
    Wire.beginTransmission(mMode_addr);
    Wire.write((uint8_t)MS_REG_CTRL);
    Wire.write((uint8_t)mMS_pinconfig);
    Wire.endTransmission();
}



BMS_ERROR Analogboard::Get(uint8_t port, BMS_DATA_TYPE* value)
{
    if(port > 7) return ERR_ANALOGBOARD_WRONG_PORT;
    uint8_t byte1, byte2, current_reg;
    Wire.beginTransmission(mADC_addr[port]);
    Wire.write(mADC_config[port]);
    Wire.requestFrom(mADC_addr[port], 3);
    
    while(Wire.available() < 3) {} // Blocking
    byte1 = Wire.read();
    byte2 = Wire.read();
    current_reg = Wire.read();
    Wire.endTransmission();
    
    BMS_DATA_TYPE temp = 0;
    temp = (byte1 << 8) | byte2;
    *value = temp;
    return ERR_NO_BMS_ERROR;
}

void Analogboard::Setmode(uint8_t port, Mode mode)
{
    if(mode == CURRENTLOOP)         mMS_register |= (1 << ModeSelect_pins[port]);
    else if(mode == VOLTAGESIGNAL)  mMS_register &= ~(1 << ModeSelect_pins[port]);
    else return;
    Wire.beginTransmission(mMode_addr);
    Wire.write((uint8_t)MS_REG_OUT);
    Wire.write((uint8_t)mMS_register);
    Wire.endTransmission();
}

Mode Analogboard::Getmode(uint8_t port)
{
    return Mode((mMS_register >> port) & 1UL);
}

Analogboard::~Analogboard()
{
    
}

void Analogboard::Maintain()
{

}