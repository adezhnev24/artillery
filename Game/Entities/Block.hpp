#pragma once
#include "../Math/Rectangle.hpp"
#include "Material.hpp"

class Block {
private:
    Rectangle r_;
    Material m_;
    bool alive_;

public:
    Block(const Rectangle& r, Material m);

    const Rectangle& rect() const;
    Material material() const;
    bool is_alive() const;

    void destroy();
};