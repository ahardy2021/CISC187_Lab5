//
// Created by hardy on 3/3/2026.
//

#ifndef UNTITLED_HASHTABLE_HPP
#define UNTITLED_HASHTABLE_HPP

#include <vector>
#include <list>
#include <string>
#include <optional> // because we're using optionals for canonical interpretation

using namespace std;



template<typename K, typename V, size_t (*hash) (const K&) = std::hash<K>::operator()>
class MyHashTable {
private:
    vector<list<pair<const K, V>>*> table;
    size_t currentSize;
    size_t capacity;
    size_t collisionCount;

    constexpr void rehash();

    void resize(size_t newSize);

    [[nodiscard]] constexpr size_t getIndex(const K&) const;

    [[nodiscard]] list<pair<const K, V>>* getBucket(const K&) const;
    // because size_t is CORRECT for array indexing
public:
    explicit MyHashTable(size_t size = 11);

    bool insert(const K& key, V value);

    ///
    /// @param key Key to be searched for
    /// @return Entry that was removed. Take care to avoid memory leaks.
    [[nodiscard]] optional<pair<K, V>> remove(const K& key);

    optional<V> search(const K& key) const;

    // clang-tidy is insisting that the following be marked with [[nodiscard]].
    // however, i don't think this is good practice.
    // i think that the rules for applying [[nodiscard]] on existing APIs are more correct,
    // because it can help you identify memory leaks before they happen, if the developer cares
    // enough to use a descriptor like [[nodiscard]] in the first place.
    // in that regard, overuse is actively detrimental, as it creates confusion among developers
    // who might intentionally be disregarding these functions. they are marked as const, they are non-
    // mutating, and return a value; i think that's all that needs to be said about them.
    constexpr double loadFactor() const {return static_cast<double>(collisionCount) / static_cast<double>(capacity);}
    int size() const;
    constexpr bool isEmpty() const;
    void printTable() const;
    friend int main();
};

// class StringIntTable : public HashTable<string, int, stringHasher> {
// };

// size_t stringHasher(const string &key) {
//     constexpr size_t prime = 31;
//     size_t hash = 0;
//
//     for (const char c : key) {
//         hash = hash * prime + c;
//     }
//
//     return hash;
// }

#include "main.hpp" // REQUIRED.
// C++ templates are legitimately the worst thing i've ever worked with
#endif //UNTITLED_HASHTABLE_HPP