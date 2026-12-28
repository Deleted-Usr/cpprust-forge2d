#pragma once

#include <forge2d/physics/collision/Collider2D.hpp>

struct PongMatch
{
    static constexpr int width = 800;
    static constexpr int height = 600;
    static constexpr int winningScore = 7;
    static constexpr float radius = 10;
    static constexpr forge::math::Vec2 centre{width / 2, height / 2};

    enum class State { Ready, Playing, Finished };
    State state = State::Ready;
    int leftScore = 0;
    int rightScore = 0;

    forge::physics::Collider2D left = forge::physics::Collider2D::box({ .size = {14, 100} })
        .withPosition({30, centre.y - 50});
    forge::physics::Collider2D right = left.withPosition({width - 30 - left.getSize().x, left.getPosition().y});
    forge::physics::Collider2D ball = forge::physics::Collider2D::circle({ .radius = radius })
        .withPosition(centre);
    forge::math::Vec2 velocity{350, 150};

    void serve();
    void update(float seconds, int leftDirection, int rightDirection);

private:
    void advanceBall(float seconds);
};
