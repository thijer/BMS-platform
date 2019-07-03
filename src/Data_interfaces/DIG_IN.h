#ifndef DIG_IN_H
#define DIG_IN_H
#include "../include/BMS_Error.h"

class DIG_IN
{
	public:
	// virtual bool Get() = 0;
	virtual BMS_ERROR Get(bool* value) = 0;
	virtual void Init() = 0;
	protected:
	DIG_IN();
	~DIG_IN();
	private:
	
};

#endif