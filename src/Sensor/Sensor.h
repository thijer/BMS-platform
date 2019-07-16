#ifndef SENSOR_H
#define SENSOR_H
#include "../include/BMS_Error.h"
#include "../Data_interfaces/AN_IN.h"
#include "../Entity/Entity.h"
#include <cstring>

class Sensor: public Entity
{
    public:
    const char* GetName() { return mName; }
    uint16_t GetRaw() { return mRaw_Value; }
    double GetReal() { return mReal_Value; }
    void SetAlarmRange(double Upper, double Lower);
    void SetSensorRange(double Upper, double Lower);
    
    // Entity interface specializations
    void GetValue();
    // void Update();
    void Maintain();
    void Init();
    BMS_ERROR GetError();
    
    //CONSTRUCTORS
    Sensor(const char* Name, AN_IN& source, double UpperLimitSensor, double LowerLimitSensor, bool convMode = true);
    Sensor(const char* Name, AN_IN& source, double UpperLimitSensor, double LowerLimitSensor, double UpperLimitAlarm, double LowerLimitAlarm, bool convMode = true);
    
    private:
    //MEMBER FUNCTIONS
    void Convert_Raw_to_Real();
    void Transform_Raw_to_Real();

    //MEMBER VARIABLES
    AN_IN* mDatasource;         // pointer to the child data source object. This can be an analogport, modbus register or scpi load register
    double mUpperLimitSensor, mLowerLimitSensor;
    double mUpperLimitAlarm, mLowerLimitAlarm;
    BMS_DATA_TYPE mRaw_Value = 0;
    double mReal_Value = 0.0;
    const char* mName;
    BMS_ERROR mLastError;
    bool mConversionMode;
};


#endif