#pragma once

template <typename Derived>
struct Iterator {
private:
    Derived& self() {return static_cast<Derived&>(*this);}
    const Derived& self() const {return static_cast<const Derived&>(*this);}

public:
    bool operator!=(const Derived& other) const { return !(self() == other);}
    Derived operator++(int) { Derived tmp = self(); ++self(); return tmp; }
    Derived operator--(int) { Derived tmp = self(); --self(); return tmp; }
};

template <typename Iter> 
class ReverseIterator {
private:
    Iter base;
public:
    ReverseIterator() : base() {}
    explicit ReverseIterator(Iter b) : base(b) {}

    decltype(auto) operator*() const { Iter tmp = base; --tmp; return *tmp; }
    ReverseIterator& operator++() { --base; return *this; }

    bool operator==(const ReverseIterator& other) const { return base == other.base; }
    bool operator!=(const ReverseIterator& other) const { return !(*this == other); }
};