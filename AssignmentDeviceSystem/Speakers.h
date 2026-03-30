#pragma once
#include "SmartDevices.h"

// This class represents a smart speaker derived from the SmartDevices base class.
class Speakers : public SmartDevices // This defines a derived class Speakers that inherits from SmartDevices.
{
private:
    int Volume;        // This stores the speaker's volume level (0-100).
    bool IsPlaying;    // This stores the current playback state (true for Playing, false for Stopped).

public:
    // This is the constructor that initialises the speaker with a name and default values.
    Speakers(const string& Name);

    // This is the destructor to clean up the speaker instance.
    virtual ~Speakers();

    // This overridden function retrieves and returns the name of the speaker device.
    virtual string FindName() const override;

    // This overridden function toggles the playback state (Playing/Stopped) of the speaker.
    virtual void OneClickAction() override;

    // This overridden function displays detailed information about the speaker.
    virtual void Display() const override;

    // This overridden function provides a quick view of the speaker's current state.
    virtual void QuickView() override;

    // This overridden function saves the speaker's data to a file for persistence.
    virtual void SaveToFile(ofstream& WriteDeviceFile) const override;

    // This overridden function loads the speaker's data from a file.
    virtual void LoadFromFile(ifstream& LoadDeviceFile) override;

    // This function adjusts the speaker's volume level.
    void AdjustVolume(int NewVolume);

    // This function turns the speaker On or Off.
    void TogglePower();
};
