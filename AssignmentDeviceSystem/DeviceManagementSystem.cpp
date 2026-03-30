#include "DeviceManagementSystem.h"
#include "Lights.h"
#include "Plugs.h"
#include "HumiditySensors.h"
#include "Sockets.h"
#include "Temps.h"
#include "Speakers.h"
#include "RadiatorValves.h"




// This cleans up all dynamically allocated devices in the list to avoid memory leaks.
DeviceManagementSystem::~DeviceManagementSystem()
{
    // This iterates through the list of devices.
    for (auto& DevicePointer : DeviceList)
    {
        delete DevicePointer; // This frees each device.
        DevicePointer = nullptr; // This prevents dangling pointers.
    }
    DeviceList.clear(); // This clears the vector to remove all elements.
    cout << "| All devices have been cleaned up. |\n"; // This confirms the cleanup process.
}


//This will clear the console in case of there is an overflow of data.
void DeviceManagementSystem::ClearConsole()
{
    system("cls");
}


// This adds a new device to the system based on user input for name and type.
void DeviceManagementSystem::AddDevices()
{
    system("cls"); // This clears the console screen for better visibility.
    string DeviceName, DeviceType; // This declares variables for device name and type.

    // This prompts the user to input a device name.
    cout << "| Enter Device Name: ";
    getline(cin, DeviceName); // This reads the device name from user input.

    if (DeviceName.empty())
    {
        cout << "| Error: Device name cannot be empty. |\n"; // This outputs an error if the name is empty.
        return; // This exits the function if no name is provided.
    }

    if (!IfNameIsUnique(DeviceName))
    {
        // This outputs an error if the device name is not unique.
        cout << "| Error: Device name / " << DeviceName << " / already exists! |\n";
        return; // This exits the function if the name is not unique.
    }

    // This prompts the user to input a device type.
    cout << "| Enter Device Type (Light, Plugs, HumiditySensor, Socket, Temps, Speakers, RadiatorValve): ";
    getline(cin, DeviceType); // This reads the device type from user input.

    if (DeviceType.empty())
    {
        cout << "| Error: Device type cannot be empty. |\n"; // This outputs an error if the type is empty.
        return; // This exits the function if no type is provided.
    }

    // This declares a pointer for the new device and initialises it as nullptr.
    SmartDevices* NewDevice = nullptr;

    // This dynamically allocates memory for a new device based on the provided type.
    if (DeviceType == "Light")
    {
        NewDevice = new Lights(DeviceName);
    }
    else if (DeviceType == "Plugs")
    {
        NewDevice = new Plugs(DeviceName);
    }
    else if (DeviceType == "HumiditySensor")
    {
        NewDevice = new HumiditySensors(DeviceName);
    }
    else if (DeviceType == "Socket")
    {
        NewDevice = new Sockets(DeviceName);
    }
    else if (DeviceType == "Temps")
    {
        NewDevice = new Temps(DeviceName);
    }
    else if (DeviceType == "Speakers")
    {
        NewDevice = new Speakers(DeviceName);
    }
    else if (DeviceType == "RadiatorValve")
    {
        NewDevice = new RadiatorValves(DeviceName);
    }
    else
    {
        cout << "| Error: Unknown device type. |\n"; // This outputs an error if the type is invalid.
        return; // This exits the function if the type is invalid.
    }

    // This checks if the device was successfully created and adds it to the list.
    if (NewDevice != nullptr)
    {
        DeviceList.push_back(NewDevice); // This adds the new device to the device list.
        cout << "| Device / " << DeviceName << " / successfully added. |\n"; // This confirms the addition.
    }

    SaveFile("DeviceData.txt"); // This saves the updated device list to a file.
}


