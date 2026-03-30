#include "Sockets.h"

// Constructor that initialises the socket device with its name, default intermittent state, sleep timer, and energy usage.
Sockets::Sockets(const string& Name)
    : SmartDevices(Name, false), SleepTimer(0), EnergyUsage(0), Schedule("Not set")
{
  
}

// Destructor that ensures the socket device is properly removed and its resources are freed.
Sockets::~Sockets()
{
    cout << "| Socket / " << DeviceName << " / has been successfully removed! |\n";
}

// This function retrieves and returns the name of the socket device.
string Sockets::FindName() const
{
    return DeviceName;
}

// This function toggles the power state (ON/OFF) of the socket device using the Intermittent property.
void Sockets::OneClickAction()
{
    system("cls");
    Intermittent = !Intermittent; // Toggle the intermittent state.
    cout << "| Socket / " << DeviceName << " / is now " << (Intermittent ? "ON" : "OFF") << " |\n";
}

// This function provides a quick summary of the socket device's current state and energy usage.
void Sockets::QuickView()
{
    cout << "| Quick View / Socket / " << DeviceName << " |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Sleep Timer: " << SleepTimer << " minutes |\n";
    cout << "| Energy Usage: " << EnergyUsage << " kWh |\n";
    cout << "| Schedule: " << Schedule << " |\n";
}

// This function displays detailed information about the socket device, including sleep timer and energy usage.
void Sockets::Display() const
{
    cout << "| Socket / " << DeviceName << " / Details |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Sleep Timer: " << SleepTimer << " minutes |\n";
    cout << "| Energy Usage: " << EnergyUsage << " kWh |\n";
    cout << "| Schedule: " << Schedule << " |\n";
}

// This function sets the sleep timer for the socket device.
void Sockets::SetSleepTimer(int Timer)
{
    if (Timer < 0)
    {
        cout << "| Error: Sleep timer cannot be negative. |\n";
        return;
    }

    SleepTimer = Timer;
    cout << "| Sleep Timer for / " << DeviceName << " / set to " << SleepTimer << " minutes. |\n";
}

// This function sets a schedule for the socket device.
void Sockets::SetSchedule(const string& NewSchedule)
{
    if (NewSchedule.empty() || NewSchedule.find(':') == string::npos || NewSchedule.length() != 5) // Basic validation.
    {
        cout << "| Error: Invalid schedule format. Use HH:MM. |\n";
        return;
    }

    Schedule = NewSchedule;
    cout << "| Schedule for / " << DeviceName << " / updated to: " << Schedule << ". |\n";
}

// This function adds energy usage in kWh to the socket device, with validation and maximum usage handling.
void Sockets::AddEnergyUsage(int Usage)
{
    if (Usage < 0)
    {
        cout << "| Error: Energy usage cannot be negative. |\n";
        return;
    }

    const int MaxEnergyUsage = 5000; // Define a maximum limit for energy usage.
    EnergyUsage += Usage;
    if (EnergyUsage > MaxEnergyUsage)
    {
        cout << "| Warning: Energy usage exceeded the maximum limit. Resetting to cap. |\n";
        EnergyUsage = MaxEnergyUsage;
    }

    cout << "| Energy usage for / " << DeviceName << " / updated to " << EnergyUsage << " kWh. |\n";
}

// This function saves the socket device's data to a file for persistence.
void Sockets::SaveToFile(ofstream& WriteDeviceFile) const
{
    if (!WriteDeviceFile.is_open()) // Check if the file is open.
    {
        throw runtime_error("Error: File is not open for saving.");
    }

    WriteDeviceFile << "Device Type: Socket\n";
    WriteDeviceFile << DeviceName << "\n";
    WriteDeviceFile << (Intermittent ? 1 : 0) << "\n"; // Save power state as 1 or 0.
    WriteDeviceFile << SleepTimer << "\n";
    WriteDeviceFile << EnergyUsage << "\n";
    WriteDeviceFile << Schedule << "\n"; // Save the schedule.

    cout << "| Socket / " << DeviceName << " / data saved successfully. |\n";
}

// This function loads the socket device's data from a file.
void Sockets::LoadFromFile(ifstream& LoadDeviceFile)
{
    if (!LoadDeviceFile.is_open()) // Check if the file is open.
    {
        throw runtime_error("Error: Loading file has failed to open.");
    }

    getline(LoadDeviceFile, DeviceName); // Read the device name.

    int TempIntermittent;
    LoadDeviceFile >> TempIntermittent;
    Intermittent = (TempIntermittent == 1); // Set power state.

    LoadDeviceFile >> SleepTimer;
    if (SleepTimer < 0)
    {
        cout << "| Warning: Invalid sleep timer loaded. Resetting to 0. |\n";
        SleepTimer = 0;
    }

    LoadDeviceFile >> EnergyUsage;
    if (EnergyUsage < 0)
    {
        cout << "| Warning: Invalid energy usage loaded. Resetting to 0. |\n";
        EnergyUsage = 0;
    }

    LoadDeviceFile.ignore(numeric_limits<streamsize>::max(), '\n'); // Skip to the next line.
    getline(LoadDeviceFile, Schedule); // Read the schedule.

}
