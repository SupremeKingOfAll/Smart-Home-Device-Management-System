#include "SmartDevices.h"
//Constructor that initialises the smart device with its name and intermittent state.
SmartDevices::SmartDevices(const string& Name, bool Intermittent): DeviceName(Name), Intermittent(Intermittent)
{
	
}
//Destructor that ensures the smart device is properly destroyed and its resources are freed.
SmartDevices::~SmartDevices()
{
	cout << "| Smart device destroyed. |\n";
}