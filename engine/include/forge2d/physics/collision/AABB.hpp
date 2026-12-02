#pragma once

/// @file AABB.hpp
/// @brief Axis-aligned bounding boxes for collision tests.

#include <forge2d/math/Vec2.hpp>

namespace forge::physics::collision
{
    /// @brief An axis-aligned rectangle (its edges are parallel to the X and Y axes), described
    ///        by two opposite corners.
    ///
    /// Use it as a collision shape with `intersects()` and `findIntersection()`. It's a plain
    /// value: cheap to copy, and usually built fresh from an object's position each time it's
    /// tested.
    ///
    /// `min` is the corner with the smallest X and Y and `max` the one with the largest. In
    /// screen space (+Y down), that makes `min` the **top-left** corner and `max` the
    /// **bottom-right**. The box includes its edges.
    ///
    /// The box can't rotate. For a rotated sprite, use a box (or `Circle`) that covers it.
    ///
    /// @code
    /// using namespace forge::physics::collision;
    ///
    /// // The same rectangle the renderer draws with { .position = pos, .scale = size }.
    /// const AABB player = AABB::fromPositionSize(playerPos, { 16, 32 });
    /// const AABB spikes { .min = { 100, 200 }, .max = { 164, 216 } };
    ///
    /// if (intersects(player, spikes)) { hurt(); }
    /// @endcode
    ///
    /// @warning `min` must not be greater than `max` on either axis. An inverted box gives wrong
    ///          results, and testing it against a `Circle` is undefined behaviour.
    struct AABB
    {
        math::Vec2 min{}; ///< Corner with the smallest X and Y (top-left in screen space).
        math::Vec2 max{}; ///< Corner with the largest X and Y (bottom-right in screen space).

        /// @brief Builds a box from its top-left corner and size.
        ///
        /// Matches how `Renderer2D::drawRect()` and `drawSprite()` place an unrotated
        /// `Transform2D`, so a game object's collider lines up with what's drawn.
        ///
        /// @param position Top-left corner (the `min` corner).
        /// @param size     Width and height. Must not be negative, or the box is inverted.
        /// @return The box from @p position to `position + size`.
        [[nodiscard]]
        static AABB fromPositionSize(math::Vec2 position, math::Vec2 size)
        {
            return {
                .min = position,
                .max = {
                    position.x + size.x,
                    position.y + size.y
                }
            };
        }
    };
}