// This removes a device based on the user-provided name.
void DeviceManagementSystem::RemoveDevices()
{
    // This checks if the device list is empty and outputs an error if true.
    if (DeviceList.empty())
    {
        cout << "| Error: No devices to remove. |\n";
        return;
    }

    string DeviceName; // This declares a variable to hold the name of the device to remove.
    cout << "| Enter the name of the device to remove: ";
    getline(cin, DeviceName); // This reads the device name from user input.

    bool DeviceFound = false; // This tracks whether the device was found.

    // This iterates through the device list to find the specified device.
    for (auto it = DeviceList.begin(); it != DeviceList.end(); ++it)
    {
        if ((*it)->FindName() == DeviceName)
        {
            delete (*it);             // This frees the memory allocated for the device.
            DeviceList.erase(it);     // This removes the device from the list.
            DeviceFound = true;       // This sets the flag to true as the device was found.
            cout << "| Device / " << DeviceName << " / successfully removed. |\n"; // This confirms the removal.
            break;
        }
    }

    if (!DeviceFound)
    {
        cout << "| Error: Device / " << DeviceName << " / not found. |\n"; // This outputs an error if the device was not found.
    }

    SaveFile("DeviceData.txt"); // This saves the updated device list to the file.
}

// This displays all devices currently stored in the system.
void DeviceManagementSystem::DisplayDevices()
{
    // This checks if the device list is empty and outputs an error if true.
    if (DeviceList.empty())
    {
        system("cls"); // This clears the console screen.
        cout << "| Error: No devices available to display. |\n";
        return;
    }

    system("cls"); // This clears the console screen.
    cout << "| Device List |\n";

    // This iterates through all devices and calls their `QuickView` method.
    for (const auto& CurrentDevice : DeviceList)
    {
        CurrentDevice->QuickView(); // This displays the details of each device.
        cout << "\n"; // This adds a blank line for spacing between devices.
    }
}

// This performs a one-click action on a specified device.
void DeviceManagementSystem::OneClickAction()
{
    string DeviceName; // This declares a variable for the device name.
    cout << "| Enter the device name to perform its one-click action: ";
    getline(cin, DeviceName); // This reads the device name from user input.

    // This searches for the specified device in the list.
    for (const auto& Device : DeviceList)
    {
        if (Device->FindName() == DeviceName)
        {
            Device->OneClickAction(); // This performs the device's one-click action.
            return;
        }
    }

    system("cls"); // This clears the console screen.
    cout << "| Error: Device / " << DeviceName << " / not found. |\n"; // This outputs an error if the device was not found.
}

// This sorts devices alphabetically by their user-defined names (case-insensitive).
void DeviceManagementSystem::SortByName()
{
    // This checks if the device list is empty and outputs an error if true.
    if (DeviceList.empty())
    {
        system("cls"); // This clears the console screen.
        cout << "| Error: No devices available to sort by name. |\n";
        return;
    }

    // This sorts the devices alphabetically using a lambda function for case-insensitive comparison.
    sort(DeviceList.begin(), DeviceList.end(), [](const SmartDevices* LeftDevice, const SmartDevices* RightDevice)
        {
            string LeftName = LeftDevice->FindName(); // This retrieves the name of the left device.
            string RightName = RightDevice->FindName(); // This retrieves the name of the right device.

            // This converts both names to lowercase for case-insensitive comparison.
            transform(LeftName.begin(), LeftName.end(), LeftName.begin(), ::tolower);
            transform(RightName.begin(), RightName.end(), RightName.begin(), ::tolower);

            return LeftName < RightName; // This returns true if the left name is less than the right name.
        });

    system("cls"); // This clears the console screen.
    cout << "| Devices successfully sorted by user-defined name. |\n"; // This confirms the sorting.
}

// This sorts devices based on their type (class name).
void DeviceManagementSystem::SortByDeviceType()
{
    // This checks if the device list is empty and outputs an error if true.
    if (DeviceList.empty())
    {
        system("cls"); // This clears the console screen.
        cout << "| Error: No devices available to sort by type. |\n";
        return;
    }

    string PreferredType; // This declares a variable to hold the preferred device type.
    cout << "| Enter the preferred device type to list first (Light, Plugs, HumiditySensor, Socket, Temps, Speakers, RadiatorValve): ";
    getline(cin, PreferredType); // This reads the preferred type from user input.

    // This sorts the device list based on the user preference.
    sort(DeviceList.begin(), DeviceList.end(), [&PreferredType](const SmartDevices* LeftDevice, const SmartDevices* RightDevice)
        {
            string LeftType = typeid(*LeftDevice).name(); // This retrieves the type of the left device.
            string RightType = typeid(*RightDevice).name(); // This retrieves the type of the right device.

            // This checks if the left and right devices match the preferred type.
            bool LeftIsPreferred = (LeftType.find(PreferredType) != string::npos);
            bool RightIsPreferred = (RightType.find(PreferredType) != string::npos);

            // This prioritises the preferred type if one matches and the other does not.
            if (LeftIsPreferred && !RightIsPreferred)
            {
                return true;
            }
            if (!LeftIsPreferred && RightIsPreferred)
            {
                return false;
            }

            return LeftDevice->FindName() < RightDevice->FindName(); // This sorts alphabetically by name if both are the same or neither matches.
        });

    system("cls"); // This clears the console screen.
    cout << "| Devices successfully sorted by type and name. |\n"; // This confirms the sorting.
}

