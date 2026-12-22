#include <iostream>
#include "Vehicle.h"
#include "Dataset.h"
#include "BST.h"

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

    BST tree;

    tree.loadUnique(vehicles, count);

    cout << "BST created successfully." << endl;

    Vehicle* result = tree.search(106110);

    if (result != nullptr)
    {
        cout << "\nVehicle Found" << endl;

        cout << "ID: " << result->registrationID << endl;
        cout << "Owner: " << result->ownerName << endl;
        cout << "Car: " << result->vehicleName << endl;
        cout << "Year: " << result->modelYear << endl;
    }

    else
    {
        cout << "Vehicle not found." << endl;
    }

    Vehicle v = {200001, "Robbas", "Honda Civic", 2025};

    if (tree.insert(v))
    {
        cout << "\nVehicle inserted successfully." << endl;
    }

    if (!tree.insert(v))
    {
        cout << "Duplicate ID detected." << endl;
    }

    if (tree.search(999999) == nullptr)
    {
        cout << "Vehicle not found." << endl;
    }

    v.ownerName = "Ahmed";

    if (tree.update(v))
    {
        cout << "\nVehicle updated successfully." << endl;
    }

    Vehicle* updated = tree.search(200001);

    if (updated != nullptr)
    {
        cout << "Updated Owner: "
             << updated->ownerName << endl;
    }

    if (tree.remove(200001))
    {
        cout << "Vehicle deleted successfully." << endl;
    }

    if (tree.search(200001) == nullptr)
    {
        cout << "Deletion verified." << endl;
    }

    cout << "\nRange Search Results:" << endl;

    int total = tree.rangeSearch(100001, 100005, true);

    cout << "Total vehicles found: " << total << endl;

    delete[] vehicles;

    return 0;
}