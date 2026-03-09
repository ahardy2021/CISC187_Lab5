//
// Created by hardy on 3/8/2026.
//

#ifndef UNTITLED_MAIN_HPP
#define UNTITLED_MAIN_HPP

#include "MyHashTable.hpp"

size_t stringHasher(const string &key);

template class MyHashTable<string, int, stringHasher>;

#endif //UNTITLED_MAIN_HPP