#include <iostream>
#include "Vehicle.h"
#include "Dataset.h"
#include "AVL.h"

using namespace std;

bool testRotation(int a, int b, int c)
{
    AVL tree;
    tree.insert({a, "A", "Car", 2020});
    tree.insert({b, "B", "Car", 2021});
    tree.insert({c, "C", "Car", 2022});

    return tree.getHeight() == 2 && tree.isBalanced()
        && tree.search(a) && tree.search(b) && tree.search(c);
}

int main()
{
    if (!testRotation(30, 20, 10) || !testRotation(10, 20, 30) ||
        !testRotation(30, 10, 20) || !testRotation(10, 30, 20))
    {
        cout << "Rotation test failed." << endl;
        return 1;
    }
    cout << "LL, RR, LR and RL tests passed." << endl;

    const int size = 100000;
    Vehicle* vehicles = new Vehicle[size];
    int count = loadDataset(vehicles, size);

    if (count != size)
    {
        cout << "Expected 100000 rows. Loaded " << count << endl;
        delete[] vehicles;
        return 1;
    }

    AVL tree;
    tree.loadUnique(vehicles, count);
    delete[] vehicles;

    for (int id = 100001; id <= 200000; id++)
    {
        if (tree.search(id) == nullptr)
        {
            cout << "Missing ID: " << id << endl;
            return 1;
        }
    }

    cout << "Verified all 100000 vehicle IDs." << endl;
    cout << "AVL height: " << tree.getHeight() << endl;

    Vehicle* result = tree.search(106110);
    cout << result->registrationID << " " << result->ownerName << " "
         << result->vehicleName << " " << result->modelYear << endl;

    Vehicle v = {200001, "Robbas", "Honda Civic", 2025};

    if (!tree.insert(v) || tree.search(200001) == nullptr ||
        tree.insert(v) || tree.search(999999) != nullptr)
    {
        cout << "Insertion or search test failed." << endl;
        return 1;
    }

    cout << "Insertion, duplicate and missing ID tests passed." << endl;

    if (!tree.isBalanced())
    {
        cout << "AVL balance check failed." << endl;
        return 1;
    }

    cout << "AVL balance and stored heights verified." << endl;
    return 0;
}
