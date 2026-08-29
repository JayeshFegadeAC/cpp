#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    double sensor[3][3];

    cout << "Enter 9 temperatures:" << endl;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cin >> sensor[i][j];
        }
    }

    double hottest = sensor[0][0];
    int hottestFloor = 0;
    int hottestRoom = 0;

    double highestAverage = -1;
    int highestFloor = 0;

    int warningRooms = 0;

    for (int i = 0; i < 3; i++)
    {
        double sum = 0;

        for (int j = 0; j < 3; j++)
        {
            sum += sensor[i][j];

            if (sensor[i][j] > hottest)
            {
                hottest = sensor[i][j];
                hottestFloor = i;
                hottestRoom = j;
            }

            if (sensor[i][j] >= 30)
                warningRooms++;
        }

        double average = sum / 3;

        if (average > highestAverage)
        {
            highestAverage = average;
            highestFloor = i;
        }
    }

    cout << fixed << setprecision(1);

    cout << "Room1 Room2 Room3" << endl;

    for (int i = 0; i < 3; i++)
    {
        cout << "Floor " << i + 1 << " : ";

        for (int j = 0; j < 3; j++)
        {
            cout << sensor[i][j] << " ";
        }

        cout << endl;
    }

    cout << fixed << setprecision(2);

    cout << "Hottest Room : Floor "
         << hottestFloor + 1
         << ", Room "
         << hottestRoom + 1
         << " -> "
         << hottest
         << "C" << endl;

    cout << "Hottest Floor : Floor "
         << highestFloor + 1
         << " (avg "
         << highestAverage
         << "C)" << endl;

    cout << "Rooms at WARNING or above : "
         << warningRooms
         << endl;

    return 0;
}