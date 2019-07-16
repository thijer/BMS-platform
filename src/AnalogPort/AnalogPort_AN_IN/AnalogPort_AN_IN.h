#ifndef ANALOGPORT_AN_IN_H
#define ANALOGPORT_AN_IN_H
#include "../../Data_interfaces/AN_IN.h"
#include "../AnalogBoard/AnalogBoard.h"
#include "../../include/BMS_Error.h"
#include "../PortMode.h"

class AnalogPort_AN_IN: public AN_IN
{
	public:
	AnalogPort_AN_IN(Analogboard& board, uint8_t port, Mode mode);
	~AnalogPort_AN_IN();
	void Init();
    void Setmode(Mode mode);
    BMS_ERROR Get(BMS_DATA_TYPE* value);

	protected:
	
	private:
	Analogboard* mBoard;
	uint8_t mPort;
    Mode mMode;
};

#endif