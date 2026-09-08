#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Vehicle
{
protected:
    string registrationNo;
    string ownerName;
    int yearOfManufacture;
    double kmDriven;

public:
    Vehicle(string reg, string owner, int year, double km)
        : registrationNo(reg), ownerName(owner),
          yearOfManufacture(year), kmDriven(km) {}

    virtual double fuelCost(double km) const = 0;
    virtual string vehicleType() const = 0;

    string getRegNo() const
    {
        return registrationNo;
    }

    string getOwner() const
    {
        return ownerName;
    }

    double getKmDriven() const
    {
        return kmDriven;
    }

    virtual ~Vehicle() {}
};


class Car : public Vehicle
{
    string fuelType;
    double mileage;

public:
    Car(string r, string o, int y, double k,
        string fuel, double m)
        : Vehicle(r, o, y, k), fuelType(fuel), mileage(m) {}

    double fuelCost(double km) const override
    {
        double price = (fuelType == "Petrol") ? 106 : 93;
        return (km / mileage) * price;
    }

    string vehicleType() const override
    {
        return "Car";
    }
};


class Truck : public Vehicle
{
protected:
    double payload;
    double efficiency;

public:
    Truck(string r, string o, int y, double k,
          double p, double e)
        : Vehicle(r, o, y, k), payload(p), efficiency(e) {}

    double fuelCost(double km) const override
    {
        double eff = efficiency * (1 - 0.05 * payload);
        return (km / eff) * 93;
    }

    string vehicleType() const override
    {
        return "Truck";
    }
};


class ElectricTruck : public Truck
{
    double battery;
    double range;
    int batteryPercent;

public:
    ElectricTruck(string r, string o, int y, double k,
                  double p, double e,
                  double b, double rg, int percent)
        : Truck(r, o, y, k, p, e),
          battery(b), range(rg),
          batteryPercent(percent) {}

    double fuelCost(double km) const override
    {
        return (km / range) * battery * 9.50;
    }

    string vehicleType() const override
    {
        return "Electric Truck";
    }

    int getBattery() const
    {
        return batteryPercent;
    }
};


class Van : public Vehicle
{
    double mileage;

public:
    Van(string r, string o, int y, double k, double m)
        : Vehicle(r, o, y, k), mileage(m) {}

    double fuelCost(double km) const override
    {
        return (km / mileage) * 106;
    }

    string vehicleType() const override
    {
        return "Van";
    }
};


void printFleetReport(const vector<Vehicle*>& fleet, double tripKm)
{
    cout << "===== FLEET REPORT =====\n\n";

    cout << left
         << setw(12) << "Reg"
         << setw(20) << "Type"
         << setw(20) << "Owner"
         << "Km Driven" << endl;

    cout << "----------------------------------------------------------\n";

    for (Vehicle* v : fleet)
    {
        cout << left
             << setw(12) << v->getRegNo()
             << setw(20) << v->vehicleType()
             << setw(20) << v->getOwner()
             << v->getKmDriven() << endl;
    }

    cout << "\n===== FUEL / CHARGE COST =====\n";

    double minCost = 999999;
    Vehicle* efficient = nullptr;

    for (Vehicle* v : fleet)
    {
        double cost = v->fuelCost(tripKm);

        cout << v->getRegNo()
             << " (" << v->vehicleType() << ") : Rs. "
             << fixed << setprecision(2) << cost;

        ElectricTruck* e =
            dynamic_cast<ElectricTruck*>(v);

        if (e != nullptr)
        {
            cout << " [Battery: "
                 << e->getBattery() << "% charged]";
        }

        cout << endl;

        if (cost < minCost)
        {
            minCost = cost;
            efficient = v;
        }
    }

    cout << "\nMost Efficient Vehicle: "
         << efficient->getRegNo()
         << " (" << efficient->vehicleType() << ")"
         << " - Rs. " << minCost << endl;
}


int main()
{
    vector<Vehicle*> fleet;

    fleet.push_back(
        new Car("KA01AA001", "Ramesh Kumar",
                2022, 45200, "Petrol", 18));

    fleet.push_back(
        new Truck("MH04BB002", "Shyam Logistics",
                  2020, 123500, 3, 10));

    fleet.push_back(
        new ElectricTruck("GJ07CC003", "Green Fleet Co",
                          2025, 89000, 2, 8,
                          100, 400, 85));

    fleet.push_back(
        new Van("MH12DD004", "ABC Travels",
                2021, 35000, 14));

    fleet.push_back(
        new Car("DL01EE005", "Raj Transport",
                2023, 28000, "Diesel", 20));

    printFleetReport(fleet, 200);

    for (Vehicle* v : fleet)
        delete v;

    return 0;
}

/*
output-

===== FLEET REPORT =====

Reg         Type                Owner               Km Driven
----------------------------------------------------------
KA01AA001   Car                 Ramesh Kumar        45200
MH04BB002   Truck               Shyam Logistics     123500
GJ07CC003   Electric Truck      Green Fleet Co      89000
MH12DD004   Van                 ABC Travels         35000
DL01EE005   Car                 Raj Transport       28000

===== FUEL / CHARGE COST =====
KA01AA001 (Car) : Rs. 1177.78
MH04BB002 (Truck) : Rs. 2188.24
GJ07CC003 (Electric Truck) : Rs. 475.00 [Battery: 85% charged]
MH12DD004 (Van) : Rs. 1514.29
DL01EE005 (Car) : Rs. 930.00

Most Efficient Vehicle: GJ07CC003 (Electric Truck) - Rs. 475.00
*/