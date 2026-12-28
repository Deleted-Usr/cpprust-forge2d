#pragma once

/// @file Collider2D.hpp
/// @brief Lightweight placed box or circle colliders.

#include <variant>
#include <optional>

#include <forge2d/math/Vec2.hpp>

namespace forge::physics
{
    /// @brief An unrotated box, with offset measured to its top-left corner.
    struct BoxColliderConfig
    {
        math::Vec2 size   {};
        math::Vec2 offset {};
    };

    /// @brief A circle, with offset measured to its centre.
    struct CircleColliderConfig
    {
        float radius = 0.0f;
        math::Vec2 offset {};
    };

    /// @brief A value-type collider. Position is a placement origin; offset is relative to it.
    /// Both operands of a collision query must be placed in the same coordinate space.
    /// Boxes are axis-aligned and circles keep their radius; placement is translation only.
    class Collider2D
    {
        public:
            [[nodiscard]] static Collider2D box    (const BoxColliderConfig&    config);
            [[nodiscard]] static Collider2D circle (const CircleColliderConfig& config);

            void setPosition (math::Vec2 position);
            void setOffset   (math::Vec2 offset);

            [[nodiscard]] Collider2D withPosition(math::Vec2 position) const;

            /// Returns the same shape with its offset folded into its position.
            [[nodiscard]] Collider2D getBounds() const;

            /// Touching counts as an intersection.
            [[nodiscard]] bool intersects(const Collider2D& other) const;

            /// Returns the overlap box, or nullopt for separated boxes or either circle.
            [[nodiscard]] std::optional<Collider2D> findIntersection(const Collider2D& other) const;

            [[nodiscard]] math::Vec2 getPosition() const;
            [[nodiscard]] math::Vec2 getOffset()   const;
            [[nodiscard]] math::Vec2 getCentre()   const;

            [[nodiscard]] bool isBox()    const;
            [[nodiscard]] bool isCircle() const;

            /// Box dimensions or the circle diameter on both axes.
            [[nodiscard]] math::Vec2 getSize() const;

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

            [[nodiscard]] math::Vec2 shapeOrigin() const;

    };
}
