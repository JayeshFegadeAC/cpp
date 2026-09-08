#include <iostream>
#include <string>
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
    {
        registrationNo = reg;
        ownerName = owner;
        yearOfManufacture = year;
        kmDriven = km;
    }

    virtual double fuelCost(double kmToTravel) const = 0;

    virtual string vehicleType() const = 0;

    virtual void describe() const
    {
        cout << "Registration: " << registrationNo << endl;
        cout << "Owner: " << ownerName << endl;
        cout << "Year: " << yearOfManufacture << endl;
        cout << "KM Driven: " << kmDriven << endl;
    }

    virtual ~Vehicle() {}
};


class Car : public Vehicle
{
    string fuelType;
    double mileageKmpl;

public:
    Car(string reg, string owner, int year, double km,
        string fuel, double mileage)
        : Vehicle(reg, owner, year, km)
    {
        fuelType = fuel;
        mileageKmpl = mileage;
    }

    double fuelCost(double kmToTravel) const override
    {
        double price = (fuelType == "Petrol") ? 106 : 93;
        return (kmToTravel / mileageKmpl) * price;
    }

    string vehicleType() const override
    {
        return "Car";
    }

    void describe() const override
    {
        Vehicle::describe();
        cout << "Fuel: " << fuelType << endl;
        cout << "Mileage: " << mileageKmpl << " km/l" << endl;
    }
};


class Truck : public Vehicle
{
protected:
    double payloadCapacityTons;
    double fuelEfficiencyKmpl;

public:
    Truck(string reg, string owner, int year, double km,
          double payload, double efficiency)
        : Vehicle(reg, owner, year, km)
    {
        payloadCapacityTons = payload;
        fuelEfficiencyKmpl = efficiency;
    }

    double fuelCost(double kmToTravel) const override
    {
        double efficiency =
            fuelEfficiencyKmpl * (1 - 0.05 * payloadCapacityTons);

        return (kmToTravel / efficiency) * 93;
    }

    string vehicleType() const override
    {
        return "Truck";
    }
};


class ElectricTruck : public Truck
{
    double batteryCapacityKWh;
    double rangePerChargeKm;

public:
    ElectricTruck(string reg, string owner, int year, double km,
                  double payload, double efficiency,
                  double battery, double range)
        : Truck(reg, owner, year, km, payload, efficiency)
    {
        batteryCapacityKWh = battery;
        rangePerChargeKm = range;
    }

    double fuelCost(double kmToTravel) const override
    {
        return (kmToTravel / rangePerChargeKm)
               * batteryCapacityKWh * 9.50;
    }

    string vehicleType() const override
    {
        return "Electric Truck";
    }

    void describe() const override
    {
        Vehicle::describe();
        cout << "Battery: " << batteryCapacityKWh << " kWh" << endl;
        cout << "Range: " << rangePerChargeKm << " km" << endl;
    }
};


class Van : public Vehicle
{
    int seatingCapacity;
    double mileageKmpl;

public:
    Van(string reg, string owner, int year, double km,
        int seats, double mileage)
        : Vehicle(reg, owner, year, km)
    {
        seatingCapacity = seats;
        mileageKmpl = mileage;
    }

    double fuelCost(double kmToTravel) const override
    {
        return (kmToTravel / mileageKmpl) * 106;
    }

    string vehicleType() const override
    {
        return "Van";
    }
};


int main()
{
    Car c("C001", "Ramesh", 2022, 45000, "Petrol", 18);
    Truck t("T001", "Shyam", 2020, 80000, 3, 10);
    ElectricTruck e("E001", "Green Fleet", 2025,
                    20000, 2, 8, 100, 400);
    Van v("V001", "ABC Travels", 2021, 35000, 8, 14);

    cout << "===== VEHICLE DETAILS =====\n\n";

    c.describe();
    cout << "\n";

    t.describe();
    cout << "\n";

    e.describe();
    cout << "\n";

    v.describe();

    return 0;
}

/*
===== VEHICLE DETAILS =====

Registration: C001
Owner: Ramesh
Year: 2022
KM Driven: 45000
Fuel: Petrol
Mileage: 18 km/l

Registration: T001
Owner: Shyam
Year: 2020
KM Driven: 80000

Registration: E001
Owner: Green Fleet
Year: 2025
KM Driven: 20000
Battery: 100 kWh
Range: 400 km

Registration: V001
Owner: ABC Travels
Year: 2021
KM Driven: 35000

*/