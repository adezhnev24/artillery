#pragma once
#include <optional>
#include "../Math/Trajectory.hpp"
#include "../Math/Circle.hpp"
#include "../Entities/Material.hpp"
#include "BallType.hpp"

struct BlockReaction {
    bool blockDestroyed; // блок сломан
    bool ballDestroyed;  // снаряд исчез
};

class Projectile {
private:
    std::optional<Trajectory> traj_;
    Circle ball_;

protected:
    static constexpr BlockReaction BREAK_AND_DESTROY{true, true}; // блок сломан, снаряд исчез
    static constexpr BlockReaction BREAK_AND_PASS{true, false}; // блок сломан, снаряд летит дальше
    static constexpr BlockReaction BOUNCE_AND_DESTROY{false, true}; // блок цел, снаряд исчез

public:
    explicit Projectile(double rad);
    Projectile(const Projectile&) = delete;
    Projectile& operator=(const Projectile&) = delete;
    virtual ~Projectile();

    const Circle& ball() const;
    bool is_launched() const;

    void launch(const Trajectory& traj);
    void update(double dt);

    // Легенда: первый знак — блок сломан (+/-), второй — снаряд исчез (+/-).
    //      \ материал | дерево | камень
    // ядро  \         |        |
    // ________________|________|_______
    // LightBall       | ++     | -+
    // HeavyBall       | +-     | -+
    // PiercingBall    | +-     | +-
    virtual BlockReaction react_to_material(Material mat) const = 0;
    virtual BallType type() const = 0;
};
