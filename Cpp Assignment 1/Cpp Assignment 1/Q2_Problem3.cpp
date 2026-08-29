#include <iostream>
using namespace std;

int main()
{
    int statusReg = 0b10110001;
    int controlReg = 0b00000000;
    int dataReg = 0b11001010;

    const int* regPtr1 = &statusReg;

    cout << "Status Register : "
         << *regPtr1 << endl;

    // *regPtr1 = 10;

    regPtr1 = &dataReg;

    cout << "Repointed Status Pointer : "
         << *regPtr1 << endl;

    int* const regPtr2 = &controlReg;

    *regPtr2 = 100;

    cout << "Control Register : "
         << *regPtr2 << endl;

    // regPtr2 = &dataReg;

    const int* const regPtr3 = &statusReg;

    cout << "ROM Config : "
         << *regPtr3 << endl;

    // *regPtr3 = 20;
    // regPtr3 = &dataReg;

    return 0;
}

/*
Status Register : 177
Repointed Status Pointer : 202
Control Register : 100
ROM Config : 177
*/
