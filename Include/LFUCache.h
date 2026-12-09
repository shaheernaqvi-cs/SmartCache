
#ifndef LFUCACHE_H
#define LFUCACHE_H

#include <iostream>
#include <stdexcept>
#include "HashMap.h"

template <typename K, typename V>
class LFUCache
{
private:

    struct Node
    {
        K key;
        V value;
        int frequency;

        Node* prev;
        Node* next;

        Node(K k, V v)
        {
            key = k;
            value = v;
            frequency = 1;
            prev = nullptr;
            next = nullptr;
        }
    };

    struct FrequencyList
    {
        Node* head;
        Node* tail;

        FrequencyList* prevAll;
        FrequencyList* nextAll;

        FrequencyList()
        {
            head = nullptr;
            tail = nullptr;
            prevAll = nullptr;
            nextAll = nullptr;
        }
    };

    int capacity;
    int currentSize;
    int minFrequency;

    HashMap<K, Node*> cache;
    HashMap<int, FrequencyList*> frequencyMap;

    FrequencyList* allLists;

    FrequencyList* getOrCreateList(int frequency);

    void addToFront(FrequencyList* list, Node* node);
    void removeNode(FrequencyList* list, Node* node);
    void removeFrequencyList(int frequency, FrequencyList* list);

    void updateFrequency(Node* node);

public:

    LFUCache(int cap);
    ~LFUCache();

    bool get(const K& key, V& value);
    void put(const K& key, const V& value);

    void display();

    int getCapacity() const;
    int getSize() const;
};

#include "LFUCache.tpp"

#endif
