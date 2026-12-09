
#include <iostream>
#include <string>
#include "../include/LFUCache.h"

using namespace std;

int main()
{
    LFUCache<int, string> cache(3);

    cache.put(1, "Apple");
    cache.put(2, "Banana");
    cache.put(3, "Orange");

    string value;

    cout << "Initial LFU Cache: ";
    cache.display();

    cache.get(1, value);
    cache.get(1, value);
    cache.get(2, value);

    cout << "\nAfter accessing Apple twice and Banana once: ";
    cache.display();

    cache.put(4, "Mango");

    cout << "\nAfter inserting Mango: ";
    cache.display();

    cout << "\nChecking evicted item:" << endl;

    if (cache.get(3, value))
        cout << "Orange found: " << value << endl;
    else
        cout << "Orange was evicted!" << endl;

    cout << "Cache Size: " << cache.getSize() << endl;

    return 0;
}
