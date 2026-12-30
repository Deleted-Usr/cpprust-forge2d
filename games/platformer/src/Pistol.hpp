#pragma once

#include <vector>

#include <forge2d/graphics/Renderer2D.hpp>
#include <forge2d/math/Vec2.hpp>
#include <forge2d/physics/collision/Collider2D.hpp>
#include <forge2d/time/OneShot.hpp>

namespace platformer
{
    struct Bullet
    {
        static constexpr forge::math::Vec2 SIZE { 10.0f, 4.0f };
        static constexpr float SPEED = 500.0f;

        forge::math::Vec2 position;  ///< Middle of the bullet's back edge.
        forge::math::Vec2 direction; ///< Unit vector.
        float angle  = 0.0f;         ///< Radians.
        bool  active = true;

        /// The upright box around the rotated bullet.
        [[nodiscard]] forge::physics::Collider2D collider() const;
    };

    /// A gun that orbits its holder, points at the mouse and owns the bullets it has fired.
    class Pistol
    {
        public:
            Pistol();

            /// Moves the bullets, then aims from @p holder at @p target and fires if asked to.
            /// Both points are in world space.
            void update(float deltaTime, forge::math::Vec2 holder, forge::math::Vec2 target, bool triggerHeld);
            void render(forge::Renderer2D& renderer) const;

            [[nodiscard]] std::vector<Bullet>& bullets() { return bullets_; }

        private:
            static constexpr float FIRE_COOLDOWN = 0.5f;
            static constexpr float MUZZLE_OFFSET = 30.0f;

            std::vector<Bullet>  bullets_;
            forge::time::OneShot fireCooldown_;

            forge::math::Vec2 holder_;
            float angle_ = 0.0f; // Radians
    };
}
