#include <iostream>
#include "Vehicle.h"
#include "Dataset.h"
#include "LinkedList.h"

using namespace std;

int main()
{
    int size = 100000;

    Vehicle* vehicles = new Vehicle[size];

    int count = loadDataset(vehicles, size);

    if (count != size)
    {
        cout << "Dataset loading failed." << endl;
        delete[] vehicles;
        return 1;
    }

    cout << "Total records loaded: " << count << endl;

    LinkedList list;

    list.loadUnique(vehicles, count);

    cout << "Linked List created successfully." << endl;

    Vehicle* result = list.search(106110);

    if (result != nullptr)
    {
        cout << "\nVehicle Found" << endl;

        cout << "ID: " << result->registrationID << endl;
        cout << "Owner: " << result->ownerName << endl;
        cout << "Car: " << result->vehicleName << endl;
        cout << "Year: " << result->modelYear << endl;
    }

    Vehicle v = {200001, "Robbas", "Honda Civic", 2025};

    if (list.insert(v))
    {
        cout << "\nVehicle inserted successfully." << endl;
    }

    if (!list.insert(v))
    {
        cout << "Duplicate ID detected." << endl;
    }

    v.ownerName = "Ahmed";

    if (list.update(v))
    {
        cout << "Vehicle updated successfully." << endl;
    }

    if (list.remove(200001))
    {
        cout << "Vehicle deleted successfully." << endl;
    }

    cout << "\nRange Search Results:" << endl;

    int total = list.rangeSearch(100001, 100005, true);

    cout << "Total vehicles found: " << total << endl;

    delete[] vehicles;

    return 0;
}