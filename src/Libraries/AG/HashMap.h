#pragma once

#include <Console.h>

template<class K, class V>
class HashMap {
public:
    HashMap();
    ~HashMap();

    void set(K, V);

    V operator[](K) const;

private:
};

template<class K, class V>
HashMap<K, V>::HashMap() {
}

template<class K, class V>
HashMap<K, V>::~HashMap() {
}

template<class K, class V>
void HashMap<K, V>::set(K, V) {
}

///////////////////////////////////////////////////////////////
// This is just here for Apps.h

inline int SomeDefaultFunction() {
    Console::printf("This is the 'default' app output!\n");
    Console::update_text_cursor();
    return 0;
}

template<class K, class V>
V HashMap<K, V>::operator[](K) const {
    return &SomeDefaultFunction;
}

//
///////////////////////////////////////////////////////////////
