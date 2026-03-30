#pragma once
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <numeric>
#include <limits>

using namespace std;

class SmartDevices //This is the base class for all smart devices.
{
protected:
    bool Intermittent;  //This indicates whether the device is in an intermittent state.
    string DeviceName;  //This stores the name of the device.

public:
    //This is the destructor for the base class. It ensures proper cleanup of derived objects.
    virtual ~SmartDevices();

    //This is the constructor to initialise the device with a name and intermittent state.
    SmartDevices(const string& Name, bool Intermittent);

    //This pure virtual function provides a quick summary of the device's current state.
    virtual void QuickView() = 0;

    //This pure virtual function retrieves and returns the device's name.
    virtual string FindName() const = 0;

    //This pure virtual function performs a quick toggle or action for the device (e.g., on/off).
    virtual void OneClickAction() = 0;

    //This pure virtual function displays detailed information about the device.
    virtual void Display() const = 0;

    //This pure virtual function saves the device's data to a file.
    virtual void SaveToFile(ofstream& WriteDeviceFile) const = 0;

    //This pure virtual function loads the device's data from a file.
    virtual void LoadFromFile(ifstream& LoadDeviceFile) = 0;
};
