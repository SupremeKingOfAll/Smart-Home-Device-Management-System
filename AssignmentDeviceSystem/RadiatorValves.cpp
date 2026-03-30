#include "RadiatorValves.h"

// Constructor to initialise the radiator valve with a name and default values.
RadiatorValves::RadiatorValves(const string& Name)
    : SmartDevices(Name, false), CurrentTemperature(20), Schedule("Not set")
{
    
}

// Destructor to clean up the radiator valve instance.
RadiatorValves::~RadiatorValves()
{
    cout << "| Radiator Valve / " << DeviceName << " / has successfully been removed! |\n";
}

// Retrieves and returns the name of the radiator valve device.
string RadiatorValves::FindName() const
{
    return DeviceName;
}

// Toggles the power state (ON/OFF) of the radiator valve.
void RadiatorValves::OneClickAction()
{
    system("cls");
    Intermittent = !Intermittent; // Toggle power state.
    cout << "| Radiator Valve / " << DeviceName << " / is now " << (Intermittent ? "ON" : "OFF") << " (via One-Click Action). |\n";
}

// Provides a quick view of the radiator valve's current state.
void RadiatorValves::QuickView()
{
    cout << "| Quick View / Radiator Valve / " << DeviceName << " |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Current Temperature: " << CurrentTemperature << "°C |\n";
    cout << "| Schedule: " << Schedule << " |\n";
}

// Displays detailed information about the radiator valve, including its current state and settings.
void RadiatorValves::Display() const
{
    cout << "| Radiator Valve / " << DeviceName << " / Details |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Current Temperature: " << CurrentTemperature << "°C |\n";
    cout << "| Schedule: " << Schedule << " |\n";
}

// Sets the current temperature for the radiator valve, with validation.
void RadiatorValves::SetCurrentTemp(int Temperature)
{
    if (Temperature < 0 || Temperature > 100) // Validate temperature range.
    {
        cout << "| Error: Temperature must be between 0 and 100°C. |\n";
        return;
    }
    CurrentTemperature = Temperature;
    cout << "| Current temperature for / " << DeviceName << " / set to " << CurrentTemperature << "°C. |\n";
}

// Sets the schedule for the radiator valve.
void RadiatorValves::SetSchedule()
{
    cout << "| Enter schedule time (e.g., HH:MM in 24-hour format): ";
    string UserSchedule;
    getline(cin, UserSchedule);

    if (UserSchedule.empty()) // Basic validation for empty input.
    {
        cout << "| Error: Schedule cannot be empty. |\n";
        return;
    }

    Schedule = UserSchedule;
    cout << "| Schedule for / " << DeviceName << " / set to " << Schedule << ". |\n";
}

// Toggles the intermittent state (power ON/OFF) without using OneClickAction.
void RadiatorValves::TogglePower()
{
    Intermittent = !Intermittent; // Toggle power state.
    cout << "| Radiator Valve / " << DeviceName << " / power state toggled to "
        << (Intermittent ? "ON" : "OFF") << " (via Menu). |\n";
}

// Saves the radiator valve's data to a file for persistence.
void RadiatorValves::SaveToFile(ofstream& WriteDeviceFile) const
{
    if (!WriteDeviceFile.is_open()) // Ensure the file is open.
    {
        throw runtime_error("Error: File is not open for saving.");
    }

    // Save device data.
    WriteDeviceFile << "Device Type: Radiator Valve\n";
    WriteDeviceFile << DeviceName << "\n";
    WriteDeviceFile << (Intermittent ? 1 : 0) << "\n"; // Save power state as 1 or 0.
    WriteDeviceFile << CurrentTemperature << "\n";
    WriteDeviceFile << (Schedule.empty() ? "Not set" : Schedule) << "\n";

    cout << "| Radiator Valve / " << DeviceName << " / data saved successfully. |\n";
}

// Loads the radiator valve's data from a file.
void RadiatorValves::LoadFromFile(ifstream& LoadDeviceFile)
{
    if (!LoadDeviceFile.is_open()) // Ensure the file is open.
    {
        throw runtime_error("Error: File is not open for loading.");
    }

    // Read and set the device name.
    getline(LoadDeviceFile, DeviceName);

    // Read and set the power state.
    int PowerState;
    LoadDeviceFile >> PowerState;
    Intermittent = (PowerState == 1);

    // Read and set the current temperature.
    LoadDeviceFile >> CurrentTemperature;
    LoadDeviceFile.ignore(numeric_limits<streamsize>::max(), '\n'); // Skip to the next line.

    // Read and set the schedule.
    getline(LoadDeviceFile, Schedule);

   
}
