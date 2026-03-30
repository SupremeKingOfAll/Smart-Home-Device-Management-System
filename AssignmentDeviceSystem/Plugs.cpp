#include "Plugs.h"

// Constructor that initialises the plug device with its name and default values.
Plugs::Plugs(const string& Name) : SmartDevices(Name, false), SleepTimer(0)
{
  
}

// Destructor that ensures the plug device is properly removed and resources are freed.
Plugs::~Plugs()
{
    cout << "| Plug / " << DeviceName << " / has successfully been removed! |\n";
}

// This returns the name of the plug device.
string Plugs::FindName() const
{
    return DeviceName;
}

// This toggles the power state of the plug using OneClickAction.
void Plugs::OneClickAction()
{
    Intermittent = !Intermittent;
    cout << "| Plug / " << DeviceName << " / is now " << (Intermittent ? "ON" : "OFF") << " |\n";
}

// This displays a quick summary of the plug device's current state.
void Plugs::QuickView()
{
    cout << "| Quick View / Plug / " << DeviceName << " |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Sleep Timer: " << SleepTimer << " minutes |\n";
    cout << "| Schedule: " << (Schedule.empty() ? "Not Set" : Schedule) << " |\n";

    if (EnergyUsageHistory.empty())
    {
        cout << "| Energy Usage History: No data available |\n";
    }
    else
    {
        cout << "| Latest Energy Usage: " << EnergyUsageHistory.back() << " kWh |\n";
    }
}

// This shows detailed information about the plug device, including its power state, sleep timer, and energy usage history.
void Plugs::Display() const
{
    cout << "| Plug / " << DeviceName << " / Details |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Sleep Timer: " << SleepTimer << " minutes |\n";
    cout << "| Schedule: " << (Schedule.empty() ? "Not Set" : Schedule) << " |\n";

    cout << "| Energy Usage History: ";
    if (EnergyUsageHistory.empty())
    {
        cout << "No data available |\n";
    }
    else
    {
        for (size_t i = 0; i < EnergyUsageHistory.size(); ++i)
        {
            cout << "\n| Entry " << i + 1 << ": " << EnergyUsageHistory[i] << " kWh |";
        }
        cout << "\n";
    }
}

// This sets the sleep timer for the plug in minutes.
void Plugs::SetSleepTimer(int Timer)
{
    SleepTimer = Timer;
    cout << "| Sleep Timer for / " << DeviceName << " / set to " << SleepTimer << " minutes. |\n";
}

// This sets a simple schedule for the plug.
void Plugs::SetSchedule(const string& NewSchedule)
{
    Schedule = NewSchedule;
    cout << "| Schedule for / " << DeviceName << " / updated to: " << Schedule << ". |\n";
}

// This function adds an energy usage reading to the history.
void Plugs::AddEnergyUsage(int Usage)
{
    if (Usage < 0)
    {
        cout << "| Error: Energy usage cannot be negative. |\n";
        return;
    }

    EnergyUsageHistory.push_back(Usage);
    cout << "| Energy usage of " << Usage << " kWh added for / " << DeviceName << " /. |\n";
}

// This displays the plug's historic energy usage readings.
void Plugs::ViewEnergyHistory() const
{
    cout << "| Energy Usage History for / " << DeviceName << " / |\n";
    if (EnergyUsageHistory.empty())
    {
        cout << "| No energy usage history available. |\n";
        return;
    }

    for (size_t i = 0; i < EnergyUsageHistory.size(); ++i)
    {
        cout << "| Entry " << i + 1 << ": " << EnergyUsageHistory[i] << " kWh |\n";
    }
}

// This saves the plug's data to a file.
void Plugs::SaveToFile(ofstream& WriteDeviceFile) const
{
    if (!WriteDeviceFile.is_open())
    {
        throw runtime_error("Error: File is not open for saving.");
    }

    WriteDeviceFile << "Device Type: Plug\n";
    WriteDeviceFile << DeviceName << "\n";
    WriteDeviceFile << Intermittent << "\n";
    WriteDeviceFile << SleepTimer << "\n";
    WriteDeviceFile << Schedule << "\n";

    cout << "| Plug / " << DeviceName << " / data saved successfully. |\n";
}

// This loads the plug's data from a file.
void Plugs::LoadFromFile(ifstream& LoadDeviceFile)
{
    if (!LoadDeviceFile.is_open())
    {
        throw runtime_error("Error: File is not open for loading.");
    }

    string tempDeviceName;
    int tempIntermittent, tempSleepTimer;

    // Read the plug data fields.
    getline(LoadDeviceFile, tempDeviceName);
    LoadDeviceFile >> tempIntermittent >> tempSleepTimer;
    LoadDeviceFile.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(LoadDeviceFile, Schedule);

    // Assign the loaded values to the plug's attributes.
    DeviceName = tempDeviceName;
    Intermittent = tempIntermittent;
    SleepTimer = tempSleepTimer;

    
}
