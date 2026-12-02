#pragma once

/// @file Collisions2D.hpp
/// @brief Overlap tests between circles and axis-aligned boxes.

#include <optional>

#include <forge2d/physics/collision/Circle.hpp>
#include <forge2d/physics/collision/AABB.hpp>

/// @brief Simple 2D collision detection: overlap tests between `Circle` and `AABB` shapes.
///
/// These are standalone functions with no world, registry or state: game code builds shapes
/// from its own objects and tests the pairs it cares about. They only **detect** overlaps;
/// moving objects apart or bouncing them off each other is up to the game.
///
/// All tests have these rules in common:
/// - Shapes that only **touch** (share an edge or a point) count as intersecting.
/// - Any coordinate space works, as long as both shapes use the same one (usually world
///   units).
/// - Tests are instantaneous. A fast object can pass completely through a thin one between
///   two frames without a test ever seeing them overlap.
/// - They're cheap, allocate nothing and are thread-safe.
///
/// @code
/// using namespace forge::physics::collision;
///
/// for (Bullet& bullet : bullets)
/// {
///     for (Enemy& enemy : enemies)
///     {
///         if (intersects(bullet.collider(), enemy.collider()))   // Circle vs Circle
///         {
///             enemy.hit();
///             bullet.destroy();
///         }
///     }
/// }
/// @endcode
namespace forge::physics::collision
{
    using collision::Circle;
    using collision::AABB;

    /// @brief Whether two circles overlap or touch.
    ///
    /// @pre Both radii are zero or positive.
    [[nodiscard]] bool intersects(const Circle& a, const Circle& b);

    /// @brief Whether two boxes overlap or touch.
    ///
    /// Boxes that only share an edge count as intersecting. Use `findIntersection()` to also
    /// get the overlapping region.
    ///
    /// @pre In both boxes, `min` is not greater than `max` on either axis.
    [[nodiscard]] bool intersects(const AABB& a, const AABB& b);

    /// @brief Whether a circle and a box overlap or touch.
    ///
    /// Finds the point in @p box closest to the circle's centre and checks whether it's within
    /// the radius, so a circle near a corner is tested against the rounded corner, not the
    /// box's full corner square. A circle whose centre is inside the box always intersects.
    ///
    /// @pre @p box's `min` is not greater than its `max` on either axis (otherwise the
    ///      behaviour is undefined), and the radius is zero or positive.
    [[nodiscard]] bool intersects(const Circle& circle, const AABB& box);

    /// @brief Same as `intersects(const Circle&, const AABB&)`, with the arguments swapped.
    [[nodiscard]] bool intersects(const AABB& box, const Circle& circle);

    /// @brief The region where two boxes overlap.
    ///
    /// Useful for resolving a collision: the overlap's narrower side (`max - min`) is usually
    /// the direction and distance to push one box out of the other.
    ///
    /// @code
    /// if (const auto overlap = findIntersection(player, wall))
    /// {
    ///     const forge::math::Vec2 depth = overlap->max - overlap->min;
    ///     // ... move the player back along the axis with the smaller depth ...
    /// }
    /// @endcode
    ///
    /// @return The overlapping box, or `std::nullopt` if the boxes don't intersect. Boxes that
    ///         only touch return a box with zero width or height.
    ///
    /// @pre In both boxes, `min` is not greater than `max` on either axis.
    [[nodiscard]] std::optional<AABB> findIntersection(const AABB& a, const AABB& b);
}
