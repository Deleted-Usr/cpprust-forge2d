#pragma once

/// @file Vec3.hpp
/// @brief 3D vectors for positions, scales and directions.

#include <cmath>

namespace forge::math
{
    /// @brief A 3D vector of floats, used for positions, scales, offsets and directions.
    ///
    /// The vector itself doesn't assume which way each axis points. A default-constructed vector
    /// is `{ 0, 0, 0 }`.
    ///
    /// @code
    /// forge::math::Vec3 position { 0.0f, 2.0f, 5.0f };
    /// forge::math::Vec3 velocity = (target - position).normalized() * speed;
    /// position += velocity * deltaTime;
    /// @endcode
    struct Vec3
    {
        float x = 0.0f; ///< First component.
        float y = 0.0f; ///< Second component.
        float z = 0.0f; ///< Third component.

        /// @brief Creates the zero vector.
        constexpr Vec3() = default;

        /// @brief Creates a vector from its components.
        constexpr Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

        /// @brief Component-wise sum.
        [[nodiscard]]
        constexpr Vec3 operator+(const Vec3& other) const
        {
            return {
                x + other.x,
                y + other.y,
                z + other.z
            };
        }

        /// @brief Component-wise difference.
        [[nodiscard]]
        constexpr Vec3 operator-(const Vec3& other) const
        {
            return {
                x - other.x,
                y - other.y,
                z - other.z
            };
        }

        /// @brief Component-wise product, useful for combining scales.
        ///
        /// For the dot and cross products, use `dot()` and `cross()`.
        [[nodiscard]]
        constexpr Vec3 operator*(const Vec3& other) const
        {
            return {
                x * other.x,
                y * other.y,
                z * other.z
            };
        }

        /// @brief Component-wise quotient.
        ///
        /// Dividing by a zero component follows IEEE float rules (giving infinities or NaN); it
        /// isn't checked.
        [[nodiscard]]
        constexpr Vec3 operator/(const Vec3& other) const
        {
            return {
                x / other.x,
                y / other.y,
                z / other.z
            };
        }

        /// @brief Multiplies every component by @p scalar.
        ///
        /// Only `vector * scalar` is supported, not `scalar * vector`.
        [[nodiscard]]
        constexpr Vec3 operator*(float scalar) const
        {
            return {
                x * scalar,
                y * scalar,
                z * scalar
            };
        }

        /// @brief Divides every component by @p scalar.
        ///
        /// Dividing by zero follows IEEE float rules (giving infinities or NaN); it isn't checked.
        [[nodiscard]]
        constexpr Vec3 operator/(float scalar) const
        {
            return {
                x / scalar,
                y / scalar,
                z / scalar
            };
        }

        /// @brief Adds @p other to this vector.
        constexpr Vec3& operator+=(const Vec3& other)
        {
            x += other.x;
            y += other.y;
            z += other.z;

            return *this;
        }

        /// @brief Subtracts @p other from this vector.
        constexpr Vec3& operator-=(const Vec3& other)
        {
            x -= other.x;
            y -= other.y;
            z -= other.z;

            return *this;
        }

        /// @brief The vector's length (Euclidean magnitude).
        [[nodiscard]]
        float length() const
        {
            return std::sqrt(x * x + y * y + z * z);
        }

        /// @brief The **squared** distance between this point and @p other.
        ///
        /// @return The distance multiplied by itself, never negative. For the actual distance,
        ///         use `(a - b).length()`.
        [[nodiscard]]
        constexpr float distanceSquared(const Vec3& other) const
        {
            const Vec3 difference = *this - other;
            return difference.dot(difference);
        }

        /// @brief Returns a vector pointing the same way with a length of 1.
        ///
        /// @return The unit vector, or `{ 0, 0, 0 }` for the zero vector (rather than NaN).
        [[nodiscard]]
        Vec3 normalized() const
        {
            const float len = length();

            if (len == 0.0f)
            {
                return {};
            }

            return {
                x / len,
                y / len,
                z / len
            };
        }

        /// @brief The dot product with @p other.
        ///
        /// For unit vectors, it is the cosine of the angle between them: `1` for the same
        /// direction, `0` at right angles and `-1` for opposite directions.
        [[nodiscard]]
        constexpr float dot(const Vec3& other) const
        {
            return x * other.x
                 + y * other.y
                 + z * other.z;
        }

        /// @brief The cross product with @p other: a vector at right angles to both.
        ///
        /// The X axis crossed with the Y axis gives the Z axis. The result is `{ 0, 0, 0 }` if
        /// the vectors are parallel, point in opposite directions, or either is zero.
        ///
        /// Its length is the area of the parallelogram the two vectors form. It is only a unit
        /// vector if both inputs are unit vectors at right angles, so normalize it when you need
        /// a direction.
        ///
        /// Order matters: `a.cross(b)` points the opposite way to `b.cross(a)`.
        ///
        /// @code
        /// // The surface normal of a triangle with corners a, b and c.
        /// const forge::math::Vec3 normal = (b - a).cross(c - a).normalized();
        /// @endcode
        [[nodiscard]]
        constexpr Vec3 cross(const Vec3& other) const
        {
            return {
                y * other.z - z * other.y,
                z * other.x - x * other.z,
                x * other.y - y * other.x
            };
        }
    };
}
