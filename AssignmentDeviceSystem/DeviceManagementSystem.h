#include "SmartDevices.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

class DeviceManagementSystem
{
private:
    //This stores a list of pointers to all the smart devices.
    vector<SmartDevices*> DeviceList;

protected:
    //This checks whether the given device name is unique within the system.
    bool IfNameIsUnique(const string& Name) const;

public:
    //Destructor. This ensures that all dynamically allocated devices are properly freed.
    virtual ~DeviceManagementSystem();

    //This adds a new device to the system based on user input.
    void AddDevices();

    //This removes a device from the system by its name.
    void RemoveDevices();

    //This displays a list of all devices currently in the system.
    void DisplayDevices();

    //This sorts devices alphabetically by their names.
    void SortByName();

    //This sorts devices based on their type (e.g., Light, Plug).
    void SortByDeviceType();

    //This saves the current list of devices to a specified file.
    void SaveFile(const string& FileName);

    //This loads the list of devices from a specified file.
    void LoadFile();

    // This dispalys the device details.
    void ViewDeviceDetails();

    // This allows you to change device settings.
    void AdjustDeviceSettings();

    //This performs a one-click action specific to a selected device.
    void OneClickAction();

    //This displays a menu system and handles user interaction for device management.
    void MenuSystem();

    //This will clear the console in case of there is an overflow of data.
    void ClearConsole(); 
};
