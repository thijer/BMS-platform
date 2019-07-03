#include "Actuator.h"

Actuator::Actuator(const char* name, DIG_OUT& output):
    mName(name),
    mAnOutput(nullptr),
    mDigOutput(&output),
    mMode(ACT_DIG_OUT),
    mUpperLimit(0.0),
    mLowerLimit(0.0)
{
	
}

Actuator::Actuator(const char* name, AN_OUT& output, double UpperLimit, double LowerLimit):
    mName(name),
    mAnOutput(&output),
    mDigOutput(nullptr),
    mMode(ACT_AN_OUT),
    mUpperLimit(UpperLimit),
    mLowerLimit(LowerLimit)
{
	
}

Actuator::~Actuator()
{
	
}

void Actuator::Update()
{
    if(mMode == ACT_AN_OUT)
    {
        mLatestError = mAnOutput->Set(mSetpoint);
    }
    else
    {
        mLatestError = mDigOutput->Set(bool(mSetpoint));
    }
}

void Actuator::Init()
{
    if(mMode == ACT_AN_OUT)
    {
        mAnOutput->Init();
    }
    else if(mMode == ACT_DIG_OUT)
    {
        mDigOutput->Init();
    }
    
}

void Actuator::Maintain()
{
    
}

BMS_ERROR Actuator::GetError()
{
    return mLatestError;
}

void Actuator::SetOutputRange(double NewUpperLimit, double NewLowerLimit)
{
    mLowerLimit = NewLowerLimit;
    mUpperLimit = NewUpperLimit;
}

void Actuator::SetRaw(uint16_t setpoint)
{
    mSetpoint = setpoint;
}

void Actuator::SetReal(double setpoint)
{
    if(mLowerLimit == 0.0 && mUpperLimit == 0.0) return;
    mSetpoint = Convert_Real_to_Raw(setpoint);
}

void Actuator::SetBool(bool setpoint)
{
    mSetpoint = uint16_t(setpoint);
}

void Actuator::SetValue()
{
    if(mMode == ACT_AN_OUT)
    {
        mLatestError = mAnOutput->Set(mSetpoint);
    }
    else
    {
        mLatestError = mDigOutput->Set(bool(mSetpoint));
    }
}

uint16_t Actuator::Convert_Real_to_Raw(double value)
{
    double temp = ((value - mLowerLimit) / (mUpperLimit - mLowerLimit)) * 65536.0;
    return uint16_t(temp);
}
