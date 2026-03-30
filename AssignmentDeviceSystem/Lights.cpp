#include "Lights.h"


using namespace std;

// This is the constructor that initialises the light with a name, intermittent state, brightness, and sleep timer.
Lights::Lights(const string& name, bool Intermittent, int Brightness, int SleepTimer)
    : SmartDevices(name, Intermittent), Brightness(Brightness), SleepTimer(SleepTimer)
{
    
}

// This is the destructor that cleans up resources used by the light.
Lights::~Lights()
{
    cout << "| Light device / " << DeviceName << " / has been successfully removed. |\n";
}

// This provides a quick overview of the light's current state.
void Lights::QuickView()
{
    cout << "| Quick View / Light / " << DeviceName << " |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Brightness: " << Brightness << "% |\n";
    cout << "| Sleep Timer: " << SleepTimer << " minutes |\n";
}

// This toggles the light's intermittent state, acting as the on/off state.
void Lights::OneClickAction()
{
    system("cls");
    Intermittent = !Intermittent;
    cout << "| Light / " << DeviceName << " / is now " << (Intermittent ? "ON" : "OFF") << " |\n";
}

// This displays detailed information about the light, including brightness and sleep timer.
void Lights::Display() const
{
    cout << "| Light / " << DeviceName << " / Details |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Brightness: " << Brightness << "% |\n";
    cout << "| Sleep Timer: " << SleepTimer << " minutes |\n";
}

// This retrieves and returns the light's name.
string Lights::FindName() const
{
    return DeviceName;
}

// This saves the light's data to a file.
void Lights::SaveToFile(ofstream& WriteDeviceFile) const
{
    if (!WriteDeviceFile.is_open())
    {
        throw runtime_error("Error: File is not open for saving.");
    }

    // Save device type and name.
    WriteDeviceFile << "Device Type: Light\n";
    WriteDeviceFile << DeviceName << "\n";

    // Save brightness, sleep timer, and intermittent state.
    WriteDeviceFile << Brightness << "\n";
    WriteDeviceFile << SleepTimer << "\n";
    WriteDeviceFile << Intermittent << "\n";
}

// This loads the light's data from a file.
void Lights::LoadFromFile(ifstream& LoadDeviceFile)
{
    if (!LoadDeviceFile.is_open())
    {
        throw runtime_error("Error: File is not open for loading.");
    }

    // Read the device name.
    getline(LoadDeviceFile, DeviceName);

    // Read numeric values for brightness, sleep timer, and intermittent state.
    LoadDeviceFile >> Brightness;
    LoadDeviceFile >> SleepTimer;
    LoadDeviceFile >> Intermittent;

    // Skip to the next line.
    LoadDeviceFile.ignore(numeric_limits<streamsize>::max(), '\n');

   
}

// This allows the user to change the brightness level of the light.
void Lights::ChangeBrightness(int NewBrightness)
{
    if (NewBrightness < 0 || NewBrightness > 100)
    {
        cout << "| Error: Brightness must be between 0 and 100. |\n";
        return;
    }
    Brightness = NewBrightness;
    cout << "| Brightness for / " << DeviceName << " / updated to " << Brightness << "%. |\n";
}

// This allows the user to set a new sleep timer for the light.
void Lights::ChangeSleepTimer(int NewSleepTimer)
{
    if (NewSleepTimer < 0)
    {
        cout << "| Error: Sleep timer must be non-negative. |\n";
        return;
    }
    SleepTimer = NewSleepTimer;
    cout << "| Sleep timer for / " << DeviceName << " / updated to " << SleepTimer << " minutes. |\n";
}


