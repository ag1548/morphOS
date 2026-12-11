#pragma once

/*

See https://en.cppreference.com/cpp/string/basic_string

NOTE: I'm going off of -std=c++17

NOTE: WIP :^)

*/

class String {

public:
    String();  // constructs a basic_string
    ~String(); // destroys the string, deallocating internal storage if used

    // operator=	assigns values to the string
    // assign	assign characters to a string
    // get_allocator	returns the associated allocator

    // at	accesses the specified character with bounds checking
    // operator[]	accesses the specified character
    // front	accesses the first character
    // back	accesses the last character
    // data	returns a pointer to the first character of a string
    // c_str	returns a non-modifiable standard C character array version of the string
    // operator basic_string_view	returns a non-modifiable basic_string_view into the entire string

    // empty	checks whether the string is empty

    // size
    // length	returns the number of characters

    // max_size	returns the maximum number of characters
    // reserve	reserves storage
    // capacity	returns the number of characters that can be held in currently allocated storage
    // shrink_to_fit	reduces memory usage by freeing unused memory

    // clear	clears the contents
    // insert	inserts characters
    // erase	removes characters
    // push_back	appends a character to the end
    // pop_back	removes the last character
    // append	appends characters to the end
    // operator+=	appends characters to the end
    // replace	replaces specified portion of a string
    // copy	copies characters
    // resize	changes the number of characters stored
    // swap	swaps the contents

    // find	finds the first occurrence of the given substring
    // rfind	find the last occurrence of a substring
    // find_first_of	find first occurrence of characters
    // find_first_not_of	find first absence of characters
    // find_last_of	find last occurrence of characters
    // find_last_not_of	find last absence of characters

    // compare	compares two strings
    // substr	returns a substring

    // operator+	concatenates two strings, a string and a char, or a string and string_view
    // operator==
    // operator!=
    // operator<
    // operator>
    // operator<=
    // operator>=	lexicographically compares two strings

    // std::swap(std::basic_string)	overloads the std::swap algorithm

    // operator<<
    // operator>>	performs stream input and output on strings

    // getline	read data from an I/O stream into a string

    // stoi
    // stol
    // stoll	converts a string to a signed integer

    // stoul
    // stoull	converts a string to an unsigned integer

    // stof
    // stod
    // stold	converts a string to a floating point value

    // to_string	converts an integral or floating-point value to string
    // to_wstring	converts an integral or floating-point value to wstring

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

private:
    char *m_str;
};
