#include "PongMatch.hpp"

#include <algorithm>
#include <cmath>

namespace
{
    void movePaddle(forge::physics::Collider2D& paddle, int direction, float seconds)
    {
        auto position = paddle.getPosition();

        position.y = std::clamp(
            position.y + direction * 430.f * seconds,
            0.f, PongMatch::height - paddle.getSize().y
        );

        paddle.setPosition(position);
    }
}

void PongMatch::serve()
{
    if (state == State::Finished)
    {
        *this = PongMatch{};
    }

    state = State::Playing;
}

void PongMatch::update(float seconds, int leftDirection, int rightDirection)
{
    // Bound catch-up after a stall and keep each step shorter than the ball radius.
    float remaining = std::min(seconds, 0.25f);

    while (remaining > 0 && state != State::Finished)
    {
        const float step = std::min(remaining, 1.f / 120.f);
        remaining -= step;

        movePaddle(left, leftDirection, step);
        movePaddle(right, rightDirection, step);

        if (state == State::Playing)
        {
            advanceBall(step);
            if (state != State::Playing) break;
        }
    }
}

void PongMatch::advanceBall(float seconds)
{
    auto position = ball.getCentre() + velocity * seconds;

    if (position.y <= radius || position.y >= height - radius)
    {
        position.y = std::clamp(position.y, radius, height - radius);
        velocity.y = -velocity.y;
    }

    const bool goingLeft = velocity.x < 0;

    if (position.x < -radius || position.x > width + radius)
    {
        int& score = goingLeft ? rightScore : leftScore;
        ++score;

        state = score == winningScore ? State::Finished : State::Ready;

        ball.setPosition(centre);

        velocity = {goingLeft ? -350.f : 350.f, (leftScore + rightScore) % 2 ? -150.f : 150.f};
        return;
    }

    ball.setPosition(position);

    const auto& paddle    = goingLeft ? left : right;
    const float direction = goingLeft ? 1.f : -1.f;
    const auto middle     = paddle.getCentre();
    const auto half       = paddle.getSize() * 0.5f;

    if ((position.x - middle.x) * direction >= 0 && ball.intersects(paddle))
    {
        // Separate the shapes and let off-centre hits steer the return.
        ball.setPosition({middle.x + direction * (half.x + radius), position.y});

        const float hit   = (position.y - middle.y) / (half.y + radius);
        const float speed = std::min(velocity.length() + 25.f, 740.f);

        velocity = forge::math::Vec2{direction, hit * 1.6f}.normalized() * speed;
    }
}
