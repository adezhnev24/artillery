#include "Ammo.hpp"
#include "../Math/Validation.hpp"
#include "../../AD_lib/exceptions.hpp"

Ammo::Ammo(int capacity) : stack_(capacity) {
    require_non_negative(capacity, "Ammo capacity");
}

Ammo::~Ammo() {
    while (!stack_.is_empty()) {
        next();
    }
}

void Ammo::load(std::unique_ptr<Projectile> p) {
    if (!p) throw Invalid_Argument("Cannot load nullptr projectile into Ammo!");
    stack_.push(p.get());
    p.release();
}

const Projectile* Ammo::peek_at(int depth) const {
    if (stack_.is_empty()) throw Underflow_Error("Cannot peek into empty Ammo!");
    if (depth < 0) throw Index_Out_Of_Range("Ammo depth cannot be negative!");
    return stack_[-1 - depth];
}

std::unique_ptr<Projectile> Ammo::next() {
    Projectile* top = stack_.peek();
    stack_.pop();
    return std::unique_ptr<Projectile>(top);
}

const Projectile* Ammo::peek() const { return peek_at(0); }
int Ammo::size() const { return stack_.size(); }
bool Ammo::is_empty() const { return stack_.is_empty(); }
