
#include <iostream>
#include "../include/LRUCache.h"

using namespace std;

int main()
{
    LRUCache<int, string> cache(3);

    cache.put(1, "Apple");
    cache.put(2, "Banana");
    cache.put(3, "Orange");

    cout << "Initial Cache: ";
    cache.display();

    string value;

    if (cache.get(1, value))
        cout << "Accessed: " << value << endl;

    cout << "After accessing key 1: ";
    cache.display();

    cache.put(4, "Mango");

    cout << "After inserting key 4: ";
    cache.display();

    cout << "Cache Size: " << cache.getSize() << endl;
    cout << "Cache Capacity: " << cache.getCapacity() << endl;

    if (cache.get(2, value))
        cout << "Key 2 found: " << value << endl;
    else
        cout << "Key 2 was evicted!" << endl;

    // Test 1: Update an existing key
cout << "\n--- Update Test ---" << endl;

cache.put(1, "Pineapple");
cache.display();

// Test 2: key that does not exist
cout << "\n--- Cache Miss Test ---" << endl;

if (cache.get(99, value))
    cout << "Key found: " << value << endl;
else
    cout << "Key 99 not found!" << endl;

// Test 3: Cache with capacity 1
cout << "\n--- Capacity 1 Test ---" << endl;

LRUCache<int, string> smallCache(1);

smallCache.put(10, "First");
smallCache.put(20, "Second");

smallCache.display();

// Test 4: Invalid capacity
cout << "\n--- Invalid Capacity Test ---" << endl;

try
{
    LRUCache<int, string> invalidCache(0);
}
catch (const invalid_argument& e)
{
    cout << e.what() << endl;
}

    return 0;
}
