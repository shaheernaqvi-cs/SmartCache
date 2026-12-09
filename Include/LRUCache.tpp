
#ifndef LRUCACHE_TPP
#define LRUCACHE_TPP
#include "LRUCache.h"
template <typename K, typename V>
LRUCache<K, V>::LRUCache(int cap)
    : capacity(cap), currentSize(0),
      head(nullptr), tail(nullptr), cache(101)
{
    if (capacity <= 0)
    {
        throw std::invalid_argument("Capacity must be positive");
    }
}
template <typename K, typename V>
LRUCache<K, V>::~LRUCache()
{
    Node *current = head;

    while (current != nullptr)
    {
        Node *temp = current;
        current = current->next;
        delete temp;
    }
}
template <typename K, typename V>
void LRUCache<K, V>::removeNode(
    typename LRUCache<K, V>::Node *node)
{
    if (node == nullptr)
        return;

    if (node == head)
        head = node->next;

    if (node == tail)
        tail = node->prev;

    if (node->prev != nullptr)
        node->prev->next = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;

    node->prev = nullptr;
    node->next = nullptr;
}
template <typename K, typename V>
void LRUCache<K, V>::insertAtFront(
    typename LRUCache<K, V>::Node *node)
{
    node->prev = nullptr;
    node->next = head;

    if (head != nullptr)
        head->prev = node;

    head = node;

    if (tail == nullptr)
        tail = node;
}
template <typename K, typename V>
void LRUCache<K, V>::moveToFront(
    typename LRUCache<K, V>::Node *node)
{
    if (node == head)
        return;

    removeNode(node);
    insertAtFront(node);
}
template <typename K, typename V>
bool LRUCache<K, V>::get(const K& key, V& value)
{
    Node* node = nullptr;

    if (!cache.get(key, node))
    {
        return false;
    }

    value = node->value;

    moveToFront(node);

    return true;
}
template <typename K, typename V>
void LRUCache<K, V>::put(const K& key, const V& value)
{
    Node* node = nullptr;

    if (cache.get(key, node))
    {
        node->value = value;
        moveToFront(node);
        return;
    }

    if (currentSize == capacity)
    {
        cache.remove(tail->key);

        Node* temp = tail;

        removeNode(tail);

        delete temp;

        currentSize--;
    }

    Node* newNode = new Node(key, value);

    insertAtFront(newNode);

    cache.insert(key, newNode);

    currentSize++;
}
template <typename K, typename V>
int LRUCache<K, V>::getSize() const
{
    return currentSize;
}
template <typename K, typename V>
int LRUCache<K, V>::getCapacity() const
{
    return capacity;
}
template <typename K, typename V>
void LRUCache<K, V>::display()
{
    Node* current = head;

    while (current != nullptr)
    {
        std::cout << "[" << current->key
                  << " : " << current->value << "] ";

        current = current->next;
    }

    std::cout << std::endl;
}

#endif
