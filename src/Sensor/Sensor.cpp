#include "Sensor.h"

// void Sensor::Update()
// {
//     BMS_DATA_TYPE temp = 0;
//     // DEBUG.println("Retrieving data:");
//     BMS_ERROR tempError = mDatasource->Get(&temp);
//     // DEBUG.print("ERR:\t");
//     // DEBUG.println(tempError);
        
//     if(tempError == ERR_NO_BMS_ERROR)
//     {
//         // DEBUG.println("No error.");
//         mRaw_Value = temp;
//         Convert_Raw_to_Real();
//     }
//     else mLastError = tempError;
// }

void Sensor::GetValue()
{
    BMS_DATA_TYPE temp = 0;
    // DEBUG.println("Retrieving data:");
    BMS_ERROR tempError = mDatasource->Get(&temp);
    // DEBUG.print("ERR:\t");
    // DEBUG.println(tempError);
        
    if(tempError == ERR_NO_BMS_ERROR)
    {
        // DEBUG.println("No error.");
        mRaw_Value = temp;
        if(mConversionMode) Convert_Raw_to_Real();
        else Transform_Raw_to_Real();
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
    mReal_Value = temp * (mUpperLimitSensor - mLowerLimitSensor) / BMS_DATA_MAXVAL + mLowerLimitSensor;
}

void Sensor::Transform_Raw_to_Real()
{
    float temp = 0;
    memcpy(&temp, &mRaw_Value, 4);
    mReal_Value = double(temp);
}

Sensor::Sensor(const char* Name, AN_IN& source, double UpperLimitSensor, double LowerLimitSensor, bool convMode): 
    mName(Name),
    mDatasource(&source),
    mUpperLimitSensor(UpperLimitSensor), 
    mLowerLimitSensor(LowerLimitSensor),
    mConversionMode(convMode)
{

}

Sensor::Sensor(const char* Name, AN_IN& source, double UpperLimitSensor, double LowerLimitSensor, double UpperLimitAlarm, double LowerLimitAlarm, bool convMode) : 
    mName(Name),
    mDatasource(&source),
    mUpperLimitSensor(UpperLimitSensor), 
    mLowerLimitSensor(LowerLimitSensor),
    mUpperLimitAlarm(UpperLimitAlarm), 
    mLowerLimitAlarm(LowerLimitAlarm),
    mConversionMode(convMode)
{
    
}