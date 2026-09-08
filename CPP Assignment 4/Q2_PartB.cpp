#include <iostream>
#include <string>
using namespace std;

class Vehicle
{
protected:
    string registrationNo;
    string ownerName;

public:
    Vehicle(string reg, string owner)
    {
        registrationNo = reg;
        ownerName = owner;

        cout << "[Vehicle Constructor] "
             << registrationNo << " : "
             << ownerName << endl;
    }

    virtual ~Vehicle()
    {
        cout << "[Vehicle Destructor] "
             << registrationNo << endl;
    }
};


class Truck : public Vehicle
{
public:
    Truck(string reg, string owner)
        : Vehicle(reg, owner)
    {
        cout << "[Truck Constructor] "
             << registrationNo << endl;
    }

    ~Truck()
    {
        cout << "[Truck Destructor] "
             << registrationNo << endl;
    }
};


class ElectricTruck : public Truck
{
public:
    ElectricTruck(string reg, string owner)
        : Truck(reg, owner)
    {
        cout << "[ElectricTruck Constructor] "
             << registrationNo << endl;
    }

    ~ElectricTruck()
    {
        cout << "[ElectricTruck Destructor] "
             << registrationNo << endl;
    }
};


int main()
{
    {
        ElectricTruck e("V-ET001", "Green Logistics");

        cout << "\n...scope ends...\n";
    }

    return 0;
}


/*
Output-
[Vehicle Constructor] V-ET001 : Green Logistics
[Truck Constructor] V-ET001
[ElectricTruck Constructor] V-ET001

...scope ends...
[ElectricTruck Destructor] V-ET001
[Truck Destructor] V-ET001
[Vehicle Destructor] V-ET001
*/