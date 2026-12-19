#pragma once
#include "list_node.hpp"
#include "list_iterator.hpp"
#include "exceptions.hpp"
#include "interfaces.hpp"
#include "vector.hpp"

template <typename T>
class List: public Printable, public Cloneable {
private:
    using Node = ListNode<T>;
    Node *top;
    Node *tail;
    int sz;

    void clear() {
        while (top) { Node* tmp = top; top = top->next; delete tmp;}
        top = nullptr; tail = nullptr;
        sz=0;
    }

    void copy_from(const List& s) {
        sz = 0;
        for (Node* p = s.top; p; p = p->next) {
            Node* n = new Node(p->value, tail, nullptr);
            if (tail) 
                tail->next = n;
            else 
                top = n;
            tail = n;
            sz++;
        }
    }

public:
    using ListIterator = ::ListIterator<T>;
    using ReverseIterator = ::ReverseIterator<ListIterator>;

    ListIterator begin() {return ListIterator(top, tail);}
    ListIterator end() {return ListIterator(nullptr, tail);}
    ReverseIterator rbegin() { return ReverseIterator(end()); }
    ReverseIterator rend()   { return ReverseIterator(begin()); }

private:
    void merge(ListIterator begin, ListIterator mid, ListIterator end) {
        Vector_AD<T> left;
        for (ListIterator it = begin; it != mid; ++it) {
            left.push(*it);
        }

        Vector_AD<T> right;
        for (ListIterator it = mid; it != end; ++it) {
            right.push(*it);
        }

        int i = 0, j = 0;
        ListIterator curr = begin;

        while (i < left.size() && j < right.size()) {
            if (left[i] <= right[j]) {
                *curr = left[i];
                ++i;
            }
            else {
                *curr = right[j];
                ++j;                
            }
            ++curr;
        }

        while (i < left.size()) {
            *curr = left[i];
            ++i;
            ++curr;            
        }

        while (j < right.size()) {
            *curr = right[j];
            ++j;
            ++curr;            
        }
    }

    void merge_sort(ListIterator begin, ListIterator end, int len) {
        if (len <= 1) return;

        int mid_len = len / 2;
        ListIterator mid = begin;
        for (int i = 0; i < mid_len; ++i) {
            ++mid;
        }

        merge_sort(begin, mid, mid_len);
        merge_sort(mid, end, len - mid_len);
        merge(begin, mid, end);
    }

public:
    List() : top(nullptr), tail(nullptr), sz(0) {}
    List(const List& s) : top(nullptr), tail(nullptr), sz(0) {copy_from(s);}
    List& operator=(const List& s) {
        if (this == &s) return *this;
        clear();
        copy_from(s);
        return *this;
    }
    ~List() { clear(); };

    bool is_empty() const { return (top==nullptr);}
    int size() const {return sz;}
    
    void push(const T& value) {
        Node* nd = new Node(value, nullptr, top);
        if (top)
            top->prev = nd;
        else
            tail = nd;
        top = nd;
        sz++;
    }

    void pop() {
        if (is_empty()) throw Underflow_Error("List is Empty!");
        Node *tmp = top;
        top = top->next;
        if (top)
            top->prev = nullptr;
        else
            tail = nullptr;
        delete tmp;
        sz--;
    }

    T& back() {
        if (is_empty()) throw Underflow_Error("List is Empty!");
        return top->value;
    }

    void sort() {
        if (sz > 1) {
            merge_sort(begin(), end(), sz);
        }
    }

    void print(std::ostream& os, bool reversed = false) const override {
        if (reversed) {
            for (Node* p = tail; p; p = p->prev) os << p->value << ' ';
        } else {
            for (Node* p = top; p; p = p->next) os << p->value << ' ';
        }
    }

    Cloneable* clone() const override {
        return new List(*this);
    }
};