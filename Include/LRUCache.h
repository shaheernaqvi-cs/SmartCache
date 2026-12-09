
#ifndef LRUCACHE_H
#define LRUCACHE_H

#include <iostream>
#include <stdexcept>
#include "HashMap.h"

template <typename K, typename V>
class LRUCache
{
private:

    struct Node
    {
        K key;
        V value;

        Node* prev;
        Node* next;

        Node(K k, V v)
        {
            key = k;
            value = v;
            prev = nullptr;
            next = nullptr;
        }
    };

    int capacity;
    int currentSize;

    Node* head;
    Node* tail;

    HashMap<K, Node*> cache;

    void removeNode(Node* node);
    void insertAtFront(Node* node);
    void moveToFront(Node* node);

public:

    LRUCache(int cap);
    ~LRUCache();

    bool get(const K& key, V& value);
    void put(const K& key, const V& value);

    void display();

    int getCapacity() const;
    int getSize() const;
};

#include "LRUCache.tpp"

#endif
