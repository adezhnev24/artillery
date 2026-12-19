#pragma once
#include "iterators.hpp"
#include <iterator>
#include <cstddef>

template <typename T>
class ArrayIterator : public Iterator<ArrayIterator<T>> {
    private:
        T* curr;
    
    public:
        using Iterator<ArrayIterator<T>>::operator++;
        using Iterator<ArrayIterator<T>>::operator--;

        using iterator_category = std::random_access_iterator_tag;
        using value_type        = T;
        using difference_type   = std::ptrdiff_t;
        using pointer           = T*;
        using reference         = T&;

        ArrayIterator() : curr(nullptr) {}
        explicit ArrayIterator(T* ptr) : curr(ptr) {}

        reference operator*() const { return *curr; }
        pointer operator->() const { return curr; }
        reference operator[](difference_type n) const { return curr[n]; }

        ArrayIterator& operator++() { ++curr; return *this; }
        ArrayIterator& operator--() { --curr; return *this; }

        ArrayIterator& operator+=(difference_type n) { curr += n; return *this; }
        ArrayIterator& operator-=(difference_type n) { curr -= n; return *this; }

        friend ArrayIterator operator+(ArrayIterator it, difference_type n) { return it += n; }
        friend ArrayIterator operator+(difference_type n, ArrayIterator it) { return it += n; }
        friend ArrayIterator operator-(ArrayIterator it, difference_type n) { return it -= n; }
        friend difference_type operator-(const ArrayIterator& a, const ArrayIterator& b) { return a.curr - b.curr; }

        bool operator==(const ArrayIterator& other) const { return curr == other.curr; }
        bool operator<(const ArrayIterator& other) const  { return curr < other.curr; }
        bool operator>(const ArrayIterator& other) const  { return curr > other.curr; }
        bool operator<=(const ArrayIterator& other) const { return curr <= other.curr; }
        bool operator>=(const ArrayIterator& other) const { return curr >= other.curr; }
    };

