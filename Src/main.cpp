
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <limits>

#include "Simulator.h"
#include "LRUCache.h"
#include "FIFOCache.h"
#include "MRUCache.h"
#include "LFUCache.h"

using namespace std;


void exportCSV(
    CacheStats lru,
    CacheStats fifo,
    CacheStats mru,
    CacheStats lfu,
    int capacity,
    int totalRequests)
{
    ofstream file("output/benchmark.csv");

    if (!file.is_open())
    {
        cout << "Error: Could not create benchmark.csv" << endl;
        return;
    }

    file << "Algorithm,Capacity,Total Requests,Hits,Misses,"
         << "Evictions,Hit Ratio,Miss Ratio,Utilization,Execution Time (ms)\n";

    file << "LRU," << capacity << "," << totalRequests << ","
         << lru.hits << "," << lru.misses << ","
         << lru.evictions << "," << lru.hitRatio << ","
         << lru.missRatio << "," << lru.utilization << ","
         << lru.executionTime << "\n";

    file << "FIFO," << capacity << "," << totalRequests << ","
         << fifo.hits << "," << fifo.misses << ","
         << fifo.evictions << "," << fifo.hitRatio << ","
         << fifo.missRatio << "," << fifo.utilization << ","
         << fifo.executionTime << "\n";

    file << "MRU," << capacity << "," << totalRequests << ","
         << mru.hits << "," << mru.misses << ","
         << mru.evictions << "," << mru.hitRatio << ","
         << mru.missRatio << "," << mru.utilization << ","
         << mru.executionTime << "\n";

    file << "LFU," << capacity << "," << totalRequests << ","
         << lfu.hits << "," << lfu.misses << ","
         << lfu.evictions << "," << lfu.hitRatio << ","
         << lfu.missRatio << "," << lfu.utilization << ","
         << lfu.executionTime << "\n";

    file.close();

    cout << "\nBenchmark results saved to output/benchmark.csv" << endl;
}


bool loadInputFile(
    const string& filename,
    int& capacity,
    vector<Request>& requests)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Cannot open input file!" << endl;
        return false;
    }

    if (!(file >> capacity) || capacity <= 0)
    {
        cout << "Error: Invalid cache capacity!" << endl;
        return false;
    }

    int key;
    string value;

    while (file >> key >> value)
    {
        requests.push_back({key, value});
    }

    if (requests.empty())
    {
        cout << "Error: No requests found in input file!" << endl;
        return false;
    }

    file.close();

    return true;
}


void displayStats(string name, CacheStats stats)
{
    cout << left << setw(12) << name
         << setw(10) << stats.hits
         << setw(10) << stats.misses
         << setw(12) << stats.evictions
         << setw(12) << fixed << setprecision(2) << stats.hitRatio
         << setw(12) << stats.missRatio
         << setw(12) << stats.utilization
         << setw(12) << stats.executionTime
         << endl;
}


void displayStatsHeader()
{
    cout << "\n========== PERFORMANCE COMPARISON ==========\n\n";

    cout << left << setw(12) << "Algorithm"
         << setw(10) << "Hits"
         << setw(10) << "Misses"
         << setw(12) << "Evictions"
         << setw(12) << "Hit Ratio%"
         << setw(12) << "Miss Ratio%"
         << setw(12) << "Usage%"
         << setw(12) << "Time(ms)"
         << endl;

    cout << string(90, '-') << endl;
}


void displayMenu()
{
    cout << "\n========================================\n";
    cout << "       SMARTCACHE MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    cout << "1. Run All Cache Algorithms\n";
    cout << "2. Run LRU Cache\n";
    cout << "3. Run FIFO Cache\n";
    cout << "4. Run MRU Cache\n";
    cout << "5. Run LFU Cache\n";
    cout << "6. Change Cache Capacity\n";
    cout << "7. Display Performance Comparison\n";
    cout << "8. Export Results to CSV\n";
    cout << "9. Exit\n";

    cout << "========================================\n";
    cout << "Enter your choice: ";
}


