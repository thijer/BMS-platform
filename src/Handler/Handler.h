#ifndef HANDLER_H
#define HANDLER_H
#include <ArduinoSTL.h>
#include "../Entity/Entity.h"
#include "../include/BMS_Error.h"
#include "stdint.h"
#include <Print.h>
#include <avr/pgmspace.h>

/**
 * The Handler object is a single object to manage all BMS software components 
 * equipped with the Entity interface. The Handler provides several functions of which each calls
 * the corresponding function of each BMS component added to the Handler.
 * For instance, some BMS components need to be initialized at the start of the BMS, in order for it to function
 * in the rogram loop. Those objects have their required routines in the function which
 * specializes the Entity interface function Init(). At the start of the BMS, all Init methods of the added
 * objects are called.
 */

using std::vector;
	
class Handler
{
	public:
	Handler();
	~Handler();
	void Add(Entity& Component);
	void Init();
	void Maintain();
	void Errors();
	void Errors(Print& errout);
	void Set();
	void Get();

	protected:
	private:
	void Update();
	void Add(Entity& Component, uint8_t level);			// not supported yet. offers the option to initialize and execute 
														// BMS entity function in a specific order. I.E. network needs to 
														// initialized first before ModbusTCP can initialize.
	vector<Entity*> Components;
	vector<Entity*> Level1;
	vector<Entity*> Level2;
	vector<Entity*> Level3;
};

// void Add(Entity* ptr);

#endif
