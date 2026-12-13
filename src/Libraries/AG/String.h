#pragma once

#ifdef __morphos__

#    include <common.h>
#    include <heap/kmalloc.h>
#    include <string.h>
#    include <sys/types.h>

#else // ifdef CATCH2

#    include <stdexcept>
#    include <string.h>
#    define CRASH(...)     throw std::runtime_error("CRASH")
#    define CRASH_MSG(msg) throw std::runtime_error("CRASH: " msg)

#    define kfree          free
#    define kmalloc        malloc

#endif

/*

See https://en.cppreference.com/cpp/string/basic_string

NOTE: I'm going off of -std=c++17

NOTE: WIP :^)

String str;
String str("asdf");
String str = "asdf";
String str(other_str);
String str = std::move(other_str);
String a(5, 'x');
String b("hello world", 5);
String c(ptr, ptr + n);
String d(other, 2);
String e(other, 2, 4);
String f{'a', 'b', 'c'};
String g(string_view);

*/

namespace AG {

class String {

public:
    String()
        : m_str(nullptr)
        , m_length(0)
        , m_capacity(0) {
    }

    String(char *ptr)
        : m_str(nullptr)
        , m_length(0)
        , m_capacity(0) {

        const unsigned length = strlen(ptr);

        // Reserve space for the physical str representation (as opposed to the logical str representation)
        reserve(length + 1);

        m_length = length;

        // Copy the data over
        for (unsigned int i = 0; i < m_length; i++) {
            m_str[i] = ptr[i];
        }

        // Assign the null terminator
        m_str[m_length] = 0;
    }

    // Allocates new resources and duplicates other's data
    String(const String &other) {
        reserve(other.m_capacity);
        m_length = other.m_length;
        for (unsigned i = 0; i < m_length; i++) {
            m_str[i] = other.m_str[i];
        }
    }

    // Frees this's current resources, then duplicates other's data
    String &operator=(const String &other) {
        if (this != &other) {
            clear();
            reserve(other.m_capacity);
            m_length = other.m_length;
            for (unsigned i = 0; i < m_length; i++) {
                m_str[i] = other.m_str[i];
            }
        }
        return *this;
    }

    String &operator=(char *ptr) {

        if (m_str != ptr) {

            clear();

            const unsigned length = strlen(ptr);

            // Reserve space for the physical str representation (as opposed to the logical str representation)
            reserve(length + 1);

            m_length = length;

            // Copy the data over
            for (unsigned int i = 0; i < m_length; i++) {
                m_str[i] = ptr[i];
            }

            // Assign the null terminator
            m_str[m_length] = 0;
        }
        return *this;
    }

    // Steals other's pointers/handles and sets other to null
    String(String &&other) noexcept {
        m_str      = other.m_str;
        m_length   = other.m_length;
        m_capacity = other.m_capacity;

        other.m_str      = nullptr;
        other.m_length   = 0;
        other.m_capacity = 0;
    }

    // Frees this's current resources, steals other's, and nulls other
    String &operator=(String &&other) noexcept {

        if (this != &other) {
            clear();

            m_str      = other.m_str;
            m_length   = other.m_length;
            m_capacity = other.m_capacity;

            other.m_str      = nullptr;
            other.m_length   = 0;
            other.m_capacity = 0;
        }
        return *this;
    }

    ~String() {
        clear();
    }

    // assign	assign characters to a string

    // get_allocator	returns the associated allocator

    char &at(const unsigned int pos) {
        if (pos >= m_length) {
            CRASH("String::at(const) received `pos` out-of-bounds: [%x]\n", pos);
        }
        return m_str[pos];
    }
    const char &at(const unsigned int pos) const {
        if (pos >= m_length) {
            CRASH("String::at(const) received `pos` out-of-bounds: [%x]\n", pos);
        }
        return m_str[pos];
    }

    char       &operator[](const unsigned int pos) { return m_str[pos]; }
    const char &operator[](const unsigned int pos) const { return m_str[pos]; }

