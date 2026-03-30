#pragma once
#include "SmartDevices.h"

// This class represents a radiator valve device derived from the SmartDevices base class.
class RadiatorValves : public SmartDevices // This defines a derived class RadiatorValves that inherits from SmartDevices.
{
private:
    int CurrentTemperature;   // This stores the current temperature in degrees Celsius.
    string Schedule;          // This stores the schedule for the radiator valve.

public:
    // This is the constructor that initialises the radiator valve with a name and default values.
    RadiatorValves(const string& Name);

    // This is the destructor that cleans up the radiator valve instance.
    virtual ~RadiatorValves();

    // This overridden function retrieves and returns the name of the radiator valve device.
    virtual string FindName() const override;

    // This overridden function toggles the power state (ON/OFF) of the radiator valve.
    virtual void OneClickAction() override;

    // This overridden function displays detailed information about the radiator valve, including power state and current temperature.
    virtual void Display() const override;

    // This overridden function provides a quick view of the radiator valve's current state, such as power status and temperature.
    virtual void QuickView() override;

    // This function sets the current temperature for the radiator valve.
    void SetCurrentTemp(int Temperature);

    // This function sets the schedule for the radiator valve.
    void SetSchedule();

    // This overridden function saves the radiator valve's data to a file for persistence.
    virtual void SaveToFile(ofstream& WriteDeviceFile) const override;

    // This overridden function loads the radiator valve's data from a file.
    virtual void LoadFromFile(ifstream& LoadDeviceFile) override;

    // This toggles the power state of the radiator valve.
    void TogglePower();
};
