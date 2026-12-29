#pragma once

#include <forge2d/math/Vec2.hpp>

#include <physics/collision/internal/AABB.hpp>
#include <physics/collision/internal/Circle.hpp>
#include <physics/collision/internal/Capsule.hpp>

#include <optional>

namespace forge::internal::physics::collision
{
    [[nodiscard]] bool intersects(const Circle&  a, const Circle&  b);
    [[nodiscard]] bool intersects(const AABB&    a, const AABB&    b);
    [[nodiscard]] bool intersects(const Capsule& a, const Capsule& b);

    [[nodiscard]] bool intersects(const AABB& box, const Circle&  circle);
    [[nodiscard]] bool intersects(const AABB& box, const Capsule& capsule);

    [[nodiscard]] bool intersects(const Circle& circle, const AABB&    box);
    [[nodiscard]] bool intersects(const Circle& circle, const Capsule& capsule);

    [[nodiscard]] bool intersects(const Capsule& capsule, const AABB&   box);
    [[nodiscard]] bool intersects(const Capsule& capsule, const Circle& circle);


    [[nodiscard]] std::optional<AABB> findIntersection(const AABB& a, const AABB& b);
}
