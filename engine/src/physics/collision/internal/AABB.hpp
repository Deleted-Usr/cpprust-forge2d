#pragma once

#include <forge2d/math/Vec2.hpp>

namespace forge::internal::physics::collision
{
    struct AABB
    {
        math::Vec2 min {};
        math::Vec2 max {};

        static AABB fromPositionSize(math::Vec2 position, math::Vec2 size)
        {
            return { position, position + size };
        }
    };
}
