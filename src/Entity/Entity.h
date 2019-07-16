#ifndef ENTITY_H
#define ENTITY_H
#include "../include/BMS_Error.h"

class Entity
{
	public:
	virtual void Maintain();
	virtual void Init();
	virtual BMS_ERROR GetError();
	virtual void Update();			// deprecated
	virtual void GetValue();
	virtual void SetValue();
	protected:
	Entity();
	~Entity();
	
	private:
	
};

#endif