// This saves all devices to a file.
void DeviceManagementSystem::SaveFile(const string& FileName)
{
    ofstream OutputFile(FileName); // This creates an output file stream.

    // This checks if the file could not be opened and outputs an error if true.
    if (!OutputFile)
    {
        system("cls"); // This clears the console screen.
        cout << "| Error: Could not open file / " << FileName << " / for saving. |\n";
        return;
    }

    // This iterates through all devices and saves them to the file.
    for (const auto& CurrentDevice : DeviceList)
    {
        
        CurrentDevice->SaveToFile(OutputFile); // This calls the device's `SaveToFile` method.
    }

    OutputFile.close(); // This closes the output file.
    cout << "| Success: Device successfully saved to / " << FileName << " /. |\n"; // This confirms the save process.
}

// This loads devices from a file into the system.
void DeviceManagementSystem::LoadFile()
{
    ifstream InFile("DeviceData.txt"); // This creates an input file stream.

    // This checks if the file could not be opened and outputs an error if true.
    if (!InFile.is_open())
    {
        cout << "| Error: Could not open file for loading. Initialising empty device list. |\n"; // This initialises an empty list if the file could not be opened.
        return;
    }

    string DeviceType; // This declares a variable to hold the device type.
    while (getline(InFile, DeviceType)) // This reads each line in the file as a device type.
    {
        SmartDevices* NewDevice = nullptr; // This initialises a new device pointer to null.

   

        if (DeviceType == "Device Type: Light")
        {
           
            NewDevice = new Lights("");
        }
        else if (DeviceType == "Device Type: Plug")
        {
          
            NewDevice = new Plugs("");
        }
        else if (DeviceType == "Device Type: Socket")
        {
           
            NewDevice = new Sockets("");
        }
        else if (DeviceType == "Device Type: Temp")
        {
           
            NewDevice = new Temps("");
        }
        else if (DeviceType == "Device Type: HumiditySensor")
        {
            
            NewDevice = new HumiditySensors("");
        }
        else if (DeviceType == "Device Type: Speaker")
        {
          
            NewDevice = new Speakers("");
        }
        else if (DeviceType == "Device Type: Radiator Valve")
        {
           
            NewDevice = new RadiatorValves("");
        }
        else
        {
          
            continue; // This skips to the next device in the file.
        }

        if (NewDevice)
        {
            NewDevice->LoadFromFile(InFile); // This loads data into the object.
            DeviceList.push_back(NewDevice); // This adds the object to the list.
            
        }
    }

    InFile.close(); // This closes the input file.
  
}









//This function displays detailed information about a specific device by searching the list and calling its overridden Display() Function.
void DeviceManagementSystem::ViewDeviceDetails()
{
    if (DeviceList.empty())
    {
        system("cls");
        cout << "| Error: No devices available to view details. |\n";
        return;
    }

    string DeviceName;
    cout << "| Enter the name of the device to view details: ";
    getline(cin, DeviceName);

    bool DeviceFound = false;

    for (const auto& Device : DeviceList)
    {
        if (Device->FindName() == DeviceName)
        {
            system("cls");
            Device->Display(); // Calls the device's specific `Display` method.
            DeviceFound = true;
            break;
        }
    }

    if (!DeviceFound)
    {
        system("cls");
        cout << "| Error: Device / " << DeviceName << " / not found. |\n";
    }
}


