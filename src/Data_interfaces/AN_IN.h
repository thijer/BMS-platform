#ifndef AN_IN_H
#define AN_IN_H
#include "stdint.h"
#include "../include/BMS_Error.h"

class AN_IN
{
	public:
	virtual BMS_ERROR Get(BMS_DATA_TYPE* value) = 0;
	virtual void Init() = 0;
	protected:
	AN_IN();
	~AN_IN();
	private:

};

#endif