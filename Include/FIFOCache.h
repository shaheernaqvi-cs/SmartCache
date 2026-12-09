
#ifndef FIFOCACHE_H
#define FIFOCACHE_H

#include <iostream>
#include <stdexcept>
#include "HashMap.h"

template <typename K, typename V>
class FIFOCache
{
private:

    struct Node
    {
        K key;
        V value;
        Node* next;

        Node(K k, V v)
        {
            key = k;
            value = v;
            next = nullptr;
        }
    };

    int capacity;
    int currentSize;

    Node* front;
    Node* rear;

    HashMap<K, Node*> cache;

public:

    FIFOCache(int cap);
    ~FIFOCache();

    bool get(const K& key, V& value);
    void put(const K& key, const V& value);

    void display();

    int getCapacity() const;
    int getSize() const;
};

#include "FIFOCache.tpp"

#endif