int main()
{
    int capacity;
    vector<Request> requests;

    if (!loadInputFile("data/input.txt", capacity, requests))
    {
        return 1;
    }

    CacheSimulator simulator;

    CacheStats lruStats;
    CacheStats fifoStats;
    CacheStats mruStats;
    CacheStats lfuStats;

    bool lruDone = false;
    bool fifoDone = false;
    bool mruDone = false;
    bool lfuDone = false;

    int choice;

    cout << "\nInput file loaded successfully!";
    cout << "\nCache Capacity: " << capacity;
    cout << "\nTotal Requests: " << requests.size() << endl;

    while (true)
    {
        displayMenu();

        if (!(cin >> choice))
        {
            cout << "\nInvalid input! Enter a number from 1 to 9.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                cout << "\nRunning all cache algorithms...\n";

                LRUCache<int, string> lruCache(capacity);
                FIFOCache<int, string> fifoCache(capacity);
                MRUCache<int, string> mruCache(capacity);
                LFUCache<int, string> lfuCache(capacity);

                lruStats = simulator.run(lruCache, requests);
                fifoStats = simulator.run(fifoCache, requests);
                mruStats = simulator.run(mruCache, requests);
                lfuStats = simulator.run(lfuCache, requests);

                lruDone = true;
                fifoDone = true;
                mruDone = true;
                lfuDone = true;

                displayStatsHeader();

                displayStats("LRU", lruStats);
                displayStats("FIFO", fifoStats);
                displayStats("MRU", mruStats);
                displayStats("LFU", lfuStats);

                cout << "\n========== FINAL CACHE STATES ==========\n";

                cout << "\nLRU: ";
                lruCache.display();

                cout << "\nFIFO: ";
                fifoCache.display();

                cout << "\nMRU: ";
                mruCache.display();

                cout << "\nLFU: ";
                lfuCache.display();

                break;
            }

            case 2:
            {
                cout << "\nRunning LRU Cache...\n";

                LRUCache<int, string> cache(capacity);
                lruStats = simulator.run(cache, requests);
                lruDone = true;

                displayStatsHeader();
                displayStats("LRU", lruStats);

                cout << "\nFinal LRU Cache State:\n";
                cache.display();

                break;
            }

            case 3:
            {
                cout << "\nRunning FIFO Cache...\n";

                FIFOCache<int, string> cache(capacity);
                fifoStats = simulator.run(cache, requests);
                fifoDone = true;

                displayStatsHeader();
                displayStats("FIFO", fifoStats);

                cout << "\nFinal FIFO Cache State:\n";
                cache.display();

                break;
            }

            case 4:
            {
                cout << "\nRunning MRU Cache...\n";

                MRUCache<int, string> cache(capacity);
                mruStats = simulator.run(cache, requests);
                mruDone = true;

                displayStatsHeader();
                displayStats("MRU", mruStats);

                cout << "\nFinal MRU Cache State:\n";
                cache.display();

                break;
            }

            case 5:
            {
                cout << "\nRunning LFU Cache...\n";

                LFUCache<int, string> cache(capacity);
                lfuStats = simulator.run(cache, requests);
                lfuDone = true;

                displayStatsHeader();
                displayStats("LFU", lfuStats);

                cout << "\nFinal LFU Cache State:\n";
                cache.display();

                break;
            }

            case 6:
            {
                int newCapacity;

                cout << "\nCurrent Capacity: " << capacity;
                cout << "\nEnter New Capacity: ";

                if (!(cin >> newCapacity) || newCapacity <= 0)
                {
                    cout << "Invalid capacity! Please enter a positive number.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                capacity = newCapacity;

                lruDone = false;
                fifoDone = false;
                mruDone = false;
                lfuDone = false;

                cout << "\nCache capacity changed to "
                     << capacity << " successfully!\n";

                cout << "Run the algorithms again to generate new results.\n";

                break;
            }

            case 7:
            {
                if (lruDone && fifoDone && mruDone && lfuDone)
                {
                    displayStatsHeader();

                    displayStats("LRU", lruStats);
                    displayStats("FIFO", fifoStats);
                    displayStats("MRU", mruStats);
                    displayStats("LFU", lfuStats);
                }
                else
                {
                    cout << "\nComplete results are not available.\n";
                    cout << "Run option 1 or run all four algorithms individually first.\n";
                }

                break;
            }

            case 8:
            {
                if (lruDone && fifoDone && mruDone && lfuDone)
                {
                    exportCSV(
                        lruStats,
                        fifoStats,
                        mruStats,
                        lfuStats,
                        capacity,
                        requests.size()
                    );
                }
                else
                {
                    cout << "\nCannot export complete comparison results.\n";
                    cout << "Run option 1 or run all four algorithms individually first.\n";
                }

                break;
            }

            case 9:
            {
                cout << "\nThank you for using SmartCache!\n";
                return 0;
            }

            default:
            {
                cout << "\nInvalid choice! Please select 1-9.\n";
            }
        }
    }

    return 0;
}
