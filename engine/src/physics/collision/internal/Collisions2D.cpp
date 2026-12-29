#include "Collisions2D.hpp"

#include <forge2d/math/Vec2.hpp>

#include <algorithm>


namespace
{
    namespace collision = forge::internal::physics::collision;
    namespace math      = forge::math;

    math::Vec2 closestPointOnSegment(math::Vec2 point, math::Vec2 start, math::Vec2 end)
    {
        const math::Vec2 segment = end - start;
        const float lengthSquared = segment.dot(segment);

        if (lengthSquared == 0.0f)
        {
            return start;
        }

        const float t = std::clamp(
            (point - start).dot(segment) / lengthSquared,
            0.0f,
            1.0f
        );

        return start + segment * t;
    }

    // Handles collinear segments and endpoints touching.
    bool onSegment(math::Vec2 a, math::Vec2 b, math::Vec2 point)
    {
        return
            point.x >= std::min(a.x, b.x) &&
            point.x <= std::max(a.x, b.x) &&
            point.y >= std::min(a.y, b.y) &&
            point.y <= std::max(a.y, b.y);
    }

    bool segmentsIntersect(math::Vec2 aStart, math::Vec2 aEnd, math::Vec2 bStart, math::Vec2 bEnd)
    {
        auto orientation = [](math::Vec2 a, math::Vec2 b, math::Vec2 c)
        {
            return (b - a).cross(c - a);
        };

        const auto oppositeSigns = [](float a, float b)
        {
            return (a > 0.f && b < 0.f) || (a < 0.f && b > 0.f);
        };

        const float o1 = orientation(aStart, aEnd, bStart);
        const float o2 = orientation(aStart, aEnd, bEnd);
        const float o3 = orientation(bStart, bEnd, aStart);
        const float o4 = orientation(bStart, bEnd, aEnd);

        // Proper crossing
        if (oppositeSigns(o1, o2) && oppositeSigns(o3, o4))
        {
            return true;
        }

        // Touching or collinear overlap
        return
            (o1 == 0.f && onSegment(aStart, aEnd, bStart)) ||
            (o2 == 0.f && onSegment(aStart, aEnd, bEnd))   ||
            (o3 == 0.f && onSegment(bStart, bEnd, aStart)) ||
            (o4 == 0.f && onSegment(bStart, bEnd, aEnd));
    }

    float segmentDistanceSquared(math::Vec2 aStart, math::Vec2 aEnd, math::Vec2 bStart, math::Vec2 bEnd)
    {
        if (segmentsIntersect(aStart, aEnd, bStart, bEnd))
        {
            return 0.0f;
        }

        const auto closestAStart = closestPointOnSegment(aStart, bStart, bEnd);
        const auto closestAEnd   = closestPointOnSegment(aEnd,   bStart, bEnd);
        const auto closestBStart = closestPointOnSegment(bStart, aStart, aEnd);
        const auto closestBEnd   = closestPointOnSegment(bEnd,   aStart, aEnd);

        return std::min({
            aStart.distanceSquared(closestAStart),
            aEnd.distanceSquared(closestAEnd),
            bStart.distanceSquared(closestBStart),
            bEnd.distanceSquared(closestBEnd)
        });
    }
}

namespace forge::internal::physics::collision
{
    // Circle vs Circle
    bool intersects(const Circle& a, const Circle& b)
    {
        const float dx = a.centre.x - b.centre.x;
        const float dy = a.centre.y - b.centre.y;

        const float radius = a.radius + b.radius;

        return dx * dx + dy * dy <= radius * radius;
    }

    // AABB vs AABB
    bool intersects(const AABB& a, const AABB& b)
    {
        return
            a.min.x <= b.max.x &&
            a.max.x >= b.min.x &&
            a.min.y <= b.max.y &&
            a.max.y >= b.min.y;
    }

    // Capsule vs Capsule
    bool intersects(const Capsule& a, const Capsule& b)
    {
        const float distance = segmentDistanceSquared(
            a.start,
            a.end,
            b.start,
            b.end
        );

        const float radius = a.radius + b.radius;

        return distance <= radius * radius;
    }

    // Circle vs AABB
    bool intersects(const AABB& box, const Circle& circle)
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

    // AABB vs Capsule
    bool intersects(const AABB& box, const Capsule& capsule)
    {
        auto containsPoint = [](const AABB& box, const math::Vec2& point)
        {
            return
                point.x >= box.min.x &&
                point.x <= box.max.x &&
                point.y >= box.min.y &&
                point.y <= box.max.y;
        };

        // Handle containment
        if (containsPoint(box, capsule.start) || containsPoint(box, capsule.end))
        {
            return true;
        }

        // Calculate the four corners
        const math::Vec2 topLeft     = box.min;
        const math::Vec2 topRight    = { box.max.x, box.min.y };
        const math::Vec2 bottomLeft  = { box.min.x, box.max.y };
        const math::Vec2 bottomRight = box.max;

        const float radiusSquared = capsule.radius * capsule.radius;

        const auto intersectsEdge = [&](math::Vec2 start, math::Vec2 end)
        {
            return segmentDistanceSquared(capsule.start, capsule.end, start, end) <= radiusSquared;
        };

        return // Removes the need to evaluate every side
           intersectsEdge(topLeft,     topRight)    ||
           intersectsEdge(topRight,    bottomRight) ||
           intersectsEdge(bottomRight, bottomLeft)  ||
           intersectsEdge(bottomLeft,  topLeft);
    }

    // Circle vs AABB
    bool intersects(const Circle& circle, const AABB& box)
    {
        return intersects(box, circle);
    }

    // Capsule vs Circle
    bool intersects(const Circle& circle, const Capsule& capsule)
    {
        const math::Vec2 closest = closestPointOnSegment(
            circle.centre,
            capsule.start,
            capsule.end
        );

        const math::Vec2 difference = circle.centre - closest;
        const float radius = capsule.radius + circle.radius;

        return difference.dot(difference) <= radius * radius;
    }

    bool intersects(const Capsule& capsule, const AABB& box)
    {
        return intersects(box, capsule);
    }

    bool intersects(const Capsule& capsule, const Circle& circle)
    {
        return intersects(circle, capsule);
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

