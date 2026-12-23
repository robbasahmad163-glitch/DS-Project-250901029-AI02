#include <sys/stat.h>
#include <cstdio>
#include <fstream>
#include <cerrno>
#include <spawn.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include <chrono>
#include <iomanip>
#include <memory>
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

extern char** environ;

double peakMemoryMB()
{
    struct rusage usage = {};

    if (getrusage(RUSAGE_SELF, &usage) != 0 || usage.ru_maxrss <= 0)
        throw runtime_error("Could not read peak resident memory");

#if defined(__APPLE__)
    return usage.ru_maxrss / 1000000.0;
#elif defined(__linux__)
    return usage.ru_maxrss * 1024.0 / 1000000.0;
#else
#error This benchmark supports macOS and Linux.
#endif
}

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

        if (input >> number && !(input >> extra)
            && number >= low && number <= high)
            return number;

        cout << "Enter a whole number from "
             << low << " to " << high << ".\n";
    }
}

void display(const Vehicle& v)
{
    cout << "ID: " << v.registrationID
         << "\nOwner: " << v.ownerName
         << "\nVehicle: " << v.vehicleName
         << "\nYear: " << v.modelYear << "\n";
}

using Timer = chrono::steady_clock;

double millisecondsSince(Timer::time_point start)
{
    return chrono::duration<double, milli>(
        Timer::now() - start
    ).count();
}

template<class Structure>
void measure(const string& name, Vehicle* rows,
             int n, ostream& output)
{
    Structure index;

    const int queries = 1000;
    const int ranges = 50;
    const int edits = 200;

    int ids[queries];
    int low[ranges];
    int expected[ranges] = {};

    Vehicle extra[edits];

    for (int i = 0; i < queries; ++i)
        ids[i] = rows[i * n / queries].registrationID;

    for (int i = 0; i < ranges; ++i)
    {
        low[i] = rows[i * n / ranges].registrationID;

        for (int j = 0; j < n; ++j)
        {
            int id = rows[j].registrationID;

            if (id >= low[i] && id <= low[i] + 99)
                ++expected[i];
        }
    }

    for (int i = 0; i < edits; ++i)
        extra[i] = {
            200001 + (i * 73) % edits,
            "Test", "Car", 2025
        };

    auto start = Timer::now();

    index.loadUnique(rows, n);

    double build = millisecondsSince(start);

    const Vehicle* hits[queries];

    start = Timer::now();

    for (int i = 0; i < queries; ++i)
        hits[i] = index.search(ids[i]);

    double search = millisecondsSince(start);

    for (int i = 0; i < queries; ++i)
    {
        if (!hits[i] || hits[i]->registrationID != ids[i])
            throw runtime_error("Search failed");
    }

    int counts[ranges];

    start = Timer::now();

    for (int i = 0; i < ranges; ++i)
        counts[i] = index.rangeSearch(
            low[i], low[i] + 99, false
        );

    double range = millisecondsSince(start);

    for (int i = 0; i < ranges; ++i)
    {
        if (counts[i] != expected[i])
            throw runtime_error("Range count failed");
    }

    int inserted = 0;
    int updated = 0;
    int removed = 0;

    start = Timer::now();

    for (int i = 0; i < edits; ++i)
        inserted += index.insert(extra[i]);

    double insertion = millisecondsSince(start);

    if (inserted != edits)
        throw runtime_error("Insertion failed");

    Vehicle changes[edits];

    for (int i = 0; i < edits; ++i)
    {
        changes[i] = rows[i * n / edits];
        changes[i].ownerName = "Changed";
    }

    start = Timer::now();

    for (int i = 0; i < edits; ++i)
        updated += index.update(changes[i]);

    double update = millisecondsSince(start);

    if (updated != edits)
        throw runtime_error("Update failed");

    for (int i = 0; i < edits; ++i)
    {
        const Vehicle* v =
            index.search(changes[i].registrationID);

        if (!v || v->ownerName != "Changed")
            throw runtime_error("Owner verification failed");
    }

    start = Timer::now();

    for (int i = 0; i < edits; ++i)
        removed += index.remove(changes[i].registrationID);

    double deletion = millisecondsSince(start);

    if (removed != edits ||
        index.rangeSearch(100001, 200200, false) != n)
        throw runtime_error("Record count failed");

    for (int i = 0; i < edits; ++i)
    {
        if (index.search(changes[i].registrationID) ||
            !index.search(extra[i].registrationID))
            throw runtime_error("Final key check failed");
    }

    output << n << ','
           << name << ','
           << build << ','
           << search << ','
           << range << ','
           << insertion << ','
           << update << ','
           << deletion << ','
           << setprecision(3)
           << peakMemoryMB() << endl;
}

