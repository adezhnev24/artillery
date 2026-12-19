#pragma once
#include "exceptions.hpp"
#include "interfaces.hpp"
#include "list.hpp"

template <typename T, template <typename> class Base>
class Stack: public Base<T> {

public:
    Stack() : Base<T>() {}

    bool is_empty() const { return Base<T>::is_empty();}
    int size() const {return Base<T>::size();}
    
    virtual void push(const T& value) {Base<T>::push(value);}

    void pop() {
        if (Base<T>::is_empty()) throw Underflow_Error("Stack is Empty!");
        else Base<T>::pop();
    }

    T& peek() {
        if (Base<T>::is_empty()) throw Underflow_Error("Stack is Empty!");
        else return Base<T>::back();
    }

    const T& peek() const {
        if (Base<T>::is_empty()) throw Underflow_Error("Stack is Empty!");
        else return Base<T>::back();
    }

    void print(std::ostream& os, bool reversed = false) const override {Base<T>::print(os, !reversed);} // по умолчанию - сверху вниз

    Cloneable* clone() const override {
        return new Stack<T, Base>(*this);
    }
};