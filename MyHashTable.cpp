//
// Created by hardy on 3/3/2026.
//

#include "MyHashTable.hpp"

#include <iostream>
#include <ostream>



template<typename K, typename V, size_t(*hash)(const K&)>
MyHashTable<K, V, hash>::MyHashTable(size_t size) :
table(vector<list<pair<const K,V>>*>(size)),
currentSize(0),
capacity(size),
collisionCount(0) {
    for (int i = 0; i < size; i++) {
        table[i] = new list<pair<const K,V>>();
    }
}

template<typename K, typename V, size_t(*hash)(const K&)>
constexpr size_t MyHashTable<K, V, hash>::getIndex(const K& key) const {
    return hash(key) % capacity;
}

template<typename K, typename V, size_t(*hash)(const K&)>
list<pair<const K, V> >* MyHashTable<K, V, hash>::getBucket(const K& key) const {
    return table[getIndex(key)];
}

template<typename K, typename V, size_t(*hash)(const K&)>
void MyHashTable<K, V, hash>::resize(const size_t newSize) {
    capacity = newSize;
    collisionCount = 0;
    auto newTable = vector<list<pair<const K,V>>*>(newSize);
    // for (list<pair<const K,V>> &newBucket : newTable) {
    //     newBucket = new list<pair<K,V>>();
    // }
    for (size_t i = 0; i < newSize; i++) {
        newTable[i] = new list<pair<const K,V>>();
    }
    for (const list<pair<const K,V>> *bucket : table) {
        for (const pair<const K,V> entry : *bucket) {
            auto newBucket = newTable[getIndex(entry.first)];

            if (newBucket->size() > 0) collisionCount++;
            newBucket->push_back(entry);
        }
    }
    table = newTable;
    if (loadFactor() > 0.75) {return resize(newSize * 2);}
}

template<typename K, typename V, size_t(*hash)(const K&)>
constexpr void MyHashTable<K, V, hash>::rehash() {
    return resize(capacity); // this does literally nothing but whatever
}

template<typename K, typename V, size_t(*hash)(const K&)>
bool MyHashTable<K, V, hash>::insert(const K& key, V value) {
    list<pair<const K,V>> *bucket = getBucket(key);
    if (bucket == nullptr) {
        cout << "oops :3";
        bucket = new list<pair<const K,V>>();
        // since i don't init earlier
    }
    for (pair<const K,V> entry : *bucket) {
        if (entry.first == key) {
            cout << "Attemped insert duplicate keys " << key << " " << entry.first
                << " values " << value << " " << entry.second << endl;
            return false;
        }
    }
    bucket->push_back({key, value});
    currentSize++;
    if (bucket->size() > 1) collisionCount++;
    if (loadFactor() > 0.75) {
        resize(capacity * 2);
        // just double it idrc
    }
    return true;
}

template<typename K, typename V, size_t(*hash)(const K &)>
optional<pair<K, V> > MyHashTable<K, V, hash>::remove(const K& key) {
    auto bucket = getBucket(key);
    for (auto iter = bucket->begin(); iter != bucket->end(); ++iter) {
        if (iter->first == key) {
            auto entry = *iter;
            bucket->erase(iter); // this can cause memory leaks. you deal with it
            return entry;
        }
    }
    return optional<pair<const K, V>>(); // no value
}

template<typename K, typename V, size_t(*hash)(const K &)>
constexpr bool MyHashTable<K, V, hash>::isEmpty() const {
    return currentSize == 0;
}

// template<typename K, typename V, size_t(*hash)(const K& )>
// constexpr double HashTable<K, V, hash>::loadFactor() const {
//     return static_cast<double>(collisionCount) / static_cast<double>(capacity);
//     // this isn't actually correct but it's a decent approximation of the additional work required
//     // so it gives the same result. i don't really care
// }

template<typename K, typename V, size_t(*hash)(const K& )>
void MyHashTable<K, V, hash>::printTable() const {
    for (list<pair<const K,V>> *bucket : table) {
        for (pair<const K,V> entry : *bucket) {
            cout << entry.first << ": " << entry.second << endl;
        }
    }
}

template<typename K, typename V, size_t(*hash)(const K& )>
optional<V> MyHashTable<K, V, hash>::search(const K& key) const {
    auto bucket = getBucket(key);
    for (auto entry : *bucket) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    return optional<V>();
}

template<typename K, typename V, size_t(*hash)(const K &)>
int MyHashTable<K, V, hash>::size() const {
    return currentSize;
}

// class HashTable {
// private:
//     vector<list<pair<const K, V>>> table;
//     size_t currentSize;
//     size_t capacity;
//     size_t collisionCount;
//
//     void rehash();
//
//     void resize(size_t newSize);
//     // because size_t is CORRECT for array indexing
// public:
//     HashTable(size_t size = 11);
//
//     bool insert(K&& key, V value);
//
//     optional<pair<const K, V>> remove(K&& key);
//
//     optional<V&> search(K&& key) const;
//
//     double loadFactor() const;
//     int size() const;
//     bool isEmpty() const;
//     void printTable() const;
// };