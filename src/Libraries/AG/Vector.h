#pragma once

/*

See https://en.cppreference.com/cpp/container/vector

NOTE: I'm going off of -std=c++17

*/

namespace AG {

template<typename T>
class Vector {

public:
    Vector();
    ~Vector();

    Vector &operator=(const Vector &other);

    void assign(size_type count, const T &value);

    reference       at(size_type pos);
    const_reference at(size_type pos) const;

    reference       operator[](size_type pos);
    const_reference operator[](size_type pos) const;

    reference       front();
    const_reference front() const;

    reference       back();
    const_reference back() const;

    T       *data();
    const T *data() const;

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

    bool      empty() const;
    size_type size() const;
    size_type max_size() const;
    void      reserve(size_type new_cap);
    size_type capacity() const;

    void clear();

    iterator insert(const_iterator pos, const T &value);
    iterator insert(const_iterator pos, T &&value);
    iterator insert(const_iterator pos, size_type count, const T &value);
    template<class InputIt>
    iterator insert(const_iterator pos, InputIt first, InputIt last);
    iterator insert(const_iterator pos, std::initializer_list<T> ilist);

    template<class... Args>
    iterator emplace(const_iterator pos, Args &&...args);

    iterator erase(const_iterator pos);
    iterator erase(const_iterator first, const_iterator last);

    void push_back(const T &value);
    void push_back(T &&value);

    template<class... Args>
    reference emplace_back(Args &&...args);

    void pop_back();

    void resize(size_type count);
    void resize(size_type count, const value_type &value);

    void swap(vector &other) noexcept;

    template<class T, class Alloc>
    bool operator==(const std::vector<T, Alloc> &lhs, const std::vector<T, Alloc> &rhs);

    template<class T, class Alloc>
    bool operator!=(const std::vector<T, Alloc> &lhs, const std::vector<T, Alloc> &rhs);

    template<class T, class Alloc>
    bool operator<(const std::vector<T, Alloc> &lhs, const std::vector<T, Alloc> &rhs);

    template<class T, class Alloc>
    bool operator<=(const std::vector<T, Alloc> &lhs, const std::vector<T, Alloc> &rhs);

    template<class T, class Alloc>
    bool operator>(const std::vector<T, Alloc> &lhs, const std::vector<T, Alloc> &rhs);

    template<class T, class Alloc>
    bool operator>=(const std::vector<T, Alloc> &lhs, const std::vector<T, Alloc> &rhs);

private:
};

} // namespace AG

using AG::Vector;
