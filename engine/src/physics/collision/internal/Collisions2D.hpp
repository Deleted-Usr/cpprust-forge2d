#pragma once

#include <optional>

#include <forge2d/math/Vec2.hpp>

namespace forge::internal::physics::collision
{
    struct AABB
    {
        math::Vec2 min;
        math::Vec2 max;

        static AABB fromPositionSize(math::Vec2 position, math::Vec2 size)
        {
            return { position, position + size };
        }
    };

    struct Circle
    {
        math::Vec2 centre;
        float radius;
    };

    [[nodiscard]] bool intersects(const Circle& a,      const Circle& b);
    [[nodiscard]] bool intersects(const AABB&   a,      const AABB&   b);
    [[nodiscard]] bool intersects(const Circle& circle, const AABB&   box);
    [[nodiscard]] bool intersects(const AABB&   box,    const Circle& circle);

    [[nodiscard]] std::optional<AABB> findIntersection(const AABB& a, const AABB& b);
}
