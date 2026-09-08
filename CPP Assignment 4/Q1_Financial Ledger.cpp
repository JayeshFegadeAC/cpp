#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <utility>
using namespace std;

class LedgerEntry
{
    string description;
    double* amounts;
    int days;

public:
    static int totalEntries;

    
    LedgerEntry(string desc, int d)
    {
        description = desc;
        days = d;
        amounts = new double[days]{};

        totalEntries++;
        cout << "[Created] " << description << endl;
    }

    
    LedgerEntry(const LedgerEntry& x)
    {
        description = x.description;
        days = x.days;
        amounts = new double[days];

        for(int i = 0; i < days; i++)
            amounts[i] = x.amounts[i];

        totalEntries++;
        cout << "[Copy Constructor] " << description << endl;
    }

    
    LedgerEntry(LedgerEntry&& x) noexcept
    {
        description = x.description;
        days = x.days;
        amounts = x.amounts;

        x.amounts = nullptr;
        x.days = 0;

        totalEntries++;
        cout << "[Move Constructor] "
             << description << endl;
    }

    
    LedgerEntry& operator=(const LedgerEntry& x)
    {
        if(this != &x)
        {
            delete[] amounts;

            description = x.description;
            days = x.days;
            amounts = new double[days];

            for(int i = 0; i < days; i++)
                amounts[i] = x.amounts[i];
        }

        return *this;
    }

    
    LedgerEntry& operator=(LedgerEntry&& x) noexcept
    {
        if(this != &x)
        {
            delete[] amounts;

            description = x.description;
            days = x.days;
            amounts = x.amounts;

            x.amounts = nullptr;
            x.days = 0;

            cout << "[Move Assignment] "
                 << description << endl;
        }

        return *this;
    }


    ~LedgerEntry()
    {
        delete[] amounts;
        totalEntries--;
    }

    
    LedgerEntry operator+(const LedgerEntry& x) const
    {
        if(days != x.days)
            throw invalid_argument("Days must be same");

        LedgerEntry temp("Combined", days);

        for(int i = 0; i < days; i++)
            temp.amounts[i] = amounts[i] + x.amounts[i];

        return temp;
    }

    
    bool operator==(const LedgerEntry& x) const
    {
        double a = 0, b = 0;

        for(int i = 0; i < days; i++)
            a += amounts[i];

        for(int i = 0; i < x.days; i++)
            b += x.amounts[i];

        return a == b;
    }

    
    bool operator>(const LedgerEntry& x) const
    {
        double a = 0, b = 0;

        for(int i = 0; i < days; i++)
            a += amounts[i];

        for(int i = 0; i < x.days; i++)
            b += x.amounts[i];

        return a > b;
    }

    
    double& operator[](int i)
    {
        if(i < 0 || i >= days)
            throw out_of_range("Invalid index");

        return amounts[i];
    }

    bool isEmpty() const
    {
        return amounts == nullptr;
    }

    // << Operator
    friend ostream& operator<<(ostream& out,
                               const LedgerEntry& x)
    {
        double total = 0;

        out << x.description << " : [";

        for(int i = 0; i < x.days; i++)
        {
            out << fixed << setprecision(2)
                << x.amounts[i];

            total += x.amounts[i];

            if(i < x.days - 1)
                out << ", ";
        }

        out << "] Total: " << total;
        return out;
    }
};

int LedgerEntry::totalEntries = 0;


int main()
{
    LedgerEntry jan("January Sales", 5);

    jan[0] = 1200.50;
    jan[1] = 3400.00;
    jan[2] = 800.75;
    jan[3] = 2100.00;
    jan[4] = 650.25;

    LedgerEntry feb("February Sales", 5);

    feb[0] = 900.00;
    feb[1] = 2200.50;
    feb[2] = 1750.00;
    feb[3] = 3000.00;
    feb[4] = 475.50;

    cout << jan << endl;
    cout << feb << endl;

    
    LedgerEntry combined = jan + feb;
    cout << "Combined: " << combined << endl;

    
    cout << "Jan == Feb : "
         << (jan == feb ? "Yes" : "No") << endl;

    cout << "Jan > Feb : "
         << (jan > feb ? "Yes" : "No") << endl;

    
    LedgerEntry moved = move(jan);

    cout << "Jan empty: "
         << (jan.isEmpty() ? "YES" : "NO") << endl;

    cout << "Moved: " << moved << endl;

    
    LedgerEntry q1("Q1 Total", 5);
    q1 = move(feb);

    cout << "Q1: " << q1 << endl;

    cout << "Live Objects: "
         << LedgerEntry::totalEntries << endl;

    return 0;
}

/*
output-
[Created] January Sales
[Created] February Sales
January Sales : [1200.50, 3400.00, 800.75, 2100.00, 650.25] Total: 8151.50
February Sales : [900.00, 2200.50, 1750.00, 3000.00, 475.50] Total: 8326.00
[Created] Combined
Combined: Combined : [2100.50, 5600.50, 2550.75, 5100.00, 1125.75] Total: 16477.50
Jan == Feb : No
Jan > Feb : No
[Move Constructor] January Sales
Jan empty: YES
Moved: January Sales : [1200.50, 3400.00, 800.75, 2100.00, 650.25] Total: 8151.50
[Created] Q1 Total
[Move Assignment] February Sales
Q1: February Sales : [900.00, 2200.50, 1750.00, 3000.00, 475.50] Total: 8326.00
Live Objects: 5

*/