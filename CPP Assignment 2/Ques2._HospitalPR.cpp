#include <iostream>
#include <string>

using namespace std;

class Patient
{
private:
    int patientId;
    string name;
    int age;
    string ward;
    const string bloodGroup;

public:

    Patient()
        : patientId(0),
          name("Unknown"),
          age(0),
          ward("General"),
          bloodGroup("O+")
    {
        cout << "[Constructor] Default patient registered."
             << endl;
    }

    Patient(int id, const string& patientName)
        : patientId(id),
          name(patientName),
          age(0),
          ward("Emergency"),
          bloodGroup("O+")
    {
        cout << "[Constructor] Emergency: "
             << name << endl;
    }

    Patient(
        int id,
        const string& patientName,
        int patientAge,
        const string& patientWard,
        const string& bg
    )
        : patientId(id),
          name(patientName),
          age(patientAge),
          ward(patientWard),
          bloodGroup(bg)
    {
        cout << "[Constructor] Full admission: "
             << name << endl;
    }

    ~Patient()
    {
        cout << "[Destructor] Patient "
             << name
             << " discharged."
             << endl;
    }

    void displayRecord() const
    {
        cout << "\nPatient Record:" << endl;

        cout << "ID         : " << patientId << endl;
        cout << "Name       : " << name << endl;
        cout << "Age        : " << age << endl;
        cout << "Ward       : " << ward << endl;
        cout << "Blood Grp  : " << bloodGroup << endl;
    }

    void transferWard(const string& newWard)
    {
        cout << "Ward Transfer: "
             << name
             << " -> "
             << newWard
             << endl;

        ward = newWard;
    }
};

int main()
{
    cout << "============================================" << endl;
    cout << "        HOSPITAL PATIENT REGISTRY" << endl;
    cout << "============================================" << endl;

    cout << "\n--- Stack Objects ---" << endl;

    Patient p1(
        1001,
        "Meera Joshi",
        34,
        "Cardiology",
        "B+"
    );

    Patient p2(
        1002,
        "Raj Patel"
    );

    Patient p3;

    cout << "\n--- Patient Records ---" << endl;

    p1.displayRecord();
    p2.displayRecord();
    p3.displayRecord();

    cout << "\n--- Dynamic Patient Array ---" << endl;

    Patient* patients = new Patient[4];

    cout << "\n--- Dynamic Array Records ---" << endl;

    for (int i = 0; i < 4; i++)
    {
        patients[i].displayRecord();
    }

    cout << "\n--- Ward Transfer ---" << endl;

    patients[1].transferWard("ICU");

    patients[1].displayRecord();

    cout << "\n--- Deleting Dynamic Array ---" << endl;

    delete[] patients;

    patients = nullptr;

    cout << "\n--- End of main ---" << endl;

    cout << "Stack objects will now be destroyed automatically."
         << endl;

    return 0;
}
