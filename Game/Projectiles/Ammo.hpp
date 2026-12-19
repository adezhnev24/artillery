#pragma once

#include <memory>
#include "../../AD_lib/vector.hpp"
#include "../../AD_lib/limited_stack.hpp"
#include "Projectile.hpp"

class Ammo {
private:
    LimitedStack<Projectile*, Vector_AD> stack_;

public:
    explicit Ammo(int capacity);

    Ammo(const Ammo&) = delete;
    Ammo& operator=(const Ammo&) = delete;
    Ammo(Ammo&&) = delete;
    Ammo& operator=(Ammo&&) = delete;

    ~Ammo();

    void load(std::unique_ptr<Projectile> p);
    const Projectile* peek_at(int depth) const;
    std::unique_ptr<Projectile> next();

    const Projectile* peek() const;
    int size() const;
    bool is_empty() const;
};
