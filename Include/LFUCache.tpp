
#ifndef LFUCACHE_TPP
#define LFUCACHE_TPP

#include "LFUCache.h"

template <typename K, typename V>
LFUCache<K, V>::LFUCache(int cap)
    : capacity(cap),
      currentSize(0),
      minFrequency(0),
      cache(101),
      frequencyMap(101),
      allLists(nullptr)
{
    if (capacity <= 0)
    {
        throw std::invalid_argument("Capacity must be positive");
    }
}

template <typename K, typename V>
LFUCache<K, V>::~LFUCache()
{
    FrequencyList* list = allLists;

    while (list != nullptr)
    {
        FrequencyList* nextList = list->nextAll;

        Node* current = list->head;

        while (current != nullptr)
        {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        delete list;
        list = nextList;
    }
}

template <typename K, typename V>
typename LFUCache<K, V>::FrequencyList*
LFUCache<K, V>::getOrCreateList(int frequency)
{
    FrequencyList* list = nullptr;

    if (frequencyMap.get(frequency, list))
    {
        return list;
    }

    list = new FrequencyList();

    list->nextAll = allLists;

    if (allLists != nullptr)
    {
        allLists->prevAll = list;
    }

    allLists = list;

    frequencyMap.insert(frequency, list);

    return list;
}

template <typename K, typename V>
void LFUCache<K, V>::addToFront(FrequencyList* list, Node* node)
{
    node->prev = nullptr;
    node->next = list->head;

    if (list->head != nullptr)
    {
        list->head->prev = node;
    }

    list->head = node;

    if (list->tail == nullptr)
    {
        list->tail = node;
    }
}

template <typename K, typename V>
void LFUCache<K, V>::removeNode(FrequencyList* list, Node* node)
{
    if (node->prev != nullptr)
    {
        node->prev->next = node->next;
    }
    else
    {
        list->head = node->next;
    }

    if (node->next != nullptr)
    {
        node->next->prev = node->prev;
    }
    else
    {
        list->tail = node->prev;
    }

    node->prev = nullptr;
    node->next = nullptr;
}

template <typename K, typename V>
void LFUCache<K, V>::removeFrequencyList(
    int frequency, FrequencyList* list)
{
    frequencyMap.remove(frequency);

    if (list->prevAll != nullptr)
    {
        list->prevAll->nextAll = list->nextAll;
    }
    else
    {
        allLists = list->nextAll;
    }

    if (list->nextAll != nullptr)
    {
        list->nextAll->prevAll = list->prevAll;
    }

    delete list;
}

template <typename K, typename V>
void LFUCache<K, V>::updateFrequency(Node* node)
{
    int oldFrequency = node->frequency;

    FrequencyList* oldList = nullptr;

    frequencyMap.get(oldFrequency, oldList);

    removeNode(oldList, node);

    if (oldList->head == nullptr)
    {
        removeFrequencyList(oldFrequency, oldList);

        if (minFrequency == oldFrequency)
        {
            minFrequency++;
        }
    }

    node->frequency++;

    FrequencyList* newList = getOrCreateList(node->frequency);

    addToFront(newList, node);
}

template <typename K, typename V>
bool LFUCache<K, V>::get(const K& key, V& value)
{
    Node* node = nullptr;

    if (!cache.get(key, node))
    {
        return false;
    }

    value = node->value;

    updateFrequency(node);

    return true;
}

template <typename K, typename V>
void LFUCache<K, V>::put(const K& key, const V& value)
{
    Node* node = nullptr;

    // Update existing key
    if (cache.get(key, node))
    {
        node->value = value;
        updateFrequency(node);
        return;
    }

    // Evict LFU item when cache is full
    if (currentSize == capacity)
    {
        FrequencyList* list = nullptr;

        frequencyMap.get(minFrequency, list);

        Node* victim = list->tail;

        cache.remove(victim->key);

        removeNode(list, victim);

        if (list->head == nullptr)
        {
            removeFrequencyList(minFrequency, list);
        }

        delete victim;

        currentSize--;
    }

    // Insert new item with frequency 1
    Node* newNode = new Node(key, value);

    FrequencyList* list = getOrCreateList(1);

    addToFront(list, newNode);

    cache.insert(key, newNode);

    currentSize++;

    minFrequency = 1;
}

template <typename K, typename V>
void LFUCache<K, V>::display()
{
    FrequencyList* list = allLists;

    while (list != nullptr)
    {
        Node* current = list->head;

        while (current != nullptr)
        {
            std::cout << "["
                      << current->key
                      << " : "
                      << current->value
                      << " | Freq: "
                      << current->frequency
                      << "] ";

            current = current->next;
        }

        list = list->nextAll;
    }

    std::cout << std::endl;
}

template <typename K, typename V>
int LFUCache<K, V>::getSize() const
{
    return currentSize;
}

template <typename K, typename V>
int LFUCache<K, V>::getCapacity() const
{
    return capacity;
}

#endif
