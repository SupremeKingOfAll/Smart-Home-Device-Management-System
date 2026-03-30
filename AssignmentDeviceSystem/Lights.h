#pragma once
#include "SmartDevices.h"

class Lights : public SmartDevices // This defines a derived class Lights that inherits from SmartDevices.
{
private:
    int Brightness; // This stores the brightness level of the light.
    int SleepTimer; // This stores the sleep timer duration for the light.

public:
    // This is the constructor that initialises the light with a name, intermittent state, brightness, and sleep timer.
    Lights(const string& name, bool Intermittent = false, int Brightness = 100, int SleepTimer = 0);

    // This is the destructor that cleans up resources used by the light.
    virtual ~Lights();

    // This provides a quick overview of the light's current state.
    void QuickView() override;

    // This toggles the light's on/off state.
    void OneClickAction() override;

    // This displays detailed information about the light, including brightness and sleep timer.
    void Display() const override;

    // This retrieves and returns the light's name.
    string FindName() const override;

    // This saves the light's data to a file.
    void SaveToFile(ofstream& WriteDeviceFile) const override;

    // This loads the light's data from a file.
    void LoadFromFile(ifstream& LoadDeviceFile) override;

    // This allows the user to change the brightness level of the light.
    void ChangeBrightness(int Brightness);

    // This allows the user to set a new sleep timer for the light.
    void ChangeSleepTimer(int SleepTimer);

    // This toggles the intermittent state of the light.

};