template<class Structure>
void stressTest(const string& name, Vehicle* rows,
                int n, ostream& output)
{
    Structure index;

    index.loadUnique(rows, n);

    const int rounds = 1000;
    const int ranges = 50;

    int expected[ranges] = {};
    int low[ranges];

    for (int i = 0; i < ranges; ++i)
    {
        low[i] = rows[i * n / ranges].registrationID;

        for (int j = 0; j < n; ++j)
        {
            int key = rows[j].registrationID;

            if (key >= low[i] && key <= low[i] + 99)
                ++expected[i];
        }
    }

    unique_ptr<Vehicle[]> extra(new Vehicle[rounds]);
    unique_ptr<Vehicle[]> changes(new Vehicle[rounds]);

    for (int i = 0; i < rounds; ++i)
    {
        extra[i] = {
            200001 + i,
            "New owner",
            "Honda City",
            2024
        };

        changes[i] = rows[i * n / rounds];
        changes[i].ownerName = "Updated owner";
    }

    auto start = Timer::now();

    for (int i = 0; i < rounds; ++i)
    {
        for (int j = 0; j < 5; ++j)
        {
            int id =
                rows[(5 * i + j) * n / (5 * rounds)]
                .registrationID;

            const Vehicle* v = index.search(id);

            if (!v || v->registrationID != id)
                throw runtime_error("Stress lookup failed");
        }

        int id = extra[i].registrationID;
        int r = i % ranges;

        if (index.search(id) ||
            index.rangeSearch(
                low[r], low[r] + 99, false
            ) != expected[r])
            throw runtime_error(
                "Stress miss or range check failed"
            );

        if (!index.insert(extra[i]) ||
            !index.update(changes[i]))
            throw runtime_error(
                "Stress insert or update failed"
            );

        const Vehicle* changed =
            index.search(changes[i].registrationID);

        if (!changed ||
            changed->ownerName != changes[i].ownerName)
            throw runtime_error("Stress read-back failed");

        if (!index.remove(id) || index.search(id))
            throw runtime_error("Stress deletion failed");
    }

    double elapsed = millisecondsSince(start);

    if (index.rangeSearch(100001, 201000, false) != n)
        throw runtime_error("Unexpected final record count");

    output << n << ','
           << name << ','
           << rounds * 12 << ','
           << elapsed << ','
           << setprecision(3)
           << peakMemoryMB() << '\n';
}

template<class Structure>
void runCase(bool mixed, const string& name,
             Vehicle* rows, int n, ostream& output)
{
    if (mixed)
        stressTest<Structure>(name, rows, n, output);
    else
        measure<Structure>(name, rows, n, output);
}

int benchmarkCase(bool mixed, const string& kind,
                  const string& sizeText)
{
    int n = stoi(sizeText);

    if (to_string(n) != sizeText ||
        (n != 10000 && n != 25000 &&
         n != 50000 && n != 100000))
        throw runtime_error("Invalid benchmark size");

    unique_ptr<Vehicle[]> rows(new Vehicle[n]);

    if (loadDataset(rows.get(), n) != n)
        throw runtime_error(
            "Check vehicles.csv for missing records"
        );

    ostringstream output;

    output << fixed << setprecision(6);

    if (kind == "list")
        runCase<LinkedList>(
            mixed, "Linked List", rows.get(), n, output
        );

    else if (kind == "bst")
        runCase<BST>(
            mixed, "BST", rows.get(), n, output
        );

    else if (kind == "avl")
        runCase<AVL>(
            mixed, "AVL", rows.get(), n, output
        );

    else
        throw runtime_error("Invalid benchmark structure");

    ofstream log(
        mixed ? "benchmarks/stress.csv.tmp"
              : "benchmarks/timing.csv.tmp",
        ios::app
    );

    log << output.str();

    log.close();

    if (!log)
        throw runtime_error("Could not append benchmark row");

    cout << output.str();

    return 0;
}

