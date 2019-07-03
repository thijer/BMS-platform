#include "Sensor.h"

void Sensor::Update()
{
    uint16_t temp = 0;
    // DEBUG.println("Retrieving data:");
    BMS_ERROR tempError = mDatasource->Get(&temp);
    // DEBUG.print("ERR:\t");
    // DEBUG.println(tempError);
        
    if(tempError == ERR_NO_BMS_ERROR)
    {
        // DEBUG.println("No error.");
        mRaw_Value = temp;
        Convert_Raw_to_Real();
    }
    else mLastError = tempError;
}

void Sensor::GetValue()
{
    uint16_t temp = 0;
    // DEBUG.println("Retrieving data:");
    BMS_ERROR tempError = mDatasource->Get(&temp);
    // DEBUG.print("ERR:\t");
    // DEBUG.println(tempError);
        
    if(tempError == ERR_NO_BMS_ERROR)
    {
        // DEBUG.println("No error.");
        mRaw_Value = temp;
        Convert_Raw_to_Real();
    }
    else mLastError = tempError;
}

void Sensor::Init()
{
    mDatasource->Init();
}

void Sensor::Maintain()
{
    
}

BMS_ERROR Sensor::GetError()
{
    return mLastError;
}

void Sensor::Convert_Raw_to_Real()
{
    double temp = double(mRaw_Value);
    mReal_Value = temp * (mUpperLimitSensor - mLowerLimitSensor) / 65536.0 + mLowerLimitSensor;
}

Sensor::Sensor(const char* Name, AN_IN& source, double UpperLimitSensor, double LowerLimitSensor): 
    mName(Name),
    mDatasource(&source),
    mUpperLimitSensor(UpperLimitSensor), 
    mLowerLimitSensor(LowerLimitSensor)
{

}

Sensor::Sensor(const char* Name, AN_IN& source, double UpperLimitSensor, double LowerLimitSensor, double UpperLimitAlarm, double LowerLimitAlarm) : 
    mName(Name),
    mDatasource(&source),
    mUpperLimitSensor(UpperLimitSensor), 
    mLowerLimitSensor(LowerLimitSensor),
    mUpperLimitAlarm(UpperLimitAlarm), 
    mLowerLimitAlarm(LowerLimitAlarm)
{
    
}