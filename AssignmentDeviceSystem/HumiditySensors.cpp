#include "HumiditySensors.h"

// Constructor that initialises the humidity sensor with the given name and default thresholds.
HumiditySensors::HumiditySensors(const string& Name) : SmartDevices(Name, false), CurrentHumidity(50), MaxThreshold(80), MinThreshold(20)
{
  
}

// Destructor that ensures the humidity sensor is properly removed and resources are freed.
HumiditySensors::~HumiditySensors()
{
    cout << "| Humidity sensor / " << DeviceName << " / has been successfully removed. |\n";
}

// Function to return the name of the device.
string HumiditySensors::FindName() const
{
    return DeviceName;
}

// Function to toggle the power state of the device and simulate a humidity check.
void HumiditySensors::OneClickAction()
{
    system("cls");
    Intermittent = !Intermittent;
    cout << "| Humidity / " << DeviceName << " / is now " << (Intermittent ? "ON" : "OFF") << " |\n";
}

// Function to provide a quick view of the current humidity and thresholds.
void HumiditySensors::QuickView()
{
    cout << "| Quick View / Humidity Sensor / " << DeviceName << " |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Current Humidity: " << CurrentHumidity << "% |\n";
    cout << "| Min Threshold: " << MinThreshold << "% |\n";
    cout << "| Max Threshold: " << MaxThreshold << "% |\n";
}

// Function to display detailed information about the device, including historic data and thresholds.
void HumiditySensors::Display() const
{
    system("cls");
    cout << "| Humidity Sensor / " << DeviceName << " / Details |\n";
    cout << "| Power State: " << (Intermittent ? "ON" : "OFF") << " |\n";
    cout << "| Current Humidity: " << CurrentHumidity << "% |\n";
    cout << "| Min Threshold: " << MinThreshold << "% |\n";
    cout << "| Max Threshold: " << MaxThreshold << "% |\n";

    cout << "| Humidity History: ";
    if (HumidityReads.empty())
    {
        cout << "No readings recorded. |\n";
    }
    else
    {
        for (const auto& Reading : HumidityReads)
        {
            cout << Reading << "% ";
        }
        cout << "|\n";
    }
}

// Function to save the humidity sensor's data to a file.
void HumiditySensors::SaveToFile(ofstream& WriteDeviceFile) const
{
    try
    {
        if (!WriteDeviceFile.is_open())
        {
            throw runtime_error("Error: File is not open for saving.");
        }

        WriteDeviceFile << "Device Type: HumiditySensor\n";
        WriteDeviceFile << DeviceName << "\n";
        WriteDeviceFile << CurrentHumidity << "\n";
        WriteDeviceFile << MinThreshold << "\n";
        WriteDeviceFile << MaxThreshold << "\n";
        WriteDeviceFile << HumidityReads.size() << "\n";

        for (const auto& Reading : HumidityReads)
        {
            WriteDeviceFile << Reading << " ";
        }
        WriteDeviceFile << "\n";

        if (!HumidityReads.empty())
        {
            cout << "| Success: Saved Humidity Readings: ";
            for (const auto& Reading : HumidityReads)
            {
                cout << Reading << "% ";
            }
            cout << "|\n";
        }
        else
        {
            cout << "| Error: No historical readings to save. |\n";
        }
    }
    catch (const exception& e)
    {
        cerr << "| Exception: " << e.what() << " |\n";
    }
}

// Function to load the humidity sensor's data from a file.
void HumiditySensors::LoadFromFile(ifstream& LoadDeviceFile)
{
    try
    {
        if (!LoadDeviceFile.is_open())
        {
            throw runtime_error("Error: File is not open for loading.");
        }

        getline(LoadDeviceFile, DeviceName);

        bool IntermittentAvailable = false;
        string nextField;
        LoadDeviceFile >> nextField;

        if (nextField == "0" || nextField == "1")
        {
            Intermittent = stoi(nextField); // Validates the intermittent state.
            IntermittentAvailable = true;
        }
        else
        {
            CurrentHumidity = stoi(nextField);
        }

        if (!IntermittentAvailable)
        {
            LoadDeviceFile >> MinThreshold >> MaxThreshold;
        }
        else
        {
            LoadDeviceFile >> CurrentHumidity >> MinThreshold >> MaxThreshold;
        }

        int HistorySize;
        LoadDeviceFile >> HistorySize;

        HumidityReads.clear();
        for (int i = 0; i < HistorySize; ++i)
        {
            int Reading;
            LoadDeviceFile >> Reading;
            HumidityReads.push_back(Reading);
        }

        LoadDeviceFile.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    catch (const exception& e)
    {
        cerr << "| Exception: " << e.what() << " |\n";
    }
}


// Function to add a new humidity reading and manage the history size.
void HumiditySensors::AddHistoricReading(int Reading)
{
    HumidityReads.push_back(Reading);
    if (HumidityReads.size() > 10)
    {
        HumidityReads.erase(HumidityReads.begin());
    }
    cout << "| Humidity reading / " << Reading << "% / added successfully. |\n";
}

// Function to set new minimum and maximum thresholds for humidity.
void HumiditySensors::HumidityThresholds(int Min, int Max)
{
    try
    {
        if (Min >= Max)
        {
            throw invalid_argument("Error: Minimum threshold must be less than the maximum threshold.");
        }

        MinThreshold = Min;
        MaxThreshold = Max;

        cout << "| Humidity thresholds updated / Min: " << MinThreshold
            << "% / Max: " << MaxThreshold << "% |\n";
    }
    catch (const exception& e)
    {
        cerr << "| Exception: " << e.what() << " |\n";
    }
}

// Function to display the historical humidity readings.
void HumiditySensors::HumidityHistory() const
{
    cout << "| Humidity History / " << DeviceName << " |\n";
    if (HumidityReads.empty())
    {
        cout << "| No readings available. |\n";
    }
    else
    {
        for (const auto& Reading : HumidityReads)
        {
            cout << "| " << Reading << "% |\n";
        }
    }
}

// Function to check if the current humidity is within thresholds and return a warning if not.
string HumiditySensors::HumidityWarning() const
{
    if (CurrentHumidity < MinThreshold)
    {
        return "Humidity is below the minimum threshold.";
    }
    else if (CurrentHumidity > MaxThreshold)
    {
        return "Humidity exceeds the maximum threshold.";
    }
    return ""; // No warning.
}

// Function to set the minimum humidity threshold.
void HumiditySensors::SetMinThreshold(int NewMinThreshold)
{
    if (NewMinThreshold >= MaxThreshold)
    {
        cout << "| Error: Minimum threshold must be less than the maximum threshold. |\n";
        return;
    }
    MinThreshold = NewMinThreshold;
    cout << "| Minimum threshold for / " << DeviceName << " / updated to " << MinThreshold << "%. |\n";
}

// Function to set the maximum humidity threshold.
void HumiditySensors::SetMaxThreshold(int NewMaxThreshold)
{
    if (NewMaxThreshold <= MinThreshold)
    {
        cout << "| Error: Maximum threshold must be greater than the minimum threshold. |\n";
        return;
    }
    MaxThreshold = NewMaxThreshold;
    cout << "| Maximum threshold for / " << DeviceName << " / updated to " << MaxThreshold << "%. |\n";
}

// Function to get the minimum humidity threshold.
int HumiditySensors::GetMinThreshold() const
{
    return MinThreshold;
}

// Function to get the maximum humidity threshold.
int HumiditySensors::GetMaxThreshold() const
{
    return MaxThreshold;
}
