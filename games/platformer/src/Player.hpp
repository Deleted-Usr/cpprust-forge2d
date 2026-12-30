#pragma once

#include <forge2d/input/InputManager.hpp>

#include "Character.hpp"

namespace platformer
{
    class Player final : public Character
    {
        public:
            Player();

            void update(float deltaTime, const forge::InputManager& input);

            void addCoin() { ++score_; }
            [[nodiscard]] int score() const { return score_; }

        private:
            static constexpr float MOVE_FORCE = 1500.0f; // Acceleration while a move key is held
            static constexpr float MAX_SPEED  = 200.0f;
            static constexpr float FRICTION   = 10.0f;   // Slowdown while no move key is held
            static constexpr float JUMP_FORCE = 500.0f;

            int score_ = 0;
    };
}
