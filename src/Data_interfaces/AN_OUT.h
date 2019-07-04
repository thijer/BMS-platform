#ifndef AN_OUT_H
#define AN_OUT_H
#include "stdint.h"
#include "../include/BMS_Error.h"

class AN_OUT
{
	public:
	virtual BMS_ERROR Set(BMS_DATA_TYPE state) = 0;
	virtual void Init() = 0;
	
	protected:
	AN_OUT();
	~AN_OUT();
	private:
	
};

#endif