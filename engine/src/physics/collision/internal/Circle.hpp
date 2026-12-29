#pragma once

#include <forge2d/math/Vec2.hpp>

namespace forge::internal::physics::collision
{
    struct Circle
    {
        math::Vec2 centre {};
        float radius = 0.0f;
    };
}
