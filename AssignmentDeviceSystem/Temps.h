#pragma once
#include "SmartDevices.h"


// This class represents a temperature sensor device derived from the SmartDevices base class.
class Temps : public SmartDevices // This defines a derived class Temps that inherits from SmartDevices.
{
private:
    bool OnOROff;                  // This manages the on/off state of the temperature sensor.
    int CurrentTemperature;        // This stores the current temperature reading.
    vector<int> TemperatureHistory; // This stores the history of temperature readings.
    int MaxTemperature;            // This defines the maximum temperature threshold.
    int MinTemperature;            // This defines the minimum temperature threshold.

public:
    // This is the constructor that initialises the temperature sensor with a name and default values for thresholds.
    Temps(const string& Name);

    // This is the destructor to clean up the temperature sensor instance.
    virtual ~Temps();

    // This overridden function retrieves and returns the name of the temperature sensor device.
    virtual string FindName() const override;

    // This overridden function simulates a temperature check, generating a random reading and logging it.
    virtual void OneClickAction() override;

    // This overridden function displays detailed information about the sensor, including thresholds and history.
    virtual void Display() const override;

    // This overridden function provides a quick view of the current temperature and thresholds.
    virtual void QuickView() override;

    // This function allows updating the minimum and maximum temperature thresholds.
    void SetTemp(int Min, int Max);

    // This function toggles the power state (on/off) of the temperature sensor.
    void TogglePowerState();

    // This function logs a new temperature reading into the history.
    void TempReading(int Temperature);

    // This function displays the full history of temperature readings.
    void ViewTempHistory() const;

    // This overridden function saves the temperature sensor's data to a file for persistence.
    virtual void SaveToFile(ofstream& WriteDeviceFile) const override;

    // This overridden function loads the temperature sensor's data from a file.
    virtual void LoadFromFile(ifstream& LoadDeviceFile) override;
};
