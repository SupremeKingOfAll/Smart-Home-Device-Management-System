#pragma once
#include "SmartDevices.h"


using namespace std;

class HumiditySensors : public SmartDevices // This defines a derived class HumiditySensors that inherits from SmartDevices.
{
private:
    vector<int> HumidityReads; // This stores the historic humidity readings as a list of integers.
    int CurrentHumidity;       // This keeps track of the current humidity level.
    int MaxThreshold;          // This represents the maximum acceptable humidity level.
    int MinThreshold;          // This represents the minimum acceptable humidity level.

public:
    HumiditySensors(const string& Name); // This is a constructor that initialises the humidity sensor with a device name.

    virtual ~HumiditySensors(); // This is a virtual destructor ensuring proper cleanup of resources.
    virtual string FindName() const override; // This function returns the name of the device.
    virtual void OneClickAction() override; // This function toggles the power state of the device.
    virtual void Display() const override; // This function displays detailed information about the device.
    virtual void QuickView() override; // This function provides a quick view of the current status of the device.
    virtual void SaveToFile(ofstream& WriteDeviceFile) const override; // This function saves the device data to a file.
    virtual void LoadFromFile(ifstream& LoadDeviceFile) override; // This function loads the device data from a file.

    void AddHistoricReading(int Reading); // This adds a new humidity reading to the historic data.
    void HumidityThresholds(int Min, int Max); // This sets the minimum and maximum humidity thresholds.
    void HumidityHistory() const; // This displays all the stored humidity readings.
    void SetMinThreshold(int NewMinThreshold); // This updates the minimum humidity threshold with validation.
    void SetMaxThreshold(int NewMaxThreshold); // This updates the maximum humidity threshold with validation.

    string HumidityWarning() const; // This generates a warning if the current humidity is outside the thresholds.
    int GetMinThreshold() const; // This returns the current minimum humidity threshold.
    int GetMaxThreshold() const; // This returns the current maximum humidity threshold.
};
