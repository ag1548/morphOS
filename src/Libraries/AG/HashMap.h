#pragma once

/*

FIXME: Keys are hard-coded to String. Make them general.

*/

#include <AG/LinkedList.h>
#include <AG/String.h>
#include <Console.h>

namespace AG {

namespace {

// https://stackoverflow.com/questions/664014/what-integer-hash-function-are-good-that-accepts-an-integer-hash-key
inline unsigned int hash(unsigned int val) {
    val = ((val >> 16) ^ val) * 0x45d9f3b;
    val = ((val >> 16) ^ val) * 0x45d9f3b;
    return (val >> 16) ^ val;
}

} // namespace

template<class V>
class HashMap {
public:
    HashMap();
    ~HashMap();

    // FIXME; TODO
    HashMap(const HashMap &other)            = delete;
    HashMap &operator=(const HashMap &other) = delete;
    HashMap(HashMap &&other)                 = delete;
    HashMap &operator=(HashMap &&other)      = delete;

    void set(String, V);
    V    get(String) const;

    V operator[](String) const;

private:
    LinkedList<V> *lists;
};

template<class V>
HashMap<V>::HashMap()
    : lists(new LinkedList<V>[5]) {
    // Console::printf("%x\n", hash(1234));
}

template<class V>
HashMap<V>::~HashMap() {
    if (lists) {
        delete[] lists;
    }
}

template<class V>
void HashMap<V>::set(String, V) {
}

template<class V>
V HashMap<V>::get(String key) const {
    return (*this)[key];
}

///////////////////////////////////////////////////////////////
// This is just here for Apps.h

inline int SomeDefaultFunction() {
    Console::printf("This is the 'default' app output!\n");
    Console::update_text_cursor();
    return 0;
}

template<class V>
V HashMap<V>::operator[](String) const {
    return &SomeDefaultFunction;
}

//
///////////////////////////////////////////////////////////////

} // namespace AG

using AG::HashMap;
