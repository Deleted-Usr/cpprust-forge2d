#pragma once

/// @file Circle.hpp
/// @brief Circles for collision tests.

#include <forge2d/math/Vec2.hpp>

namespace forge::physics::collision
{
    /// @brief A circle described by its centre and radius.
    ///
    /// Use it as a collision shape with `intersects()`. Circles are the cheapest shape to test
    /// and look the same at any rotation, so they suit bullets, coins and round enemies. The
    /// circle includes its edge.
    ///
    /// @code
    /// // A collider that matches renderer.drawCircle(position, radius, colour).
    /// forge::physics::collision::Circle collider() const
    /// {
    ///     return { .centre = position, .radius = radius };
    /// }
    /// @endcode
    ///
    /// @warning `radius` must not be negative. Tests don't check it and can give wrong results.
    struct Circle
    {
        math::Vec2 centre{};  ///< Centre point.
        float radius = 0.0f;  ///< Radius, in the same units as `centre`. `0` makes the circle a point.
    };
}
