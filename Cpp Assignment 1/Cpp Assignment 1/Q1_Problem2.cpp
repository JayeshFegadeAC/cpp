#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    int n;

    cout << "Enter N: ";
    cin >> n;

    if (n < 1 || n > 100)
    {
        cout << "Invalid N" << endl;
        return 1;
    }

    double readings[100];

    cout << "Enter " << n << " readings:" << endl;

    for (int i = 0; i < n; i++)
    {
        cin >> readings[i];
    }

    int skipped = 0;
    int normal = 0;
    int warning = 0;
    int critical = 0;
    int shutdown = 0;

    double minValue = 0;
    double maxValue = 0;
    double sum = 0;

    int validCount = 0;

    for (int i = 0; i < n; i++)
    {
        if (readings[i] < 0)
        {
            skipped++;
            continue;
        }

        if (validCount == 0)
        {
            minValue = readings[i];
            maxValue = readings[i];
        }
        else
        {
            if (readings[i] < minValue)
                minValue = readings[i];

            if (readings[i] > maxValue)
                maxValue = readings[i];
        }

        sum += readings[i];
        validCount++;

        if (readings[i] <= 29)
            normal++;
        else if (readings[i] <= 44)
            warning++;
        else if (readings[i] <= 59)
            critical++;
        else
            shutdown++;
    }

    int firstCriticalIndex = -1;

    for (int i = 0; i < n; i++)
    {
        if (readings[i] >= 45)
        {
            firstCriticalIndex = i;
            break;
        }
    }

    cout << fixed << setprecision(2);

    cout << "Readings entered : " << n << endl;

    cout << "Valid readings : ";

    for (int i = 0; i < n; i++)
    {
        if (readings[i] < 0)
            continue;

        cout << readings[i] << " ";
    }

    cout << endl;

    cout << "Skipped (errors) : " << skipped << endl;

    if (firstCriticalIndex != -1)
    {
        cout << "First CRITICAL : Index "
             << firstCriticalIndex
             << " -> "
             << readings[firstCriticalIndex]
             << "C" << endl;
    }

    if (validCount > 0)
    {
        cout << "Min : " << minValue
             << "C Max : " << maxValue
             << "C Avg : " << sum / validCount
             << "C" << endl;
    }

    cout << "Normal:" << normal
         << " Warning:" << warning
         << " Critical:" << critical
         << " Shutdown:" << shutdown
         << endl;

    return 0;
}