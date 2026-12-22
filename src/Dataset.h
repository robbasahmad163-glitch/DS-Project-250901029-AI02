#ifndef DATASET_H
#define DATASET_H

#include <iostream>
#include <fstream>
#include <sstream>
#include "Vehicle.h"

using namespace std;

int loadDataset(Vehicle vehicles[], int size)
{
    ifstream file("vehicles.csv");

    if (!file)
    {
        cout << "Error opening file." << endl;
        return 0;
    }

    string line;
    int count = 0;

    getline(file, line);

    while (count < size && getline(file, line))
    {
        stringstream ss(line);
        string id, owner, car, year;

        getline(ss, id, ',');
        getline(ss, owner, ',');
        getline(ss, car, ',');
        getline(ss, year);

        vehicles[count].registrationID = stoi(id);
        vehicles[count].ownerName = owner;
        vehicles[count].vehicleName = car;
        vehicles[count].modelYear = stoi(year);

        count++;
    }

    file.close();

    return count;
}

#endif