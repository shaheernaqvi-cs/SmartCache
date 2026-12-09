
#ifndef FIFOCACHE_TPP
#define FIFOCACHE_TPP

#include "FIFOCache.h"

template <typename K, typename V>
FIFOCache<K, V>::FIFOCache(int cap)
    : capacity(cap), currentSize(0),
      front(nullptr), rear(nullptr), cache(101)
{
    if (capacity <= 0)
    {
        throw std::invalid_argument("Capacity must be positive");
    }
}

template <typename K, typename V>
FIFOCache<K, V>::~FIFOCache()
{
    Node* current = front;

    while (current != nullptr)
    {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
}

template <typename K, typename V>
bool FIFOCache<K, V>::get(const K& key, V& value)
{
    Node* node = nullptr;

    if (!cache.get(key, node))
    {
        return false;
    }

    value = node->value;

    return true;
}

template <typename K, typename V>
void FIFOCache<K, V>::put(const K& key, const V& value)
{
    Node* node = nullptr;

    if (cache.get(key, node))
    {
        node->value = value;
        return;
    }

    if (currentSize == capacity)
    {
        cache.remove(front->key);

        Node* temp = front;

        front = front->next;

        delete temp;

        currentSize--;

        if (front == nullptr)
        {
            rear = nullptr;
        }
    }

    Node* newNode = new Node(key, value);

    if (rear == nullptr)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    cache.insert(key, newNode);

    currentSize++;
}

template <typename K, typename V>
void FIFOCache<K, V>::display()
{
    Node* current = front;

    while (current != nullptr)
    {
        std::cout << "[" << current->key
                  << " : " << current->value << "] ";

        current = current->next;
    }

    std::cout << std::endl;
}

template <typename K, typename V>
int FIFOCache<K, V>::getSize() const
{
    return currentSize;
}

template <typename K, typename V>
int FIFOCache<K, V>::getCapacity() const
{
    return capacity;
}

#endif