int benchmark(char* program, bool mixed)
{
    if (mkdir("benchmarks", 0755) != 0 &&
        errno != EEXIST)
        throw runtime_error(
            "Cannot create benchmarks directory"
        );

    string path = mixed
        ? "benchmarks/stress.csv"
        : "benchmarks/timing.csv";

    string temp = path + ".tmp";

    string header = mixed
        ? "N,structure,operations,mixed_ms,peak_rss_MB"
        : "N,structure,build_ms,search1000_ms,range50_ms,"
          "insert200_ms,update200_ms,delete200_ms,peak_rss_MB";

    ofstream log(temp);

    log << header << endl;

    log.close();

    if (!log)
        throw runtime_error("Cannot create CSV log");

    cout << header << endl;

    char normal[] = "--case";
    char stress[] = "--stress-case";

    char* mode = mixed ? stress : normal;

    char kinds[][5] = {
        "list", "bst", "avl"
    };

    char sizes[][7] = {
        "10000", "25000", "50000", "100000"
    };

    for (auto& sizeText : sizes)
    {
        for (auto& kind : kinds)
        {
            char* args[] = {
                program, mode, kind, sizeText, nullptr
            };

            pid_t child;

            if (posix_spawnp(
                    &child, program, nullptr,
                    nullptr, args, environ
                ) != 0)
                throw runtime_error(
                    "Could not start benchmark worker"
                );

            int status = 0;

            pid_t result;

            do
            {
                result = waitpid(child, &status, 0);
            }
            while (result == -1 && errno == EINTR);

            if (result != child ||
                !WIFEXITED(status) ||
                WEXITSTATUS(status) != 0)
                throw runtime_error(
                    string(kind) + " failed at N=" + sizeText
                );
        }
    }

    if (std::rename(temp.c_str(), path.c_str()) != 0)
        throw runtime_error("Cannot finalize CSV log");

    cout << "All 12 "
         << (mixed ? "stress" : "benchmark")
         << " checks passed. Saved "
         << path << endl;

    return 0;
}

int main(int argc, char* argv[])
{
    if (argc != 1)
    {
        try
        {
            if (argc == 2 &&
                string(argv[1]) == "--benchmark")
                return benchmark(argv[0], false);

            if (argc == 2 &&
                string(argv[1]) == "--stress")
                return benchmark(argv[0], true);

            if (argc == 4 &&
                string(argv[1]) == "--case")
                return benchmarkCase(
                    false, argv[2], argv[3]
                );

            if (argc == 4 &&
                string(argv[1]) == "--stress-case")
                return benchmarkCase(
                    true, argv[2], argv[3]
                );

            cerr << "Usage: ./vehicle "
                 << "[--benchmark | --stress]\n";

            return 1;
        }
        catch (const exception& error)
        {
            cerr << "Benchmark stopped: "
                 << error.what() << '\n';

            return 1;
        }
    }

    LinkedList list;
    BST bst;
    AVL avl;

    const int maxID = 2147483647;

    const string names[] = {
        "", "Linked List", "BST", "AVL Tree"
    };

    cout << "VEHICLE REGISTRATION SEARCH ENGINE\n";

    cout << "Run from the project folder "
         << "containing vehicles.csv.\n";

    int size = readNumber(
        "Records to load (1-100000): ", 1, 100000
    );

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
        cout << "Invalid numeric field in vehicles.csv. "
             << "Check the generated file.\n";

        delete[] records;

        return 1;
    }

    if (count != size)
    {
        cout << "Loaded " << count
             << " of " << size
             << " rows. Check vehicles.csv.\n";

        delete[] records;

        return 1;
    }

    list.loadUnique(records, count);
    bst.loadUnique(records, count);
    avl.loadUnique(records, count);

    delete[] records;

    cout << "Loaded " << count
         << " records into each structure.\n";

    cout << "Edits affect all three structures "
         << "for this session only.\n";

    int selected = 1;

    while (true)
    {
        cout << "\nSearch using: "
             << names[selected]
             << " | Records: " << count << "\n"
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
            selected = readNumber(
                "1. Linked List  2. BST  3. AVL Tree: ",
                1, 3
            );

            if (selected == -1)
                break;

            continue;
        }

        if (choice == 2)
        {
            int low = readNumber(
                "First ID: ", 1, maxID
            );

            if (low == -1)
                break;

            int high = readNumber(
                "Last ID: ", low, maxID
            );

            if (high == -1)
                break;

            int mode = readNumber(
                "1. Show records  2. Count only: ",
                1, 2
            );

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

            cout << "Total vehicles found: "
                 << total << "\n";

            continue;
        }

        int id = readNumber(
            "Registration ID: ", 1, maxID
        );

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

        bool listOK;
        bool bstOK;
        bool avlOK;

        if (choice == 5)
        {
            display(*found);

            int confirm = readNumber(
                "Delete? 1. Yes  0. Cancel: ", 0, 1
            );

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

            v.modelYear = readNumber(
                "Model year: ", 1886, 2026
            );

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
            cout << "The structures disagree. "
                 << "Restart to reload the original data.\n";

            return 1;
        }

        if (choice == 3)
        {
            count++;
            cout << "Vehicle registered.\n";
        }
        else if (choice == 4)
        {
            cout << "Vehicle updated.\n";
        }
        else
        {
            count--;
            cout << "Vehicle deleted.\n";
        }
    }

    return 0;
}