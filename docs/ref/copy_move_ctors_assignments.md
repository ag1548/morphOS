# Rule of 6

### Constructor

`T()`

### Destructor

`~T()`

### Copy Constructor

`T (const T& other)`

Allocates new resources and duplicates `other`'s data

### Copy Assignment

`T& operator=(const T& other)`

Frees `this`'s current resources, then duplicates `other`'s data

### Move Constructor

`T (T&& other) noexcept`

Steals `other`'s pointers/handles and sets `other` to null

### Move Assignment

`T& operator=(T&& other)`

Frees `this`'s current resources, steals `other`'s, and nulls `other`
