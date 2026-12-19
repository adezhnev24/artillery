#pragma once
#include "stack.hpp"

template <typename T, template <typename> class Base>
class LimitedStack : public Stack<T, Base> {
private:
    int max_sz;
public:
    explicit LimitedStack(int mx_sz) : Stack<T, Base>(), max_sz(mx_sz) {}

    void push(const T& value) override {
        if (Stack<T, Base>::size() == max_sz)
            throw Overflow_Error("The Stack is Full!");
        Stack<T, Base>::push(value);
    }

    Cloneable* clone() const override {
        return new LimitedStack(*this);
    }
};