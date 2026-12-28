#pragma once

#include <variant>

#include <forge2D/math/Vec2.hpp>

/// @file Collider2D.hpp
/// @brief Placeholder for a future collider component. Not part of the usable API yet.

namespace forge::physics
{
    struct BoxColliderConfig
    {
        math::Vec2 size;
        math::Vec2 offset {};
    };

    struct CircleColliderConfig
    {
        float radius;
        math::Vec2 offset {};
    };

    /// @brief DO NOT USE - Currently not in use and is unfinished
    ///
    /// Reserved for a future collider type. It has no members or behaviour yet. Use `Circle`
    /// and `AABB` with the functions in `Collisions2D.hpp` instead.
    class Collider2D
    {
        public:
            [[nodiscard]] static Collider2D box    (const BoxColliderConfig&    config);
            [[nodiscard]] static Collider2D circle (const CircleColliderConfig& config);

            bool  intersects       (const Collider2D& other) const;
            float findIntersection (const Collider2D& other) const;

            [[nodiscard]] math::Vec2 getPosition() const;
            [[nodiscard]] math::Vec2 getOffset()   const;
            [[nodiscard]] math::Vec2 getCentre()   const;

        private:
            struct BoxShape
            {
                math::Vec2 size;
            };

            struct CircleShape
            {
                float radius;
            };

            using Shape = std::variant<BoxShape, CircleShape>;
            Shape shape_;

            math::Vec2 position_ {};
            math::Vec2 offset_   {};

            Collider2D(Shape shape, math::Vec2 offset);

    };
}
