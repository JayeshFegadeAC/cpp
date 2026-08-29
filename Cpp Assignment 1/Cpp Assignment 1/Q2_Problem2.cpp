#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double computeRMS(double* signal, int n)
{
    double sum = 0;
    double* ptr = signal;

    for (int i = 0; i < n; i++)
    {
        sum += (*ptr) * (*ptr);
        ptr++;
    }

    return sqrt(sum / n);
}

void normalise(double* signal, int n)
{
    double maxValue = 0;
    double* ptr = signal;

    for (int i = 0; i < n; i++)
    {
        if (fabs(*ptr) > maxValue)
            maxValue = fabs(*ptr);

        ptr++;
    }

    ptr = signal;

    for (int i = 0; i < n; i++)
    {
        *ptr = *ptr / maxValue;
        ptr++;
    }
}

int countZeroCrossings(double* signal, int n)
{
    int count = 0;
    double* ptr = signal;

    for (int i = 0; i < n - 1; i++)
    {
        if ((*ptr < 0 && *(ptr + 1) > 0) ||
            (*ptr > 0 && *(ptr + 1) < 0))
        {
            count++;
        }

        ptr++;
    }

    return count;
}

void applyGain(double* signal, int n, double gainFactor)
{
    double* ptr = signal;

    for (int i = 0; i < n; i++)
    {
        *ptr = *ptr * gainFactor;
        ptr++;
    }
}

int main()
{
    double signal[] =
    {
        0.5, -1.2, 0.8, -0.3, 1.0, -0.9, 0.1
    };

    int n = 7;

    cout << fixed << setprecision(3);

    cout << "Before : ";

    for (int i = 0; i < n; i++)
        cout << signal[i] << " ";

    cout << endl;

    cout << "RMS : "
         << computeRMS(signal, n)
         << endl;

    cout << "Zero Crossings : "
         << countZeroCrossings(signal, n)
         << endl;

    normalise(signal, n);

    cout << "After Normalise : ";

    for (int i = 0; i < n; i++)
        cout << signal[i] << " ";

    cout << endl;

    applyGain(signal, n, 2.0);

    cout << "After Gain : ";

    for (int i = 0; i < n; i++)
        cout << signal[i] << " ";

    cout << endl;

    return 0;
}
/*
Before : 0.500 -1.200 0.800 -0.300 1.000 -0.900 0.100 
RMS : 0.778
Zero Crossings : 6
After Normalise : 0.417 -1.000 0.667 -0.250 0.833 -0.750 0.083 
After Gain : 0.833 -2.000 1.333 -0.500 1.667 -1.500 0.167 
*/