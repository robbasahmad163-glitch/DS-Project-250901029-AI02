#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

int main()
{
    const int size = 100000;

    ofstream file("vehicles.csv");

    if (!file)
    {
        cout << "Error creating file.";
        return 1;
    }

    string cars[5] = {
        "Honda Civic",
        "Toyota Corolla",
        "Suzuki Alto",
        "Honda City",
        "Toyota Yaris"
    };

    int ids[size];

    for (int i = 0; i < size; i++)
    {
        ids[i] = 100001 + i;
    }

    srand(42);

    for (int i = size - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = ids[i];
        ids[i] = ids[j];
        ids[j] = temp;
    }

    file << "RegistrationID,OwnerName,VehicleName,ModelYear\n";

    for (int i = 0; i < size; i++)
    {
        file << ids[i] << ","
             << "Owner " << i + 1 << ","
             << cars[rand() % 5] << ","
             << 2000 + rand() % 27 << "\n";
    }

    file.close();

    cout << "100000 vehicle records generated successfully.";

    return 0;
}