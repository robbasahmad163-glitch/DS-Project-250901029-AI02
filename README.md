# Vehicle Registration Search Engine

Robbas Ahmed Mir · 250901029 · AI02  
Institute of Space Technology · 209111 Data Structures · Fall 2026  
Instructor: Hashim Ayub

## Problem

A vehicle registry must quickly find one registration or retrieve a block of IDs while keeping ownership changes consistent. This C++11 project compares a singly linked list, a binary search tree (BST) and an AVL tree on the same records and requests.

## Build and run

Use macOS or Linux and run from the project root. The generator writes 100,000 synthetic records to vehicles.csv. Skip the first two commands if you already have that file and want to preserve it.

```sh
clang++ -std=c++11 -O2 data_scripts/GenerateData.cpp -o generate.out
./generate.out
clang++ -std=c++11 -O2 -Wall -Wextra src/main.cpp -o vehicle
./vehicle
```

Choose 1–100000 records. Use 1 for an ID lookup, 2 for an inclusive range, 3 to register, 4 to update, 5 to delete, 6 to change the search structure and 0 to exit. Writes update all three indexes for this session. The source CSV remains unchanged.

Each record contains a unique registration ID from 100001 to 200000, an owner, a vehicle name and a model year. The generator shuffles IDs with seed 42. The C runtime can affect the order. See [sample records](data_scripts/sample.csv).

## Reproduce the measurements

```sh
./vehicle --benchmark
./vehicle --stress
```

Each command launches 12 independent workers covering three structures and four input sizes. Workers on the same dataset size load identical CSV prefixes. The steady clock measures elapsed milliseconds. Peak resident memory includes the input array, the index and the worker's buffers. One MB is 1,000,000 bytes. Each successful run replaces its corresponding log.

- [Timing results](benchmarks/timing.csv) include construction, 1,000 successful searches, 50 range counts and 200 operations per edit type. Parsing and printing are outside the timers.
- [Stress results](benchmarks/stress.csv) cover 1,000 rounds of 12 operations each. Each round performs five hits, one miss, one range count, one insert, one update, a read-back, one deletion and a check for absence. Timing includes in-loop checks and excludes initial construction.

## Mac results

Apple M1 · 8 GiB RAM · macOS 27.3 · clang++ with -O2. Results are single observations from commit 7454ce6. Times are totals per batch.

| Records | Linked list (ms) | BST (ms) | AVL (ms) |
|---:|---:|---:|---:|
| 10,000 | 117.456 | 0.700 | 0.579 |
| 25,000 | 254.838 | 0.998 | 0.660 |
| 50,000 | 530.914 | 1.282 | 0.966 |
| 100,000 | 1055.625 | 2.924 | 1.815 |

![Mixed operations, stress memory, build and lookup times](benchmarks/comparison.png)

At 100,000 records the AVL tree completed the mixed workload in 1.815 ms with a peak of 17.727 MB. The BST took 2.924 ms and peaked at 16.089 MB. The list took 1055.625 ms and peaked at 16.105 MB.

AVL had the lowest mixed time at all four sizes. Its rotations keep lookup paths logarithmic. The linked list built fastest by prepending trusted unique keys, but its linear scans made it slowest for the mixed workload. The BST had the fastest new-ID insertion batch at 100,000 records. Sorted input can turn it into a chain. The two query plots use logarithmic scales because the list and tree results differ by orders of magnitude.

## Layout and assistance

- src/ contains the three indexes, vehicle model, CSV loader and CLI.
- data_scripts/ contains the generator and sample data.
- benchmarks/ contains the exported CSVs and graph.

The data is synthetic. OpenAI ChatGPT and Codex assisted with implementation, testing, analysis, plots and documentation.
