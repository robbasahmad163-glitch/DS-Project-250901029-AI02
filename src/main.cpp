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

bool testDeletion()
{
    AVL small;
    if (small.remove(10))
        return false;

    int ids[] = {40, 20, 60, 10, 30, 50, 70};
    for (int id : ids)
        small.insert({id, "Test", "Car", 2020});

    int deleted[] = {10, 20, 40};
    for (int id : deleted)
    {
        if (!small.remove(id) || small.search(id) || !small.isBalanced())
            return false;
    }

    if (!small.search(30) || !small.search(50) ||
        !small.search(60) || !small.search(70))
        return false;

    AVL rotation;
    int keys[] = {4, 2, 5, 1, 3};
    for (int id : keys)
        rotation.insert({id, "Test", "Car", 2020});

    return rotation.remove(5) && rotation.isBalanced()
        && rotation.rangeSearch(1, 5) == 4;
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
    if (!testDeletion())
    {
        cout << "Deletion test failed." << endl;
        return 1;
    }
    cout << "All three deletion cases and rebalancing passed." << endl;

    v.ownerName = "Ahmed";
    if (!tree.update(v))
        return 1;

    Vehicle* updated = tree.search(v.registrationID);
    if (updated == nullptr || updated->ownerName != "Ahmed")
        return 1;
    cout << "Updated owner: " << updated->ownerName << endl;

    if (!tree.remove(v.registrationID) || tree.search(v.registrationID) ||
        tree.remove(v.registrationID) || tree.update(v) || !tree.isBalanced())
    {
        cout << "Record removal check failed." << endl;
        return 1;
    }
    cout << "Deletion verified. Tree is balanced." << endl;

    cout << "Range search results:" << endl;
    int total = tree.rangeSearch(100001, 100005, true);
    cout << "Total vehicles found: " << total << endl;

    if (total != 5 || tree.rangeSearch(100001, 100001) != 1 ||
        tree.rangeSearch(100005, 100001) != 0 ||
        tree.rangeSearch(200001, 200010) != 0)
    {
        cout << "Range test failed." << endl;
        return 1;
    }
    cout << "All AVL tests passed." << endl;
    return 0;
}
