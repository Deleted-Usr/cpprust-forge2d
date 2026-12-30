#pragma once

#include <forge2d/time/OneShot.hpp>

#include "Character.hpp"

namespace platformer
{
    /// Patrols its platform, turning round at walls, ledges and the edges of the map.
    class Enemy final : public Character
    {
        public:
            explicit Enemy(forge::math::Vec2 spawn);

            void update(float deltaTime);

            /// Returns true if the attack lands, or false while still cooling down.
            [[nodiscard]] bool attack() { return attackCooldown_.trigger(); }

        private:
            static constexpr float PATROL_SPEED    = 80.0f;
            static constexpr float ATTACK_COOLDOWN = 0.5f;

            [[nodiscard]] bool shouldTurnAround() const;

            float direction_ = 1.0f; // 1 for right, -1 for left
            forge::time::OneShot attackCooldown_;
    };
}
