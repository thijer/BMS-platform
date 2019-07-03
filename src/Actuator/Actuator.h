#ifndef ACTUATOR_H
#define ACTUATOR_H
#include "../include/BMS_Error.h"
#include "../Data_interfaces/AN_OUT.h"
#include "../Data_interfaces/DIG_OUT.h"
#include "../Entity/Entity.h"

#define ACT_DIG_OUT true
#define ACT_AN_OUT false

class Actuator: public Entity
{
	public:
	Actuator(const char* name, DIG_OUT& output);
	Actuator(const char* name, AN_OUT& output, double UpperLimit, double LowerLimit);
	~Actuator();
	void SetRaw(uint16_t setpoint);
	void SetReal(double setpoint);
	void SetBool(bool setpoint);
	
	// Entity function specializations
	void Update();
	void Maintain();
    void Init();
	void SetValue();
	BMS_ERROR GetError();

	void SetOutputRange(double NewUpperLimit, double NewLowerLimit);
	protected:
	
	private:
	
	double mLowerLimit;
	double mUpperLimit;
	bool mMode;
	BMS_ERROR mLatestError;
	uint16_t Convert_Real_to_Raw(double value);
	const char* mName;
	uint16_t mSetpoint;
	AN_OUT* mAnOutput;
	DIG_OUT* mDigOutput;
};

#endif