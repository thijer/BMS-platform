
#include "src/include/Indio_includer.h"
#include "src/Network_Definitions.h"
#include <Wire.h>
#include "src/include/BMS_Error.h"
#include "src/Statemachine.h"

/*
 * enabled features
 * comment to disable features 
*/
// #define DATAVISUALIZATION
#define LCDVISUALIZATION

#include "src/Peripherals.h"





#ifdef DATAVISUALIZATION
	#include <Thing.h>
	// Thingsboard data visualization required objects
	EthernetClient HMIclient;
	// const char* accesstoken = "L1hz0JFxReGQ7TUn5VQs";
	Thing HMI("192.168.0.100", "L1hz0JFxReGQ7TUn5VQs");

	DoubleProperty Pres1("Pressure Salt (mBar)", TELEMETRY);
	DoubleProperty Pres2("Pressure Acid (mBar)", TELEMETRY);
#endif

#ifdef LCDVISUALIZATION
	#include <UC1701.h>
	// Industruino LCD objects
	UC1701 lcd;
	const int backlightPin = 26;         // PWM output pin that the LED backlight is attached to
	int backlightIntensity = 150;        // LCD backlight intesity
	void UpdateDisp();

#endif

// function declarations
void UpdateSerial();

void setup()
{
	RegisterComponents();

	#ifdef DATAVISUALIZATION
		HMI.Init(HMIclient);
		HMI.Register(Pres1);
		HMI.Register(Pres2);
	#endif
	
	// Initialize serial debugging
  	DEBUG.begin(115200);
	delay(2000);
	
	#ifdef LCDVISUALIZATION
		// Initialize LCD
		pinMode(backlightPin, OUTPUT);      //set backlight pin to output
		analogWrite(backlightPin, backlightIntensity); 
		lcd.begin();
		delay(1000);
  	#endif
	
	// Register components
	DEBUG.println("Registered");

	// Initialize components
	BMS.Init();
}

void loop()
{
	// Measure update duration
	uint64_t start_t = micros();
	BMS.Get();
	// BMS.Update();
	uint64_t end_t = micros();
	DEBUG.print("Update duration:\t");
	DEBUG.println(uint32_t(end_t - start_t));

	BMS.Errors(DEBUG);

	#ifdef DATAVISUALIZATION
		// Update thingsboard properties with updated values
		Pres1.Set(Pressure1.GetReal());
		Pres2.Set(Pressure2.GetReal());

		// Process Thingsboard communication
		HMI.Handle();
	#endif

	#ifdef LCDVISUALIZATION
		// Update Display
		UpdateDisp();
	#endif

	// Send debug data over serial
	UpdateSerial();

	delay(100);
}

void UpdateSerial()
{
	DEBUG.print("Pressure1, raw: \t");
	DEBUG.println(Pressure1.GetRaw());
	DEBUG.print("Pressure1, Real:\t");
	DEBUG.println(Pressure1.GetReal());
	
	DEBUG.print("Pressure2, raw: \t");
	DEBUG.println(Pressure2.GetRaw());
	DEBUG.print("Pressure2, Real:\t");
	DEBUG.println(Pressure2.GetReal());
	
	DEBUG.print("Pressure3, raw: \t");
	DEBUG.println(Pressure3.GetRaw());
	DEBUG.print("Pressure3, Real:\t");
	DEBUG.println(Pressure3.GetReal());
	
	DEBUG.print("Pressure4, raw: \t");
	DEBUG.println(Pressure4.GetRaw());
	DEBUG.print("Pressure4, Real:\t");
	DEBUG.println(Pressure4.GetReal());
}

#ifdef LCDVISUALIZATION
	void UpdateDisp()
	{
		#define OFFSET 10
		lcd.setCursor(OFFSET,0);
		lcd.print(Pressure1.GetName());
		lcd.setCursor(OFFSET,1);
		lcd.print(Pressure1.GetReal());
		
		lcd.setCursor(OFFSET,2);
		lcd.print(Pressure2.GetName());
		lcd.setCursor(OFFSET,3);
		lcd.print(Pressure2.GetReal());

		lcd.setCursor(OFFSET,4);
		lcd.print(Pressure3.GetName());
		lcd.setCursor(OFFSET,5);
		lcd.print(Pressure3.GetReal());
		
		lcd.setCursor(OFFSET,6);
		lcd.print(Pressure4.GetName());
		lcd.setCursor(OFFSET,7);
		lcd.print(Pressure4.GetReal());
		
	}
#endif