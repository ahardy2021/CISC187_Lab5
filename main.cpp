#include <string>
#include <iostream>
#include "MyHashTable.hpp"
#include "main.hpp"

size_t stringHasher(const string &key) {
    constexpr size_t prime = 31;
    size_t hash = 0;

    for (const char c : key) {
        hash = hash * prime + c;
    }

    return hash;
}

template<int magnitude, char ten, char five, char one> // wish i could use strings but oh well
string intToRomanHelper(unsigned int &i) {
    const int x = i / magnitude;
    i %= magnitude;
    switch (x) {
        case 0:
            return {};
        case 1:
            return {one};
        case 2:
            return {one, one};
        case 3:
            return {one, one, one};
        case 4:
            return {one, five};
        case 5:
            return {five};
        case 6:
            return {five, one};
        case 7:
            return {five, one, one};
        case 8:
            return {five, one, one, one};
        case 9:
            return {one, ten};
        default:
            return {};
    }
}

auto roman_100 = intToRomanHelper<100, 'M', 'D', 'C'>;
auto roman_10 = intToRomanHelper<10, 'C', 'L', 'X'>;
auto roman_1 = intToRomanHelper<1, 'X', 'V', 'I'>;

string intToRoman(unsigned int i) {
    string buf;
    for (int j = (i / 1000); j > 0; j--) {
        // clang i'm sure that if i'm dividing by 1000
        // i will overcome the issues inherent to
        buf += 'M';
    }
    i %= 1000;
    buf += roman_100(i);
    buf += roman_10(i);
    buf += roman_1(i);
    return buf;
}

int main() {
    // what? why are we inserting 100 words? why is there not a list of KVs to use for this, or at least a keylist?
    // ehh, might as well generate them algorithmically.
    auto table = MyHashTable<std::string, int, stringHasher>(10);
    for (int i = 1; i <= 100; i++) {
        table.insert(string (intToRoman(i)), i);
    }

    cout << "Size: " << table.size() << endl;
    cout << "Capacity: " << table.capacity << endl;
    cout << "Load factor: " << table.loadFactor() << endl;
    cout << "Collisions: " << table.collisionCount << endl;

    size_t maxSize = (table.table)[0]->size();
    for (int i = 1; i < table.table.size(); i++) {
        if (maxSize < (table.table)[i]->size()) {
            maxSize = (table.table)[i]->size();
        }
    }

    cout << "Max bucket size: " << maxSize << endl;

    cout << "Average bucket length: " << static_cast<double>(100)/static_cast<double>(table.capacity) << endl;


    auto result = table.search("XLIX");
    if (result) { // bool cast -> has_value. perfect
        cout << "Had entry for XLIX" << endl;
    } else {
        cout << "Did not have entry for XLIX" << endl;
    }

    result = table.search("IL");
    if (result) {
        cout << "Had entry for IL" << endl;
    } else {
        cout << "Did not have entry for IL" << endl;
    }

    // delete table->remove("X").value().first;
    // can't delete basic string? alright then

    table.remove("X"); // it is apparently impossible to delete a string
    table.remove("L"); // that was constructed in the way i did
    table.remove("V"); // you learn something new every day i guess


    // and then... verify correctness?
    if (table.search("L")) {
        cout << "Still has L" << endl;
    } else {
        cout << "Value was deleted" << endl;
    }

    MyHashTable<string, int, stringHasher> table2 = MyHashTable<string, int, stringHasher>();

    for (int i = 0; i < 100; i++) {
        table2.insert("entry_"+to_string(i), i);
    }

    cout << "Total collisions: " << table2.collisionCount << endl;
    maxSize = (table2.table)[0]->size();
    for (int i = 1; i < (table2.table).size(); i++) {
        if (maxSize < (table2.table)[i]->size()) {
            maxSize = (table2.table)[i]->size();
        }
    }
    // i typed max size and then hit tab enter 4 times. thanks clion
    cout << "Max bucket size: " << maxSize << endl;
    cout << "Average bucket size: " << static_cast<double>(100)/static_cast<double>(table2.capacity) << endl;

    // table3 wouldn't end up being meaningfully different than the other two, most likely,
    // since the provided example is too close
}