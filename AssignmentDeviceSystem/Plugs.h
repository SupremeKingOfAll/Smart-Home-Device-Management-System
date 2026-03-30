#pragma once
#include "SmartDevices.h"

class Plugs : public SmartDevices // This defines a derived class Plugs that inherits from SmartDevices.
{
private:
    int SleepTimer;                // This stores the sleep timer duration in minutes.
    vector<int> EnergyUsageHistory; // This keeps a record of historic energy usage readings.
    string Schedule;               // This stores a simple schedule for the plug.

public:
    // This is the constructor that initialises the plug with a name.
    Plugs(const string& Name);

    // This is the destructor that cleans up resources used by the plug.
    virtual ~Plugs();

    // This retrieves and returns the plug's name.
    virtual string FindName() const override;

    // This toggles the on/off state of the plug using Intermittent.
    virtual void OneClickAction() override;

    // This displays detailed information about the plug, including its energy usage and schedule.
    virtual void Display() const override;

    // This provides a quick summary of the plug's current state.
    virtual void QuickView() override;

    // This saves the plug's data to a file.
    virtual void SaveToFile(ofstream& WriteDeviceFile) const override;

    // This loads the plug's data from a file.
    virtual void LoadFromFile(ifstream& LoadDeviceFile) override;

    // This sets the sleep timer for the plug in minutes.
    void SetSleepTimer(int Timer);

    // This adds an energy usage reading to the history.
    void AddEnergyUsage(int Usage);

    // This displays the plug's historic energy usage readings.
    void ViewEnergyHistory() const;

    // This sets a simple schedule for the plug.
    void SetSchedule(const string& NewSchedule);
};
