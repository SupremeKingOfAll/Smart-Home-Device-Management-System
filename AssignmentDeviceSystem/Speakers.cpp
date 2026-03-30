#include "Speakers.h"

// Constructor to initialise the speaker with a name and default values.
Speakers::Speakers(const string& Name) 
    : SmartDevices(Name, false), Volume(50), IsPlaying(false) // Default volume to 50 and playback state to stopped.
{
   
}

// Destructor to clean up the speaker instance.
Speakers::~Speakers()
{
    cout << "| Speaker device / " << DeviceName << " / has been successfully removed! |\n";
}

// This function retrieves and returns the name of the speaker device.
string Speakers::FindName() const
{
    return DeviceName;
}

// This function toggles the playback state (Playing/Stopped).
void Speakers::OneClickAction()
{
    if (!Intermittent) // Ensure the speaker is powered ON.
    {
        cout << "| Error: Speaker / " << DeviceName << " / is OFF. Turn it ON to play. |\n";
        return;
    }

    IsPlaying = !IsPlaying; // Toggle playback state.
    cout << "| Speaker / " << DeviceName << " / is now " << (IsPlaying ? "Playing" : "Stopped") << ". |\n";
}

// This function displays detailed information about the speaker, including power state, volume, and playback status.
void Speakers::Display() const
{
    cout << "| Speaker / " << DeviceName << " / Details |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Volume: " << Volume << "% |\n";
    cout << "| Playback: " << (IsPlaying ? "Playing" : "Stopped") << " |\n";
}

// This function provides a quick view of the speaker's current state, including volume and playback status.
void Speakers::QuickView()
{
    cout << "| Quick View / Speaker / " << DeviceName << " |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Volume: " << Volume << "% |\n";
    cout << "| Playback: " << (IsPlaying ? "Playing" : "Stopped") << " |\n";
}

// This function adjusts the speaker's volume level, ensuring the volume is within the valid range.
void Speakers::AdjustVolume(int NewVolume)
{
    if (!Intermittent) // Ensure the speaker is powered ON.
    {
        cout << "| Error: Speaker / " << DeviceName << " / is OFF. Turn it ON to adjust the volume. |\n";
        return;
    }

    if (NewVolume < 0 || NewVolume > 100) // Validate the volume range.
    {
        cout << "| Error: Volume must be between 0 and 100. |\n";
        return;
    }

    Volume = NewVolume; // Update the volume.
    cout << "| Volume for / " << DeviceName << " / updated to " << Volume << "%. |\n";
}

// This function toggles the power state (ON/OFF) using the `Intermittent` field.
void Speakers::TogglePower()
{
    Intermittent = !Intermittent; // Toggle the power state.
    cout << "| Speaker / " << DeviceName << " / is now " << (Intermittent ? "ON" : "OFF") << ". |\n";

    if (!Intermittent && IsPlaying) // Stop playback when powered OFF.
    {
        IsPlaying = false;
        cout << "| Speaker / " << DeviceName << " / playback stopped as it is powered OFF. |\n";
    }
}

// This function saves the speaker's data to a file for persistence.
void Speakers::SaveToFile(ofstream& WriteDeviceFile) const
{
    if (!WriteDeviceFile.is_open()) // Ensure the file is open.
    {
        throw runtime_error("Error: File is not open for saving.");
    }

    WriteDeviceFile << "Device Type: Speaker\n";
    WriteDeviceFile << DeviceName << "\n";
    WriteDeviceFile << Volume << "\n";
    WriteDeviceFile << (IsPlaying ? 1 : 0) << "\n"; // Save playback state as 1 or 0.
    WriteDeviceFile << (Intermittent ? 1 : 0) << "\n"; // Save power state as 1 or 0.

    cout << "| Speaker device / " << DeviceName << " / data saved successfully. |\n";
}

// This function loads the speaker's data from a file.
void Speakers::LoadFromFile(ifstream& LoadDeviceFile)
{
    if (!LoadDeviceFile.is_open()) // Ensure the file is open.
    {
        throw runtime_error("Error: File is not open for loading.");
    }

    getline(LoadDeviceFile, DeviceName); // Read the device name.
    LoadDeviceFile >> Volume; // Read the volume level.

    int TempIsPlaying, TempIntermittent;
    LoadDeviceFile >> TempIsPlaying >> TempIntermittent;

    IsPlaying = (TempIsPlaying == 1); // Set playback state.
    Intermittent = (TempIntermittent == 1); // Set power state.

    // Skip to the next line.
    LoadDeviceFile.ignore(numeric_limits<streamsize>::max(), '\n');

   
}
