# SmartCache

A C++ simulator that compares four cache eviction policies: LRU, FIFO, MRU and LFU.

## Features
- Templated cache classes with a hand-written HashMap and linked lists
- Hits, misses, evictions, hit ratio and run time for each policy
- Adjustable cache capacity and CSV export

## Run

g++ -std=c++17 -IInclude Src/main.cpp -o smartcache
./smartcache

Run it from the project folder so it can find data/input.txt.

## Sample results (capacity 3, 14 requests)
| Policy | Hits |
|---|---|
| MRU | 4 |
| LFU | 3 |
| LRU | 2 |
| FIFO | 2 |
