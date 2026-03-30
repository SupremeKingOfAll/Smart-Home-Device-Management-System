#include "DeviceManagementSystem.h"
#include "FileManagement.h"
#include "Lights.h"
#include "HumiditySensors.h"
#include "Plugs.h"
#include "RadiatorValves.h"
#include "Sockets.h"
#include "Temps.h"
#include "Speakers.h"
#include "SmartDevices.h"
#include <iostream>

using namespace std;

int main()
{
    //This creates an instance of the Device Management System.
    DeviceManagementSystem* deviceManager = new DeviceManagementSystem();


    //This starts the menu system.
    deviceManager->MenuSystem();

    
    delete deviceManager;

    //Debugging Memory Leaks (for Debug mode only to check for leaks).
#ifdef _DEBUG
    _onexit(_CrtDumpMemoryLeaks);
#endif

    return 0;
}

/* References:

- **Learnt from University**:
    - File I/O (Read/Write) was practised and implemented in C++ using lab exercises and small OOP projects.
    - Exception handling (`try-catch`) was covered in a week (I forgot) tutorial.
    - Encapsulation, inheritance, and polymorphism concepts were covered in week (I forgot).
    - Constructors/Destructors and manual memory management using `new` and `delete` (avoiding `malloc`) were taught in week (I forgot).
    - Random number generation (`rand()`) was introduced in week (I forgot).

- **Online Resources**:
    - **Bro Code (YouTube)**:
        - Concepts like `system("cls")` (Console Clear), implementing polymorphism, and building menus.
        - Explanation on `virtual` functions and overridden methods in OOP.
    - **CodeBeauty (YouTube)**:
        - Explained file handling in C++ and integrating it into projects.
        - Helped with understanding function overloading and pointers.
    - **W3Schools (C++)**:
        - Clear understanding of basic syntax, classes, and memory management.
        - Reference for implementation of constructors/destructors.
    - **Programming with Mosh (YouTube)**:
        - General programming concepts, including exception handling and error management in C++.

- **GPT**:
    - Advice on how certain devices would work.
    - Better explanation on certain topics and why certain sytnax will cause issues/errors.
*/
