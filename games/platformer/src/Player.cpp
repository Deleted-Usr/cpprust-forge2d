#include "Player.hpp"

#include <algorithm>
#include <cmath>

namespace platformer
{
    Player::Player() : Character({ 100.0f, 400.0f }, forge::colours::Black) {}

    void Player::update(const float deltaTime, const forge::InputManager& input)
    {
        using forge::Key;

        if (input.isKeyDown(Key::A))
        {
            velocity_.x -= MOVE_FORCE * deltaTime;
        }
        else if (input.isKeyDown(Key::D))
        {
            velocity_.x += MOVE_FORCE * deltaTime;
        }
        else
        {
            velocity_.x *= std::exp(-FRICTION * deltaTime);
        }

        velocity_.x = std::clamp(velocity_.x, -MAX_SPEED, MAX_SPEED);

        if (input.isKeyDown(Key::Space) && isGrounded_)
        {
            velocity_.y = -JUMP_FORCE;
            isGrounded_ = false;
        }

        move(deltaTime);
    }
}
