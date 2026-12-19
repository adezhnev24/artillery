#include "Block.hpp"

Block::Block(const Rectangle& r, Material m) : r_(r), m_(m), alive_(true) {}

const Rectangle& Block::rect() const { return r_; }
Material Block::material() const { return m_; }
bool Block::is_alive() const { return alive_; }

void Block::destroy() { alive_ = false; }