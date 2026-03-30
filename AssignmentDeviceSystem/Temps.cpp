#include "Temps.h"

// Constructor that initialises the temperature sensor with default thresholds and a starting temperature.
Temps::Temps(const string& Name)
    : SmartDevices(Name, false), CurrentTemperature(20), MaxTemperature(50), MinTemperature(-10), OnOROff(false)
{
    
}

// Destructor that ensures the temperature sensor is properly removed and its resources are freed.
Temps::~Temps()
{
    cout << "| Temperature sensor / " << DeviceName << " / has successfully been removed! |\n";
}

// This function retrieves and returns the name of the temperature sensor device.
string Temps::FindName() const
{
    return DeviceName;
}

// This function simulates a temperature reading by generating a random value and adding it to the history.
void Temps::OneClickAction()
{
    if (!OnOROff)
    {
        cout << "| Error: The temperature sensor is OFF. Turn it ON to perform this action. |\n";
        return;
    }

    CurrentTemperature = rand() % (MaxTemperature - MinTemperature + 1) + MinTemperature; // Generate a random temperature.
    TempReading(CurrentTemperature);

    cout << "| Temperature check / " << DeviceName << " |\n";
    cout << "| Current Temperature: " << CurrentTemperature << "°C |\n";

    if (CurrentTemperature > MaxTemperature)
    {
        cout << "| Warning: Temperature exceeds the maximum threshold! |\n";
    }
    else if (CurrentTemperature < MinTemperature)
    {
        cout << "| Warning: Temperature is below the minimum threshold! |\n";
    }
}

// This function provides a quick view of the current temperature and thresholds.
void Temps::QuickView()
{
    cout << "| Quick View / Temperature sensor / " << DeviceName << " |\n";
    cout << "| Power State: " << (OnOROff ? "ON" : "OFF") << " |\n";
    cout << "| Current Temperature: " << CurrentTemperature << "°C |\n";
    cout << "| Min Threshold: " << MinTemperature << "°C | Max Threshold: " << MaxTemperature << "°C |\n";
}

// This function displays detailed information about the temperature sensor, including its history.
void Temps::Display() const
{
    cout << "| Temperature sensor / " << DeviceName << " / Details |\n";
    cout << "| Power State: " << (OnOROff ? "ON" : "OFF") << " |\n";
    cout << "| Current Temperature: " << CurrentTemperature << "°C |\n";
    cout << "| Min Threshold: " << MinTemperature << "°C |\n";
    cout << "| Max Threshold: " << MaxTemperature << "°C |\n";

    cout << "| Temperature History: ";
    if (TemperatureHistory.empty())
    {
        cout << "No readings recorded. |\n";
    }
    else
    {
        for (const auto& Temp : TemperatureHistory)
        {
            cout << Temp << "°C ";
        }
        cout << "|\n";
    }
}

// This function toggles the power state (on/off) of the temperature sensor.
void Temps::TogglePowerState()
{
    OnOROff = !OnOROff;
    cout << "| Temperature sensor / " << DeviceName << " / is now " << (OnOROff ? "ON" : "OFF") << ". |\n";
}

// This function sets new minimum and maximum temperature thresholds for the device.
void Temps::SetTemp(int Min, int Max)
{
    try
    {
        if (Min >= Max)
        {
            throw invalid_argument("Error: Minimum temperature must be less than the maximum temperature.");
        }

        MinTemperature = Min;
        MaxTemperature = Max;

        cout << "| Temperature thresholds updated / Min: " << MinTemperature
            << "°C / Max: " << MaxTemperature << "°C |\n";
    }
    catch (const exception& e)
    {
        cerr << "| Exception: " << e.what() << " |\n";
    }
}

// This function records a temperature reading and appends it to the history.
void Temps::TempReading(int Temperature)
{
    TemperatureHistory.push_back(Temperature);
    cout << "| Temperature reading / " << Temperature << "°C / recorded successfully. |\n";
}

// This function displays the complete temperature history of the device.
void Temps::ViewTempHistory() const
{
    cout << "| Temperature history / " << DeviceName << " |\n";

    if (TemperatureHistory.empty())
    {
        cout << "| No temperature readings available. |\n";
    }
    else
    {
        for (const auto& Temp : TemperatureHistory)
        {
            cout << "| " << Temp << "°C |\n";
        }
    }
}

// This function saves the current state of the temperature sensor, including thresholds and history, to a file.
void Temps::SaveToFile(ofstream& WriteDeviceFile) const
{
    try
    {
        if (!WriteDeviceFile.is_open())
        {
            throw runtime_error("Error: File has failed to open for saving.");
        }

        WriteDeviceFile << "Device Type: Temp\n";
        WriteDeviceFile << DeviceName << "\n";
        WriteDeviceFile << OnOROff << "\n";
        WriteDeviceFile << CurrentTemperature << "\n";
        WriteDeviceFile << MinTemperature << "\n";
        WriteDeviceFile << MaxTemperature << "\n";

        WriteDeviceFile << TemperatureHistory.size() << "\n";
        for (const auto& Temp : TemperatureHistory)
        {
            WriteDeviceFile << Temp << " ";
        }
        WriteDeviceFile << "\n";

        cout << "| Success: Saving Temp / " << DeviceName << " |\n";
    }
    catch (const exception& e)
    {
        cerr << "| Exception: " << e.what() << " |\n";
    }
}

// This function loads the state of the temperature sensor, including thresholds and history, from a file.
void Temps::LoadFromFile(ifstream& LoadDeviceFile)
{
    try
    {
        if (!LoadDeviceFile.is_open())
        {
            throw runtime_error("Error: File has failed to open for loading.");
        }

        int HistorySize;

        getline(LoadDeviceFile, DeviceName);
        LoadDeviceFile >> OnOROff;
        LoadDeviceFile >> CurrentTemperature;
        LoadDeviceFile >> MinTemperature;
        LoadDeviceFile >> MaxTemperature;

        LoadDeviceFile >> HistorySize;
        TemperatureHistory.clear();
        for (int i = 0; i < HistorySize; ++i)
        {
            int Temp;
            LoadDeviceFile >> Temp;
            TemperatureHistory.push_back(Temp);
        }

        LoadDeviceFile.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    catch (const exception& e)
    {
        cerr << "| Exception: " << e.what() << " |\n";

        // Reset to defaults on error.
        MinTemperature = -10;
        MaxTemperature = 50;
        CurrentTemperature = 20;
        TemperatureHistory.clear();
    }
}
