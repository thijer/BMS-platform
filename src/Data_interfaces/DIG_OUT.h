#ifndef DIG_OUT_H
#define DIG_OUT_H
#include "../include/BMS_Error.h"

class DIG_OUT
{
	public:
	virtual BMS_ERROR Set(bool state) = 0;
	virtual void Init() = 0;
	protected:
	DIG_OUT();
	~DIG_OUT();
	
	private:
	
};

#endif