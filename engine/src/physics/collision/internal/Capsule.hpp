#pragma once

#include <forge2d/math/Vec2.hpp>

namespace forge::internal::physics::collision
{
    struct Capsule
    {
        math::Vec2 start {};
        math::Vec2 end   {};

        float radius = 0.0f;
    };
}
