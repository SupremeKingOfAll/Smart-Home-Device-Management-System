#pragma once
#include <fstream>
#include <iostream>
#include "SmartDevices.h"

class FileManagement
{
public:
    //This saves the data of a specified device to a file.
    void SaveDevice(const SmartDevices* Device, const string& FileName);

    //This loads the data of a specified device from a file.
    void LoadDevice(SmartDevices* Device, const string& FileName);
};
