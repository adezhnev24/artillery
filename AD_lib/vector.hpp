#pragma once
#include "exceptions.hpp"
#include "interfaces.hpp"
#include "array_iterator.hpp"
#include <algorithm>
#include <cstdlib>

template <typename T>
class Vector_AD : public Printable, public Cloneable {
private:
    T* elems;
    int sz;
    int cap;

public:
    using ArrayIterator = ::ArrayIterator<T>;
    using ReverseIterator = ::ReverseIterator<ArrayIterator>;
    
    ArrayIterator begin() {return ArrayIterator(elems);}
    ArrayIterator end() {return ArrayIterator(elems+sz);}
    ReverseIterator rbegin() { return ReverseIterator(end()); }
    ReverseIterator rend()   { return ReverseIterator(begin()); }
    
    Vector_AD(): elems(nullptr), sz(0), cap(0) {}
    explicit Vector_AD(int c): elems(nullptr), sz(0), cap(0) {
        if (c<0) {throw Invalid_Argument("Vector's capacity cannot be negative!");}
        else { elems = new T[c]; cap = c;} 
    }
    Vector_AD(const Vector_AD& v): elems(nullptr), sz(v.sz), cap(v.cap) {
        elems = new T[v.cap]; 
        for (int i = 0; i<v.sz; i++) elems[i] = v.elems[i];
    }
    Vector_AD& operator=(const Vector_AD& v) {
        T* new_elems = new T[v.cap];
        for (int i = 0; i<v.sz; i++) {
            new_elems[i] = v.elems[i];
        }
        delete[] elems;
        elems = new_elems;
        sz = v.sz; cap = v.cap;
        return *this;
    }
    Vector_AD(Vector_AD&& v) noexcept : elems(v.elems),  sz(v.sz), cap(v.cap) {v.elems = nullptr; v.sz = 0; v.cap = 0;}
    Vector_AD& operator=(Vector_AD&& v) noexcept {
        if (this != &v) {
            std::swap(elems, v.elems);
            std::swap(sz, v.sz);
            std::swap(cap, v.cap);
        }
        return *this;
    }
    ~Vector_AD() {delete[] elems; }

    bool in_range(int ind) const {return (ind >=0 && ind < sz);};
    bool is_empty() const {return sz==0;};

    T& at(int ind) {if (!in_range(ind)) throw Index_Out_Of_Range("Index Out of Range!"); else return elems[ind]; };
    const T& at(int ind) const {if (!in_range(ind)) throw Index_Out_Of_Range("Index Out of Range!"); else return elems[ind]; }

    T& front() {if (is_empty()) throw Underflow_Error("The Vector is Empty!"); else return elems[0];};

    T& back() {if (is_empty()) throw Underflow_Error("The Vector is Empty!"); else return elems[sz-1];};
    const T& back() const {if (is_empty()) throw Underflow_Error("The Vector is Empty!"); else return elems[sz-1];}

    int size() const {return sz;};
    int capacity() const {return cap;};

    void push(const T& x) {
        if (sz == cap) {
            int new_cap;

            if (cap == 0) {new_cap = 1;}
            else {new_cap = 2 * cap;}

            T* new_elems = new T[new_cap];
            for (int i = 0; i < sz; ++i) new_elems[i] = elems[i];

            delete[] elems;

            elems = new_elems;
            cap = new_cap;
        }

        elems[sz++] = x;
    }
    void pop() {if (is_empty()) throw Underflow_Error("The Vector is Empty!"); else sz--;};

    T& operator[] (int ind) {
        if (ind < 0) ind += sz;
        if (!in_range(ind)) throw Index_Out_Of_Range("Index Out of Range!");
        return elems[ind];
    }

    const T& operator[] (int ind) const {
        if (ind < 0) ind += sz;
        if (!in_range(ind)) throw Index_Out_Of_Range("Index Out of Range!");
        return elems[ind];
    }
    
    Vector_AD& operator*=(const T& scalar) {
        for (int i=0;i<sz;i++) elems[i] = elems[i]*scalar; 
        return *this;
    }

    template <typename Compare>
    void sort(Compare comp) {
        if (sz > 1) {
            std::sort(begin(), end(), comp);
        }
    }
    void sort() {
        std::sort(begin(), end());
    }

    void print(std::ostream& os, bool reversed = false) const override {
        if (reversed) {
            for (int i = sz - 1; i >= 0; --i) os << elems[i] << ' ';
        } else {
            for (int i = 0; i < sz; ++i) os << elems[i] << ' ';
        }
    }

    Cloneable* clone() const override {
        return new Vector_AD<T>(*this);
    }
};
