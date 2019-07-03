#ifndef SENSORS_H
#define SENSORS_H

#include <ArduinoSTL.h>
#include "Entity/Entity.h"
#include "Sensor/Sensor.h"
#include "Actuator/Actuator.h"
#include "Analog_Ports.h"
#include "Modbus_Devices.h"
#include "Handler/Handler.h"

Handler BMS;

void Add(Entity* ptr);


// Define here all the sensor objects to be used in the BMS
Sensor LT101("LT101", AN4, 4000.0, 0.0);
Sensor CT201("CT201", CT201_REG, 5000.0, 0.0);

Actuator AV201("AV201", DIG_OUT_1);

using std::vector;
vector<Entity*> Components;

void RegisterComponents()
{
    BMS.Add(AV201);
    BMS.Add(LT101);
    BMS.Add(CT201);
}




#endif