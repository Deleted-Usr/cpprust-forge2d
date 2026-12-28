#include <forge2d/physics/collision/AABB.hpp>
#include <forge2d/physics/collision/Circle.hpp>

#include <algorithm>
#include <optional>

namespace forge::internal::physics::collision
{
    using namespace forge::physics::collision;

    // Circle vs Circle
    [[nodiscard]]
    bool intersects(const Circle& a, const Circle& b)
    {
        const float dx = a.centre.x - b.centre.x;
        const float dy = a.centre.y - b.centre.y;

        const float radius = a.radius + b.radius;

        return dx * dx + dy * dy <= radius * radius;
    }

    // AABB vs AABB
    [[nodiscard]]
    bool intersects(const AABB& a, const AABB& b)
    {
        return
            a.min.x <= b.max.x &&
            a.max.x >= b.min.x &&
            a.min.y <= b.max.y &&
            a.max.y >= b.min.y;
    }

    // Circle vs AABB
    [[nodiscard]]
    bool intersects(const Circle& circle, const AABB& box)
    {
        const float closestX = std::clamp(
            circle.centre.x,
            box.min.x,
            box.max.x
        );

        const float closestY = std::clamp(
            circle.centre.y,
            box.min.y,
            box.max.y
        );

        const float dx = circle.centre.x - closestX;
        const float dy = circle.centre.y - closestY;

        return dx * dx + dy * dy <= circle.radius * circle.radius;
    }

    // AABB vs Circle
    [[nodiscard]]
    bool intersects(const AABB& box, const Circle& circle)
    {
        return intersects(circle, box);
    }

    // AABB intersection region
    [[nodiscard]]
    std::optional<AABB> findIntersection(const AABB& a, const AABB& b)
    {
        if (!intersects(a, b))
        {
            return std::nullopt;
        }

        return AABB {
            .min = {
                std::max(a.min.x, b.min.x),
                std::max(a.min.y, b.min.y)
            },
            .max = {
                std::min(a.max.x, b.max.x),
                std::min(a.max.y, b.max.y)
            }
        };
    }
}

