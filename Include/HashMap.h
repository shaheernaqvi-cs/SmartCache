
#ifndef HASHMAP_H
#define HASHMAP_H

#include <iostream>
#include <functional>
#include <cstddef>

template <typename K, typename V>
class HashMap
{
private:

    struct HashNode
    {
        K key;
        V value;
        HashNode* next;

        HashNode(K k, V v)
        {
            key = k;
            value = v;
            next = nullptr;
        }
    };

    HashNode** buckets;
    int bucketCount;

    int hashFunction(const K& key) const
    {
        return std::hash<K>{}(key) % bucketCount;
    }

public:

    HashMap(int size = 101)
    {
        bucketCount = size;
        buckets = new HashNode*[bucketCount];

        for (int i = 0; i < bucketCount; i++)
        {
            buckets[i] = nullptr;
        }
    }

    ~HashMap()
    {
        for (int i = 0; i < bucketCount; i++)
        {
            HashNode* current = buckets[i];

            while (current != nullptr)
            {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
        }

        delete[] buckets;
    }

    void insert(const K& key, const V& value)
    {
        int index = hashFunction(key);

        HashNode* current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                current->value = value;
                return;
            }

            current = current->next;
        }

        HashNode* newNode = new HashNode(key, value);

        newNode->next = buckets[index];
        buckets[index] = newNode;
    }

    bool get(const K& key, V& value) const
    {
        int index = hashFunction(key);

        HashNode* current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                value = current->value;
                return true;
            }

            current = current->next;
        }

        return false;
    }

    bool remove(const K& key)
    {
        int index = hashFunction(key);

        HashNode* current = buckets[index];
        HashNode* previous = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (previous == nullptr)
                {
                    buckets[index] = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                delete current;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }
};

#endif