    char &front() {
        if (!m_length) {
            CRASH("String::front received `pos` out-of-bounds\n");
        }
        return m_str[0];
    }
    const char &front() const {
        if (!m_length) {
            CRASH("String::front(const) received `pos` out-of-bounds\n");
        }
        return m_str[0];
    }

    char &back() {
        if (!m_length) {
            CRASH("String::back received `pos` out-of-bounds\n");
        }
        return m_str[m_length - 1];
    }
    const char &back() const {
        if (!m_length) {
            CRASH("String::back(const) received `pos` out-of-bounds\n");
        }
        return m_str[m_length - 1];
    }

    char       *data() { return m_str; }
    const char *data() const { return m_str; }

    // FIXME: operator basic_string_view	returns a non-modifiable basic_string_view into the entire string

    bool         empty() { return !m_length; }
    unsigned int size() { return m_length; }

    // FIXME: max_size	returns the maximum number of characters

    void reserve(const unsigned int new_cap) {

        if (new_cap <= m_capacity) {
            return;
        }

        // Allocate new space
        char *new_str = static_cast<char *>(kmalloc(sizeof(char) * new_cap));

        // Copy existing data
        for (unsigned int i = 0; i < m_length; i++) {
            new_str[i] = m_str[i];
        }

        // Deallocate old data
        if (m_str) {
            kfree(m_str);
            m_str = nullptr;
        }

        // Point to the new data
        m_str = new_str;

        // Assign new capacity
        m_capacity = new_cap;
    }

    size_t capacity() { return m_capacity; }

    // FIXME: shrink_to_fit	reduces memory usage by freeing unused memory

    void clear() {
        if (m_str) {
            kfree(m_str);
            m_str = nullptr;
        }

        m_length   = 0;
        m_capacity = 0;
    }

    // FIXME: insert	inserts characters
    // FIXME: erase	removes characters
    // FIXME: push_back	appends a character to the end
    // FIXME: pop_back	removes the last character
    // FIXME: append	appends characters to the end
    // FIXME: replace	replaces specified portion of a string
    // FIXME: copy	copies characters
    // FIXME: resize	changes the number of characters stored
    // FIXME: swap	swaps the contents

    // FIXME: find	finds the first occurrence of the given substring
    // FIXME: rfind	find the last occurrence of a substring
    // FIXME: find_first_of	find first occurrence of characters
    // FIXME: find_first_not_of	find first absence of characters
    // FIXME: find_last_of	find last occurrence of characters
    // FIXME: find_last_not_of	find last absence of characters

    // FIXME: compare	compares two strings
    // FIXME: substr	returns a substring

    // FIXME: std::swap(std::basic_string)	overloads the std::swap algorithm

    // FIXME: getline	read data from an I/O stream into a string

    // FIXME: stoi
    // FIXME: stol
    // FIXME: stoll	converts a string to a signed integer

    // FIXME: stoul
    // FIXME: stoull	converts a string to an unsigned integer

    // FIXME: stof
    // FIXME: stod
    // FIXME: stold	converts a string to a floating point value

    // FIXME: to_string	converts an integral or floating-point value to string
    // FIXME: to_wstring	converts an integral or floating-point value to wstring

    /*

    =========
    ITERATORS
    =========

    iterator       begin();
    const_iterator begin() const;
    const_iterator cbegin() const noexcept;

    iterator       end() noexcept;
    const_iterator end() const noexcept;
    const_iterator cend() const noexcept;

    reverse_iterator       rbegin();
    const_reverse_iterator rbegin() const;
    const_reverse_iterator crbegin() const noexcept;

    reverse_iterator       rend();
    const_reverse_iterator rend() const;
    const_reverse_iterator crend() const noexcept;

    */

    /*

    OPERATOR OVERLOADS

    // operator+	concatenates two strings, a string and a char, or a string and string_view
    // operator+=	appends characters to the end

    // operator==
    // operator!=
    // operator<
    // operator>
    // operator<=
    // operator>=	lexicographically compares two strings

    // operator<<
    // operator>>	performs stream input and output on strings

    */

private:
    char *m_str = nullptr;

    size_t m_length   = {0};
    size_t m_capacity = {0};
};

} // namespace AG

using AG::String;