void DeviceManagementSystem::AdjustDeviceSettings()
{
    if (DeviceList.empty())
    {
        cout << "| Error: No devices available to adjust settings. |\n";
        return;
    }

    string DeviceName;
    cout << "| Enter the name of the device to adjust settings: ";
    getline(cin, DeviceName);

    bool DeviceFound = false;

    for (const auto& Device : DeviceList)
    {
        if (Device->FindName() == DeviceName)
        {
            // Checks if the device is a Socket.
            if (Sockets* SocketDevice = dynamic_cast<Sockets*>(Device))
            {
                system("cls");
                cout << "| Adjusting Settings for Socket: " << SocketDevice->FindName() << " |\n";

                bool Adjusting = true;
                while (Adjusting)
                {
                    cout << "\n==========================================\n";
                    cout << "| 1: Toggle Power State                  |\n";
                    cout << "| 2: Set Sleep Timer                     |\n";
                    cout << "| 3: Set Schedule                        |\n";
                    cout << "| 4: Add Energy Usage                    |\n";
                    cout << "| 5: View Current Settings               |\n";
                    cout << "| 6: Exit Settings Adjustment            |\n";
                    cout << "==========================================\n";

                    cout << "| Enter your choice: ";
                    string UserChoice;
                    getline(cin, UserChoice);

                    int MenuOption = 0;
                    try
                    {
                        MenuOption = stoi(UserChoice);
                    }
                    catch (...)
                    {
                        cout << "| Error: Invalid input. Please enter a valid option. |\n";
                        continue;
                    }

                    switch (MenuOption)
                    {
                    case 1:
                        SocketDevice->OneClickAction();
                        break;
                    case 2:
                    {
                        cout << "| Enter Sleep Timer (in minutes): ";
                        string TimerInput;
                        getline(cin, TimerInput);
                        try
                        {
                            int Timer = stoi(TimerInput);
                            SocketDevice->SetSleepTimer(Timer);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid number. |\n";
                        }
                        break;
                    }
                    case 3:
                    {
                        cout << "| Enter new schedule: ";
                        string NewSchedule;
                        getline(cin, NewSchedule);
                        SocketDevice->SetSchedule(NewSchedule);
                        break;
                    }
                    case 4:
                    {
                        cout << "| Enter energy usage to add (in kWh): ";
                        string EnergyInput;
                        getline(cin, EnergyInput);
                        try
                        {
                            int Energy = stoi(EnergyInput);
                            SocketDevice->AddEnergyUsage(Energy);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid number. |\n";
                        }
                        break;
                    }
                    case 5:
                        SocketDevice->QuickView();
                        break;
                    case 6:
                        Adjusting = false;
                        break;
                    default:
                        cout << "| Error: Invalid choice. Please try again. |\n";
                        break;
                    }
                }
                DeviceFound = true;
                break;
            }
            // Checks if the device is a Light.
            else if (Lights* LightDevice = dynamic_cast<Lights*>(Device))
            {
                system("cls");
                cout << "| Adjusting Settings for Light: " << LightDevice->FindName() << " |\n";

                bool Adjusting = true;
                while (Adjusting)
                {
                    cout << "\n==========================================\n";
                    cout << "| 1: Toggle Power State                  |\n";
                    cout << "| 2: Adjust Brightness                   |\n";
                    cout << "| 3: Set Sleep Timer                     |\n";
                    cout << "| 4: View Current Settings               |\n";
                    cout << "| 5: Exit Settings Adjustment            |\n";
                    cout << "==========================================\n";

                    cout << "| Enter your choice: ";
                    string UserChoice;
                    getline(cin, UserChoice);

                    int MenuOption = 0;
                    try
                    {
                        MenuOption = stoi(UserChoice);
                    }
                    catch (...)
                    {
                        cout << "| Error: Invalid input. Please enter a valid option. |\n";
                        continue;
                    }

                    switch (MenuOption)
                    {
                    case 1:
                        // Toggle power state.
                        LightDevice->OneClickAction();
                        break;

                    case 2:
                    {
                        // Adjusts brightness..
                        cout << "| Enter brightness level (0-100): ";
                        string BrightnessInput;
                        getline(cin, BrightnessInput);
                        try
                        {
                            int Brightness = stoi(BrightnessInput);
                            LightDevice->ChangeBrightness(Brightness);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a number between 0 and 100. |\n";
                        }
                        break;
                    }

                    case 3:
                    {
                        // Sets a sleep timer.
                        cout << "| Enter sleep timer in minutes: ";
                        string SleepTimerInput;
                        getline(cin, SleepTimerInput);
                        try
                        {
                            int SleepTimer = stoi(SleepTimerInput);
                            LightDevice->ChangeSleepTimer(SleepTimer);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid number. |\n";
                        }
                        break;
                    }

                    case 4:
                        // View scurrent settings.
                        LightDevice->Display();
                        break;

                    case 5:
                        // Exits adjustment.
                        Adjusting = false;
                        break;

                    default:
                        cout << "| Error: Invalid choice. Please try again. |\n";
                        break;
                    }
                }
                DeviceFound = true;
                break;
            }
            // Check if the device is a Radiator Valve.
            else if (RadiatorValves* ValveDevice = dynamic_cast<RadiatorValves*>(Device))
            {
                system("cls");
                cout << "| Adjusting Settings for Radiator Valve: " << ValveDevice->FindName() << " |\n";

                bool Adjusting = true;
                while (Adjusting)
                {
                    cout << "\n==========================================\n";
                    cout << "| 1: Toggle Power State                  |\n";
                    cout << "| 2: Set Current Temperature             |\n";
                    cout << "| 3: Set Schedule                        |\n";
                    cout << "| 4: View Current Settings               |\n";
                    cout << "| 5: Exit Settings Adjustment            |\n";
                    cout << "==========================================\n";

                    cout << "| Enter your choice: ";
                    string UserChoice;
                    getline(cin, UserChoice);

                    int MenuOption = 0;
                    try
                    {
                        MenuOption = stoi(UserChoice);
                    }
                    catch (...)
                    {
                        cout << "| Error: Invalid input. Please enter a valid option. |\n";
                        continue;
                    }

                    switch (MenuOption)
                    {
                    case 1:
                        // Toggles power state.
                        ValveDevice->OneClickAction();
                        break;

                    case 2:
                    {
                        // Sets current temperature.
                        cout << "| Enter the desired temperature (0-100°C): ";
                        string TempInput;
                        getline(cin, TempInput);
                        try
                        {
                            int Temperature = stoi(TempInput);
                            ValveDevice->SetCurrentTemp(Temperature);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid number between 0 and 100. |\n";
                        }
                        break;
                    }

                    case 3:
                        // Sets schedule.
                        ValveDevice->SetSchedule();
                        break;

                    case 4:
                        // View current settings.
                        ValveDevice->Display();
                        break;

                    case 5:
                        // Exit adjustments.
                        Adjusting = false;
                        break;

                    default:
                        cout << "| Error: Invalid choice. Please try again. |\n";
                        break;
                    }
                }
                DeviceFound = true;
                break;
            }
            // Checks if the device is a Plug.
            else if (Plugs* PlugDevice = dynamic_cast<Plugs*>(Device))
            {
                system("cls");
                cout << "| Adjusting Settings for Plug: " << PlugDevice->FindName() << " |\n";

                bool Adjusting = true;
                while (Adjusting)
                {
                    cout << "\n==========================================\n";
                    cout << "| 1: Toggle Power State                  |\n";
                    cout << "| 2: Set Sleep Timer                     |\n";
                    cout << "| 3: Set Schedule                        |\n";
                    cout << "| 4: Add Energy Usage                    |\n";
                    cout << "| 5: View Energy Usage History           |\n";
                    cout << "| 6: View Current Settings               |\n";
                    cout << "| 7: Exit Settings Adjustment            |\n";
                    cout << "==========================================\n";

                    cout << "| Enter your choice: ";
                    string UserChoice;
                    getline(cin, UserChoice);

                    int MenuOption = 0;
                    try
                    {
                        MenuOption = stoi(UserChoice);
                    }
                    catch (...)
                    {
                        cout << "| Error: Invalid input. Please enter a valid option. |\n";
                        continue;
                    }

                    switch (MenuOption)
                    {
                    case 1:
                        // Toggles power state.
                        PlugDevice->OneClickAction();
                        break;

                    case 2:
                    {
                        // Sets sleep timer.
                        cout << "| Enter Sleep Timer (in minutes): ";
                        string TimerInput;
                        getline(cin, TimerInput);
                        try
                        {
                            int Timer = stoi(TimerInput);
                            PlugDevice->SetSleepTimer(Timer);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid number. |\n";
                        }
                        break;
                    }

                    case 3:
                    {
                        // Sets schedule.
                        cout << "| Enter new schedule (e.g., HH:MM): ";
                        string ScheduleInput;
                        getline(cin, ScheduleInput);
                        PlugDevice->SetSchedule(ScheduleInput);
                        break;
                    }

                    case 4:
                    {
                        // Adds energy usage.
                        cout << "| Enter energy usage to add (in kWh): ";
                        string EnergyInput;
                        getline(cin, EnergyInput);
                        try
                        {
                            int Usage = stoi(EnergyInput);
                            PlugDevice->AddEnergyUsage(Usage);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid number. |\n";
                        }
                        break;
                    }

                    case 5:
                        // Views energy usage history.
                        PlugDevice->ViewEnergyHistory();
                        break;

                    case 6:
                        // Views current settings.
                        PlugDevice->Display();
                        break;

                    case 7:
                        // Exits adjustment.
                        Adjusting = false;
                        break;

                    default:
                        cout << "| Error: Invalid choice. Please try again. |\n";
                        break;
                    }
                }
                DeviceFound = true;
                break;
            }
            // Checks if the device is a Humidity Sensor.
            else if (HumiditySensors* HumidityDevice = dynamic_cast<HumiditySensors*>(Device))
            {
                system("cls");
                cout << "| Adjusting Settings for Humidity Sensor: " << HumidityDevice->FindName() << " |\n";

                bool Adjusting = true;
                while (Adjusting)
                {
                    cout << "\n==========================================\n";
                    cout << "| 1: Toggle Power State                  |\n";
                    cout << "| 2: Add Historic Humidity Reading       |\n";
                    cout << "| 3: Set Humidity Thresholds             |\n";
                    cout << "| 4: View Humidity History               |\n";
                    cout << "| 5: View Current Settings               |\n";
                    cout << "| 6: Exit Settings Adjustment            |\n";
                    cout << "==========================================\n";

                    cout << "| Enter your choice: ";
                    string UserChoice;
                    getline(cin, UserChoice);

                    int MenuOption = 0;
                    try
                    {
                        MenuOption = stoi(UserChoice);
                    }
                    catch (...)
                    {
                        cout << "| Error: Invalid input. Please enter a valid option. |\n";
                        continue;
                    }

                    switch (MenuOption)
                    {
                    case 1:
                        // Toggles power states.
                        HumidityDevice->OneClickAction();
                        break;

                    case 2:
                    {
                        // Adds historic humidity reading.
                        cout << "| Enter humidity reading (in %): ";
                        string ReadingInput;
                        getline(cin, ReadingInput);
                        try
                        {
                            int Reading = stoi(ReadingInput);
                            HumidityDevice->AddHistoricReading(Reading);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid percentage. |\n";
                        }
                        break;
                    }

                    case 3:
                    {
                        // Sets humidity thresholds.
                        cout << "| Enter minimum threshold (in %): ";
                        string MinThresholdInput;
                        getline(cin, MinThresholdInput);
                        cout << "| Enter maximum threshold (in %): ";
                        string MaxThresholdInput;
                        getline(cin, MaxThresholdInput);

                        try
                        {
                            int MinThreshold = stoi(MinThresholdInput);
                            int MaxThreshold = stoi(MaxThresholdInput);
                            HumidityDevice->HumidityThresholds(MinThreshold, MaxThreshold);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter valid percentages. |\n";
                        }
                        break;
                    }

                    case 4:
                        // Views humidity history.
                        HumidityDevice->HumidityHistory();
                        break;

                    case 5:
                        // Views current settings.
                        HumidityDevice->Display();
                        break;

                    case 6:
                        // Exit adjustments.
                        Adjusting = false;
                        break;

                    default:
                        cout << "| Error: Invalid choice. Please try again. |\n";
                        break;
                    }
                }
                DeviceFound = true;
                break;
            }
            // Checks if the device is a Temp Sensor.
            else if (Temps* TempDevice = dynamic_cast<Temps*>(Device))
            {
                system("cls");
                cout << "| Adjusting Settings for Temperature Sensor: " << TempDevice->FindName() << " |\n";

                bool Adjusting = true;
                while (Adjusting)
                {
                    cout << "\n==========================================\n";
                    cout << "| 1: Toggle Power State                  |\n";
                    cout << "| 2: Set Temperature Thresholds          |\n";
                    cout << "| 3: Add Temperature Reading             |\n";
                    cout << "| 4: View Temperature History            |\n";
                    cout << "| 5: View Current Settings               |\n";
                    cout << "| 6: Exit Settings Adjustment            |\n";
                    cout << "==========================================\n";

                    cout << "| Enter your choice: ";
                    string UserChoice;
                    getline(cin, UserChoice);

                    int MenuOption = 0;
                    try
                    {
                        MenuOption = stoi(UserChoice);
                    }
                    catch (...)
                    {
                        cout << "| Error: Invalid input. Please enter a valid option. |\n";
                        continue;
                    }

                    switch (MenuOption)
                    {
                    case 1:
                        // Toggles power state.
                        TempDevice->TogglePowerState();
                        break;

                    case 2:
                    {
                        // Sets temperature thresholds.
                        cout << "| Enter minimum temperature threshold (in °C): ";
                        string MinTempInput;
                        getline(cin, MinTempInput);
                        cout << "| Enter maximum temperature threshold (in °C): ";
                        string MaxTempInput;
                        getline(cin, MaxTempInput);

                        try
                        {
                            int MinTemp = stoi(MinTempInput);
                            int MaxTemp = stoi(MaxTempInput);
                            TempDevice->SetTemp(MinTemp, MaxTemp);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter valid temperatures. |\n";
                        }
                        break;
                    }

                    case 3:
                    {
                        // Adds temperature reading.
                        cout << "| Enter a temperature reading (in °C): ";
                        string TempInput;
                        getline(cin, TempInput);
                        try
                        {
                            int Temp = stoi(TempInput);
                            TempDevice->TempReading(Temp);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid temperature. |\n";
                        }
                        break;
                    }

                    case 4:
                        // Views temperature history.
                        TempDevice->ViewTempHistory();
                        break;

                    case 5:
                        // Views current settings.
                        TempDevice->Display();
                        break;

                    case 6:
                        // Exits adjustment.
                        Adjusting = false;
                        break;

                    default:
                        cout << "| Error: Invalid choice. Please try again. |\n";
                        break;
                    }
                }
                DeviceFound = true;
                break;
            }
            // Checks if the device is a Speaker.
            else if (Speakers* SpeakerDevice = dynamic_cast<Speakers*>(Device))
            {
                system("cls");
                cout << "| Adjusting Settings for Speaker: " << SpeakerDevice->FindName() << " |\n";

                bool Adjusting = true;
                while (Adjusting)
                {
                    cout << "\n==========================================\n";
                    cout << "| 1: Toggle Power State                  |\n";
                    cout << "| 2: Toggle Playback                     |\n";
                    cout << "| 3: Adjust Volume                       |\n";
                    cout << "| 4: View Current Settings               |\n";
                    cout << "| 5: Exit Settings Adjustment            |\n";
                    cout << "==========================================\n";

                    cout << "| Enter your choice: ";
                    string UserChoice;
                    getline(cin, UserChoice);

                    int MenuOption = 0;
                    try
                    {
                        MenuOption = stoi(UserChoice);
                    }
                    catch (...)
                    {
                        cout << "| Error: Invalid input. Please enter a valid option. |\n";
                        continue;
                    }

                    switch (MenuOption)
                    {
                    case 1:
                        // Toggles power state.
                        SpeakerDevice->TogglePower();
                        break;

                    case 2:
                        // Toggles playback.
                        SpeakerDevice->OneClickAction();
                        break;

                    case 3:
                    {
                        // Adjusts volume.
                        cout << "| Enter new volume level (0-100): ";
                        string VolumeInput;
                        getline(cin, VolumeInput);
                        try
                        {
                            int NewVolume = stoi(VolumeInput);
                            SpeakerDevice->AdjustVolume(NewVolume);
                        }
                        catch (...)
                        {
                            cout << "| Error: Invalid input. Please enter a valid number between 0 and 100. |\n";
                        }
                        break;
                    }

                    case 4:
                        // Views current settings.
                        SpeakerDevice->Display();
                        break;

                    case 5:
                        // Exits adjustment.
                        Adjusting = false;
                        break;

                    default:
                        cout << "| Error: Invalid choice. Please try again. |\n";
                        break;
                    }
                }
                DeviceFound = true;
                break;
            }
            else
            {
                cout << "| Error: The device type is not recognized for adjustments. |\n";
                return;
            }
        }
    }

    if (!DeviceFound)
    {
        cout << "| Error: Device / " << DeviceName << " / not found. |\n";
    }
}


