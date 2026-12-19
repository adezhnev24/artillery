#pragma once

#include "iterators.hpp"
#include "list_node.hpp"
#include <iterator>
#include <cstddef>

template <typename T>
class ListIterator : public Iterator<ListIterator<T>> {
private:
    ListNode<T>* curr;
    ListNode<T>* tail;

public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type      = T;
    using difference_type = std::ptrdiff_t;
    using pointer         = T*;
    using reference         = T&;

    ListIterator() : curr(nullptr), tail(nullptr) {}
    ListIterator(ListNode<T>* c, ListNode<T>* t) : curr(c), tail(t) {}

    reference operator*() const {return curr->value;}
    ListIterator& operator++() {if (curr) curr = curr->next; return *this;}
    ListIterator& operator--() {
        if (curr) 
            curr = curr->prev; 
        else
            curr = tail;
        return *this;
    }
    using Iterator<ListIterator<T>>::operator--;
    using Iterator<ListIterator<T>>::operator++;

    bool operator==(const ListIterator& other) const {return curr == other.curr;}
};