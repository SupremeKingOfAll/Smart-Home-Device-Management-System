#pragma once
#include "SmartDevices.h"

// This class represents smart sockets derived from the SmartDevices base class.
class Sockets : public SmartDevices // This defines a derived class Sockets that inherits from SmartDevices.
{
private:
    int SleepTimer;           // This stores the sleep timer in minutes.
    int EnergyUsage;          // This stores the total energy usage in kilowatt-hours (kWh).
    string Schedule;          // This stores the schedule for the socket device.

public:
    // This is the constructor that initialises the socket with a name and default values.
    Sockets(const string& Name);

    // This is the destructor to clean up the socket instance.
    virtual ~Sockets();

    // This overridden function retrieves and returns the name of the socket device.
    virtual string FindName() const override;

    // This overridden function toggles the power state (ON/OFF) of the socket.
    virtual void OneClickAction() override;

    // This overridden function displays detailed information about the socket, including power state, sleep timer, and energy usage.
    virtual void Display() const override;

    // This overridden function provides a quick view of the socket's current state, such as power status and energy usage.
    virtual void QuickView() override;

    // This function sets the sleep timer for the socket.
    void SetSleepTimer(int Timer);

    // This function adds energy usage data to the socket's record.
    void AddEnergyUsage(int Usage);

    // This overridden function saves the socket's data to a file for persistence.
    virtual void SaveToFile(ofstream& WriteDeviceFile) const override;

    // This overridden function loads the socket's data from a file.
    virtual void LoadFromFile(ifstream& LoadDeviceFile) override;

    // This function sets the schedule for the socket device.
    void SetSchedule(const string& NewSchedule);
};
