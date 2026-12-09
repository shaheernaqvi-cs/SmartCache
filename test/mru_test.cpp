
#include <iostream>
#include <string>
#include "../include/MRUCache.h"

using namespace std;

int main()
{
    MRUCache<int, string> cache(3);

    cache.put(1, "Apple");
    cache.put(2, "Banana");
    cache.put(3, "Orange");

    cout << "Initial MRU Cache: ";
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

    if (cache.get(1, value))
        cout << "Key 1 found: " << value << endl;
    else
        cout << "Key 1 was evicted!" << endl;

    return 0;
}
