#include <iostream>
#include "Vehicle.h"
#include "Dataset.h"

using namespace std;

int main()
{
    int size = 100000;

    Vehicle* vehicles = new Vehicle[size];

    int count = loadDataset(vehicles, size);

    cout << "Total records loaded: " << count << endl;

    cout << "\nFirst 5 vehicle records:\n";

    for (int i = 0; i < 5 && i < count; i++)
    {
        cout << vehicles[i].registrationID << " ";
        cout << vehicles[i].ownerName << " ";
        cout << vehicles[i].vehicleName << " ";
        cout << vehicles[i].modelYear << endl;
    }

    delete[] vehicles;

    return 0;
}