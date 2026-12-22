#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include "Vehicle.h"
#include "Dataset.h"
#include "LinkedList.h"
#include "BST.h"
#include "AVL.h"

using namespace std;

string readText(const string& prompt)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return "";

        if (line.find_first_not_of(" \t\r") != string::npos)
            return line;

        cout << "Please enter a value.\n";
    }
}

int readNumber(const string& prompt, int low, int high)
{
    while (true)
    {
        string line = readText(prompt);
        if (line.empty())
            return -1;

        istringstream input(line);
        int number;
        char extra;
        if (input >> number && !(input >> extra) && number >= low && number <= high)
            return number;

        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
}

void display(const Vehicle& v)
{
    cout << "ID: " << v.registrationID << "\nOwner: " << v.ownerName
         << "\nVehicle: " << v.vehicleName << "\nYear: " << v.modelYear << "\n";
}

int main()
{
    LinkedList list;
    BST bst;
    AVL avl;
    const int maxID = 2147483647;
    const string names[] = {"", "Linked List", "BST", "AVL Tree"};

    cout << "VEHICLE REGISTRATION SEARCH ENGINE\n";
    cout << "Run from the project folder containing vehicles.csv.\n";
    int size = readNumber("Records to load (1-100000): ", 1, 100000);
    if (size == -1)
        return 0;

    Vehicle* records = new Vehicle[size];
    int count = 0;
    try
    {
        count = loadDataset(records, size);
    }
    catch (const logic_error&)
    {
        cout << "Invalid numeric field in vehicles.csv. Check the generated file.\n";
        delete[] records;
        return 1;
    }

    if (count != size)
    {
        cout << "Loaded " << count << " of " << size << " rows. Check vehicles.csv.\n";
        delete[] records;
        return 1;
    }

    list.loadUnique(records, count);
    bst.loadUnique(records, count);
    avl.loadUnique(records, count);
    delete[] records;

    cout << "Loaded " << count << " records into each structure.\n";
    cout << "Edits affect all three structures for this session only.\n";

    int selected = 1;
    while (true)
    {
        cout << "\nSearch using: " << names[selected] << " | Records: " << count << "\n"
             << "1. Search by ID\n"
             << "2. Search ID range\n"
             << "3. Register vehicle\n"
             << "4. Update vehicle\n"
             << "5. Delete vehicle\n"
             << "6. Change search structure\n"
             << "0. Exit\n";

        int choice = readNumber("Choice: ", 0, 6);
        if (choice <= 0)
            break;

        if (choice == 6)
        {
            selected = readNumber("1. Linked List  2. BST  3. AVL Tree: ", 1, 3);
            if (selected == -1)
                break;
            continue;
        }

        if (choice == 2)
        {
            int low = readNumber("First ID: ", 1, maxID);
            if (low == -1)
                break;
            int high = readNumber("Last ID: ", low, maxID);
            if (high == -1)
                break;

            int mode = readNumber("1. Show records  2. Count only: ", 1, 2);
            if (mode == -1)
                break;
            bool show = (mode == 1);
            int total;
            if (selected == 1)
                total = list.rangeSearch(low, high, show);
            else if (selected == 2)
                total = bst.rangeSearch(low, high, show);
            else
                total = avl.rangeSearch(low, high, show);

            cout << "Total vehicles found: " << total << "\n";
            continue;
        }

        int id = readNumber("Registration ID: ", 1, maxID);
        if (id == -1)
            break;

        Vehicle* found;
        if (selected == 1)
            found = list.search(id);
        else if (selected == 2)
            found = bst.search(id);
        else
            found = avl.search(id);

        if (choice == 3 && found != nullptr)
        {
            cout << "Duplicate ID. No changes made.\n";
            continue;
        }
        if (choice != 3 && found == nullptr)
        {
            cout << "Vehicle not found.\n";
            continue;
        }
        if (choice == 1)
        {
            display(*found);
            continue;
        }

        bool listOK, bstOK, avlOK;
        if (choice == 5)
        {
            display(*found);
            int confirm = readNumber("Delete? 1. Yes  0. Cancel: ", 0, 1);
            if (confirm == -1)
                break;
            if (confirm == 0)
                continue;

            listOK = list.remove(id);
            bstOK = bst.remove(id);
            avlOK = avl.remove(id);
        }
        else
        {
            if (choice == 4)
                display(*found);
            Vehicle v;
            v.registrationID = id;
            v.ownerName = readText("Owner name: ");
            if (v.ownerName.empty())
                break;
            v.vehicleName = readText("Vehicle name: ");
            if (v.vehicleName.empty())
                break;
            v.modelYear = readNumber("Model year: ", 1886, 2026);
            if (v.modelYear == -1)
                break;

            if (choice == 3)
            {
                listOK = list.insert(v);
                bstOK = bst.insert(v);
                avlOK = avl.insert(v);
            }
            else
            {
                listOK = list.update(v);
                bstOK = bst.update(v);
                avlOK = avl.update(v);
            }
        }

        if (!listOK || !bstOK || !avlOK)
        {
            cout << "The structures disagree. Restart to reload the original data.\n";
            return 1;
        }

        if (choice == 3)
        {
            count++;
            cout << "Vehicle registered.\n";
        }
        else if (choice == 4)
            cout << "Vehicle updated.\n";
        else
        {
            count--;
            cout << "Vehicle deleted.\n";
        }
    }
    return 0;
}
