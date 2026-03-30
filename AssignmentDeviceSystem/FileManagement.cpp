#include "FileManagement.h"

//This saves device data to the specified file.
void FileManagement::SaveDevice(const SmartDevices* Device, const string& FileName)
{

	ofstream WriteDeviceFile(FileName, ios::app); //This creates an output file stream object to append data.

	if (WriteDeviceFile.is_open()) //This checks if the file is open.
	{
		system("cls");
		cout << "|========================================|\n";
		cout << "|	   		Saving Device data...		  |\n";
		cout << "|========================================|\n";

		Device->SaveToFile(WriteDeviceFile);
		WriteDeviceFile.close();//This closes the file stream after saving.


		cout << "|       Data saved successfully!        |\n";
		cout << "|=======================================|\n";
	}
	else
	{
		system("cls");
		cout << "|========================================|\n";
		cout << "| Error: Could not open file for saving. |\n";
		cout << "|========================================|\n";
	}

}
//This loads device data from the specified file.
void FileManagement::LoadDevice(SmartDevices* Device, const string& FileName)
{
	//This creates an input file stream object to read data.
	ifstream LoadDeviceFile(FileName);

	if (LoadDeviceFile.is_open())//This checks if the file is open.
	{
		system("cls");
		cout << "|========================================|\n";
		cout << "|       Loading Device Data...           |\n";
		cout << "|========================================|\n";

		Device->LoadFromFile(LoadDeviceFile);
		LoadDeviceFile.close(); //This closes file stream once saved.

		cout << "| Device data loaded successfully!\n";
		cout << "|========================================|\n";
	}
	else
	{
		system("cls");
		cout << "|========================================|\n";
		cout << "| Error: Could not open file for loading.|\n";
		cout << "|========================================|\n";
	}
}