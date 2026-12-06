#pragma once

#ifdef __morphos__

#    include <common.h>
#    include <heap/kmalloc.h>

#else // ifdef CATCH2

#    include <stdexcept>
#    define CRASH(...) throw std::runtime_error("CRASH");

#    define kfree      free
#    define kmalloc    malloc

#endif

/*

See https://en.cppreference.com/cpp/container/vector

NOTE: I'm going off of -std=c++17

NOTE: WIP :^)

*/

namespace AG {

template<typename T>
class Vector {

public:
    Vector()
        : m_data(nullptr)
        , m_size(0)
        , m_capacity(0) {}

    Vector(const unsigned int count) {
        resize(count);
    }

    Vector(const unsigned int count, const T &value) {
        resize(count, value);
    }

    // Allocates new resources and duplicates other's data
    Vector(const Vector &other)
        : m_data(nullptr)
        , m_size(0)
        , m_capacity(0) {
        reserve(other.m_capacity);
        resize(other.m_size);
        for (unsigned int i = 0; i < m_size; i++) {
            at(i) = other.at(i);
        }
    }

    // Frees this's current resources, then duplicates other's data
    Vector &operator=(const Vector &other) {
        if (this != &other) {
            clear();
            reserve(other.m_capacity);
            resize(other.m_size);
            for (unsigned int i = 0; i < m_size; i++) {
                at(i) = other.at(i);
            }
        }
        return *this;
    }

    // Steals other's pointers/handles and sets other to null
    Vector(Vector &&other) noexcept
        : m_capacity(other.m_capacity)
        , m_size(other.m_size)
        , m_data(other.m_data) {

        other.m_capacity = 0;
        other.m_size     = 0;
        other.m_data     = nullptr;
    }

    // Frees this's current resources, steals other's, and nulls other
    Vector &operator=(Vector &&other) noexcept {
        if (this != &other) {
            clear();

            m_capacity = other.m_capacity;
            m_size     = other.m_size;
            m_data     = other.m_data;

            other.m_capacity = 0;
            other.m_size     = 0;
            other.m_data     = nullptr;
        }
        return *this;
    }

    ~Vector() {
        clear();
    }

    void assign(const unsigned int count, const T &value) {
        if (count != m_size) {
            resize(count);
        }
        for (unsigned int i = 0; i < count; i++) {
            m_data[i] = value;
        }
    }

    T &at(const unsigned int pos) {
        if (pos >= m_size) {
            CRASH("Vector::at received `pos` out-of-bounds: [%x]\n", pos);
        }
        return m_data[pos];
    }
    const T &at(const unsigned int pos) const {
        if (pos >= m_size) {
            CRASH("Vector::at(const) received `pos` out-of-bounds: [%x]\n", pos);
        }
        return m_data[pos];
    }

    T &operator[](const unsigned int pos) {
        return m_data[pos];
    }
    const T &operator[](const unsigned int pos) const {
        return m_data[pos];
    };

    T &front() {
        if (!m_size) {
            CRASH("Vector::front received `pos` out-of-bounds\n");
        }
        return m_data[0];
    }
    const T &front() const {
        if (!m_size) {
            CRASH("Vector::front(const) received `pos` out-of-bounds\n");
        }
        return m_data[0];
    }

    T &back() {
        if (!m_size) {
            CRASH("Vector::back received `pos` out-of-bounds\n");
        }
        return m_data[m_size - 1];
    }
    const T &back() const {
        if (!m_size) {
            CRASH("Vector::back(const) received `pos` out-of-bounds\n");
        }
        return m_data[m_size - 1];
    }

    T *data() {
        return m_data;
    }
    const T *data() const {
        return m_data;
    }

    bool empty() const {
        return !m_size;
    }

    unsigned int size() const {
        return m_size;
    }

    unsigned int max_size() const {
        CRASH("NotImplemented\n");
    }

    void reserve(unsigned int new_cap) {

        // This function does nothing if new_cap is less than or equal to current capacity
        if (new_cap <= m_capacity) {
            return;
        }

        // Allocate new space
        T *new_data = static_cast<T *>(kmalloc(sizeof(T) * new_cap));

        // Copy existing data
        for (unsigned int i = 0; i < m_size; i++) {
            new_data[i] = m_data[i];
        }

        // Deallocate old data
        if (m_data) {
            kfree(m_data);
            m_data = nullptr;
        }

        // Point to the new data
        m_data = new_data;

        // Assign new capacity
        m_capacity = new_cap;
    }

    unsigned int capacity() const {
        return m_capacity;
    }

    void clear() {
        if (m_data) {
            kfree(m_data);
            m_data = nullptr;
        }

        m_size     = 0;
        m_capacity = 0;
    }

    void push_back(const T &value) {
        if (m_size == m_capacity) {
            reserve(m_capacity + m_capacity / 2);
        }
        const unsigned int i = m_size;
        m_size++;
        at(i) = value;
    }

    void push_back(T &&value) {
        if (m_size == m_capacity) {
            reserve(m_capacity + m_capacity / 2);
        }
        const unsigned int i = m_size;
        m_size++;
        at(i) = value;
    }

    template<class... Args>
    T &emplace_back(Args &&...args) {
        CRASH("NotImplemented\n");
    }

    void pop_back() {
        if (!m_size) {
            CRASH("Vector::back received `pos` out-of-bounds\n");
        }
        m_size -= 1;
    }

    void resize(unsigned int new_size) {

        if (size() == new_size) {
            return;
        }

        if (size() > new_size) {
            m_size = new_size;
            return;
        }

        /* if (size() < new_size) */

        // Expand capacity
        reserve(new_size);

        // Default-insert new elements
        for (unsigned int i = m_size; i < new_size; i++) {
            m_data[i] = T();
        }

        // Set the new size
        m_size = new_size;
    }

    void resize(unsigned int new_size, const T &value) {

        if (size() == new_size) {
            return;
        }

        if (size() > new_size) {
            m_size = new_size;
            return;
        }

        /* if (size() < new_size) */

        // Expand capacity
        reserve(new_size);

        // Default-insert new elements
        for (unsigned int i = m_size; i < new_size; i++) {
            m_data[i] = value;
        }

        // Set the new size
        m_size = new_size;
    }

    void swap(Vector &other) noexcept {
        T           *tmp_data     = other.data();
        unsigned int tmp_size     = other.size();
        unsigned int tmp_capacity = other.capacity();

        other.m_data     = m_data;
        other.m_size     = m_size;
        other.m_capacity = m_capacity;

        m_data     = tmp_data;
        m_size     = tmp_size;
        m_capacity = tmp_capacity;
    }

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

    */

    /*

    OPERATOR OVERLOADS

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

    */

private:
    T *m_data = nullptr;

    unsigned int m_size     = {0};
    unsigned int m_capacity = {0};
};

} // namespace AG

using AG::Vector;
