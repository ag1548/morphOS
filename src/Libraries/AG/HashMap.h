#pragma once

/*

FIXME: Keys are hard-coded to String. Make them general.

*/

#include <AG/String.h>
#include <Console.h>

namespace AG {

template<class V>
class HashMap {
public:
    HashMap();
    ~HashMap();

    void set(String, V);
    V    get(String) const;

    V operator[](String) const;

private:
};

template<class V>
HashMap<V>::HashMap() {
}

template<class V>
HashMap<V>::~HashMap() {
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
