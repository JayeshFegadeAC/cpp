#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

inline double distanceBetween(double x1, double y1,
                              double x2, double y2)
{
    return sqrt((x2 - x1) * (x2 - x1) +
                (y2 - y1) * (y2 - y1));
}

inline double toRadians(double degrees)
{
    return degrees * 3.14159265358979323846 / 180.0;
}

inline double clamp(double value,
                    double minVal,
                    double maxVal)
{
    if (value < minVal)
        return minVal;

    if (value > maxVal)
        return maxVal;

    return value;
}

inline bool isInSafeZone(double x, double y,
                         double cx, double cy,
                         double radius)
{
    return distanceBetween(x, y, cx, cy) <= radius;
}

int main()
{
    double homeX = 0.0;
    double homeY = 0.0;
    double radius = 50.0;

    double x[] = {10.0, 30.0, 60.0};
    double y[] = {20.0, 40.0, 80.0};

    cout << fixed << setprecision(2);

    for (int i = 0; i < 3; i++)
    {
        double distance =
            distanceBetween(homeX, homeY, x[i], y[i]);

        cout << "Waypoint " << i + 1
             << " : Distance = "
             << distance
             << " Safe = "
             << (isInSafeZone(x[i], y[i],
                              homeX, homeY, radius)
                 ? "Yes" : "No")
             << endl;
    }

    cout << "90 degrees = "
         << toRadians(90)
         << " radians" << endl;

    cout << "Clamp 75 to [0,50] = "
         << clamp(75, 0, 50)
         << endl;

    return 0;
}
/*
Waypoint 1 : Distance = 22.36 Safe = Yes
Waypoint 2 : Distance = 50.00 Safe = Yes
Waypoint 3 : Distance = 100.00 Safe = No
90 degrees = 1.57 radians
Clamp 75 to [0,50] = 50.00
*/