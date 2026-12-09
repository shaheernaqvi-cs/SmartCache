
#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <iostream>
#include <vector>
#include <string>
#include <chrono>

struct Request
{
    int key;
    std::string value;
};

struct CacheStats
{
    int hits = 0;
    int misses = 0;
    int evictions = 0;

    double hitRatio = 0;
    double missRatio = 0;
    double utilization = 0;
    double executionTime = 0;
};

class CacheSimulator
{
public:

    template <typename Cache>
    CacheStats run(Cache& cache, const std::vector<Request>& requests)
    {
        CacheStats stats;

        auto start = std::chrono::high_resolution_clock::now();

        for (const Request& request : requests)
        {
            std::string value;

            if (cache.get(request.key, value))
            {
                stats.hits++;
            }
            else
            {
                stats.misses++;

                if (cache.getSize() == cache.getCapacity())
                {
                    stats.evictions++;
                }

                cache.put(request.key, request.value);
            }
        }

        auto end = std::chrono::high_resolution_clock::now();

        stats.executionTime =
            std::chrono::duration<double, std::milli>(end - start).count();

        int totalRequests = stats.hits + stats.misses;

        if (totalRequests > 0)
        {
            stats.hitRatio =
                (static_cast<double>(stats.hits) / totalRequests) * 100;

            stats.missRatio =
                (static_cast<double>(stats.misses) / totalRequests) * 100;
        }

        stats.utilization =
            (static_cast<double>(cache.getSize()) / cache.getCapacity()) * 100;

        return stats;
    }
};

#endif
