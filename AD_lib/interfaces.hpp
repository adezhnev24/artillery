#pragma once
#include <iostream>
#include <sstream>


class Printable {
public:
    virtual ~Printable() = default;
    virtual void print(std::ostream& os, bool reversed = false) const = 0;
};

class Cloneable {
public:
    virtual ~Cloneable() = default;
    virtual Cloneable* clone() const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Printable& p) {
    p.print(os);
    return os;
}