// This displays the main menu and handles user interaction.
void DeviceManagementSystem::MenuSystem()
{
    system("cls"); // This clears the console screen.


    LoadFile(); // This loads saved devices into the system.
    

    bool ProgramRunning = true; // This tracks whether the program should keep running.

    // This enters a loop to continuously display the menu until the user exits.
    while (ProgramRunning)
    {
        // This displays the main menu options to the user.
        cout << "\n==========================================\n";
        cout << "| Smart Home Management System Menu       |\n";
        cout << "==========================================\n";
        cout << "| 1: List devices                        |\n";
        cout << "| 2: Sort devices by name                |\n";
        cout << "| 3: Sort devices by type                |\n";
        cout << "| 4: Add a device                        |\n";
        cout << "| 5: Remove a device                     |\n";
        cout << "| 6: Perform one-click action            |\n";
        cout << "| 7: View device details                 |\n";
        cout << "| 8: Adjust device settings              |\n";
        cout << "| 9: Clear Console                       |\n";
        cout << "|10: Exit program                        |\n";
        cout << "==========================================\n";

        cout << "| Enter your choice: "; // This prompts the user for input.
        string UserChoice;
        getline(cin, UserChoice); // This reads the user's menu choice as a string.

        int MenuOption = 0; // This initialises the menu option variable.

        // This attempts to convert the user's input to an integer.
        try
        {
            MenuOption = stoi(UserChoice); // This converts the string input to an integer.
        }
        catch (...)
        {
            cout << "| Error: Invalid input. Please enter a valid option. |\n"; // This handles invalid input.
            continue; // This restarts the menu loop.
        }

        // This handles the user's menu choice with a switch statement.
        switch (MenuOption)
        {
        case 1:
            system("cls"); // This clears the console screen.
            DisplayDevices(); // This displays all devices.
            break;
        case 2:
            system("cls"); // This clears the console screen.
            SortByName(); // This sorts devices by name.
            break;
        case 3:
            system("cls"); // This clears the console screen.
            SortByDeviceType(); // This sorts devices by type.
            break;
        case 4:
            system("cls"); // This clears the console screen.
            AddDevices(); // This adds a new device.
            break;
        case 5:
            system("cls"); // This clears the console screen.
            RemoveDevices(); // This removes a specified device.
            break;
        case 6:
            system("cls"); // This clears the console screen.
            OneClickAction(); // This performs a one-click action on a device.
            break;
        case 7:
            system("cls"); // This clears the console screen.
            ViewDeviceDetails(); // This displays details of a specific device.
            break;
        case 8:
            system("cls"); // This clears the console screen.
            AdjustDeviceSettings(); // This allows the user to adjust device settings.
            break;
        case 9:
            ClearConsole();
            break;
        case 10:
            // This saves devices to the file before exiting the program.
            cout << "| Saving devices to file... |\n";
            SaveFile("DeviceData.txt"); // This saves the device list to the file.
            cout << "| Exiting program. |\n";
            ProgramRunning = false; // This ends the menu loop.
            break;
        default:
            system("cls"); // This clears the console screen.
            cout << "| Error: Invalid choice. Please try again. |\n"; // This handles invalid menu choices.
            break;
        }
    }
}

// This ensures the given device name is unique.
bool DeviceManagementSystem::IfNameIsUnique(const string& DeviceName) const
{
    // This checks if the device name exists in the list using `find_if`.
    return find_if(DeviceList.begin(), DeviceList.end(),
        [&DeviceName](const SmartDevices* CurrentDevice)
        {
            return CurrentDevice->FindName() == DeviceName; // This compares the device names.
        }) == DeviceList.end(); // This returns true if the name is unique.
}


