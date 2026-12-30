#pragma once

#include <forge2d/graphics/Renderer2D.hpp>
#include <forge2d/math/Vec2.hpp>
#include <forge2d/physics/collision/Collider2D.hpp>

namespace platformer
{
    /// Shared body for the player and enemies: a box with health that falls and lands on tiles.
    class Character
    {
        public:
            static constexpr forge::math::Vec2 SIZE { 15.0f, 45.0f };

            void render(forge::Renderer2D& renderer) const;

            void takeDamage() { --health_; }

            [[nodiscard]] int  health() const { return health_; }
            [[nodiscard]] bool isDead() const { return health_ <= 0; }

            [[nodiscard]] forge::math::Vec2 centre() const { return position_ + SIZE * 0.5f; }
            [[nodiscard]] forge::physics::Collider2D collider() const;

        protected:
            Character(forge::math::Vec2 spawn, forge::Colour colour);

            // Only used through Player and Enemy, never deleted through a Character pointer.
            ~Character() = default;
            Character(const Character&) = default;
            Character(Character&&)      = default;

            Character& operator=(const Character&) = default;
            Character& operator=(Character&&) = default;

            /// Applies gravity, then moves by the velocity, stopping at tiles and the map's edges.
            void move(float deltaTime);

            forge::math::Vec2 position_;
            forge::math::Vec2 velocity_;

            // Set on landing and only cleared by jumping, so walking off a ledge still leaves
            // one jump available in mid-air.
            bool isGrounded_  = false;
            bool isAtMapEdge_ = false;

        private:
            static constexpr float GRAVITY = 1000.0f;

            void resolveHorizontal();
            void resolveVertical();
            void clampToMap();

            forge::Colour colour_;
            int health_ = 3;
    };
}
