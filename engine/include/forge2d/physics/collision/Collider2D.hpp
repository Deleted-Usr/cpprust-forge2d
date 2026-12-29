#pragma once

/// @file Collider2D.hpp
/// @brief Box, circle and capsule colliders, and overlap tests between them.

#include <variant>
#include <optional>

#include <forge2d/math/Vec2.hpp>

namespace forge::physics
{
    /// @brief Settings used to create a box with `Collider2D::box()`.
    struct BoxColliderConfig
    {
        /// Width and height. Zero is allowed; negative or non-finite values are rejected.
        math::Vec2 size   {};

        /// Added to the collider's position to get the box's **top-left corner**.
        math::Vec2 offset {};
    };

    /// @brief Settings used to create a circle with `Collider2D::circle()`.
    struct CircleColliderConfig
    {
        /// Radius. `0` makes a single point; negative or non-finite values are rejected.
        float radius = 0.0f;

        /// Added to the collider's position to get the circle's **centre**.
        math::Vec2 offset {};
    };

    /// @brief The direction a capsule's length runs in.
    enum class CapsuleAxis
    {
        Horizontal, ///< Lying down: the rounded ends are on the left and right.
        Vertical    ///< Standing up: the rounded ends are at the top and bottom.
    };

    /// @brief Settings used to create a capsule with `Collider2D::capsule()`.
    struct CapsuleColliderConfig
    {
        /// Radius of the rounded ends, which is also half the capsule's thickness.
        float radius = 0.0f;

        /// Full length from tip to tip, **including** both rounded ends. Must be at least
        /// `radius * 2`; exactly that makes a circle.
        float length = 0.0f;

        /// Direction the length runs in. Defaults to `Vertical`.
        CapsuleAxis axis = CapsuleAxis::Vertical;

        /// Added to the collider's position to get the capsule's **centre**.
        math::Vec2 offset {};
    };

    /// @brief A box, circle or capsule that can be tested for overlap with any other collider.
    ///
    /// Create one with `box()`, `circle()` or `capsule()`, place it with `setPosition()` or
    /// `withPosition()`, then call `intersects()`. A collider is a plain value: it's cheap to
    /// copy, isn't registered anywhere and doesn't follow a game object by itself. It only
    /// **detects** overlaps; how to respond is up to the game.
    ///
    /// ### Placement
    /// A new collider is at position `{ 0, 0 }`. Position plus offset gives the shape's origin:
    /// - **box:** the top-left corner, like `Renderer2D::drawRect()`;
    /// - **circle and capsule:** the centre, like `Renderer2D::drawCircle()`.
    ///
    /// Use the offset to line a shape up with its object once, then only update the position.
    /// Any coordinate space works, as long as both colliders use the same one, with +Y down.
    ///
    /// ### Limits
    /// Shapes can't be rotated or scaled; a capsule is either horizontal or vertical. Tests only
    /// look at the current positions, so a fast object can pass through a thin one between two
    /// frames.
    ///
    /// @code
    /// using forge::physics::Collider2D;
    ///
    /// // A 16x32 character whose position is its sprite's top-left corner.
    /// Collider2D body = Collider2D::capsule({ .radius = 8, .length = 32, .offset = { 8, 16 } });
    /// const Collider2D spikes = Collider2D::box({ .size = { 64, 16 } }).withPosition({ 100, 200 });
    ///
    /// body.setPosition(player.position);
    /// if (body.intersects(spikes)) { player.hurt(); }
    /// @endcode
    class Collider2D
    {
        public:
            // ---- Creation -----------------------------------------------------

            /// @brief Creates an axis-aligned box at position `{ 0, 0 }`.
            ///
            /// @throws std::invalid_argument If a size is negative, or any value is non-finite.
            [[nodiscard]] static Collider2D box(const BoxColliderConfig&     config);

            /// @brief Creates a circle at position `{ 0, 0 }`.
            ///
            /// @throws std::invalid_argument If the radius is negative, or any value is
            ///         non-finite.
            [[nodiscard]] static Collider2D circle(const CircleColliderConfig&  config);

            /// @brief Creates a capsule (a rectangle with fully rounded ends) at position
            ///        `{ 0, 0 }`.
            ///
            /// Capsules suit characters: the rounded ends don't catch on corners as a box does.
            ///
            /// @throws std::invalid_argument If the radius or length is negative, the length is
            ///         less than `radius * 2`, or any value is non-finite.
            [[nodiscard]] static Collider2D capsule(const CapsuleColliderConfig& config);

            // ---- Placement ----------------------------------------------------

            /// @brief Moves the collider. The offset is kept.
            ///
            /// @throws std::invalid_argument If @p position is non-finite. The collider doesn't
            ///         change.
            void setPosition(math::Vec2 position);

            /// @brief Replaces the offset from the position to the shape's origin.
            ///
            /// @throws std::invalid_argument If @p offset is non-finite. The collider doesn't
            ///         change.
            void setOffset(math::Vec2 offset);

            /// @brief Returns a copy at @p position, leaving this collider where it is.
            ///
            /// Useful for placing a collider as it's created, or testing a move before making it:
            ///
            /// @code
            /// if (!body.withPosition(next).intersects(wall)) { body.setPosition(next); }
            /// @endcode
            ///
            /// @throws std::invalid_argument If @p position is non-finite.
            [[nodiscard]] Collider2D withPosition(math::Vec2 position) const;

            /// @brief Returns a copy covering the same area, with the offset added to the position
            ///        and then cleared.
            ///
            /// @note The shape is kept: a circle or capsule isn't converted to its bounding box.
            [[nodiscard]] Collider2D getBounds() const;

            // ---- Queries ------------------------------------------------------

            /// @brief Whether this collider overlaps or touches @p other.
            ///
            /// Works for every pair of shapes, in either order. Shapes that only share an edge or
            /// a point count as intersecting, and so does one shape entirely inside another.
            [[nodiscard]] bool intersects(const Collider2D& other) const;

            /// @brief The region where two **boxes** overlap.
            ///
            /// @return A box covering the overlap, with zero offset, or `std::nullopt` if the
            ///         boxes don't intersect. Boxes that only touch give a box with zero width or
            ///         height.
            ///
            /// @warning Also returns `std::nullopt` if either collider is a circle or capsule, even
            ///          when they overlap. Use `intersects()` to test those.
            [[nodiscard]] std::optional<Collider2D> findIntersection(const Collider2D& other) const;

            /// @brief The position, not including the offset. See `setPosition()`.
            [[nodiscard]] math::Vec2 getPosition() const;

            /// @brief The offset from the position to the shape's origin. See `setOffset()`.
            [[nodiscard]] math::Vec2 getOffset() const;

            /// @brief The middle of the shape, including the offset, whatever its type.
            [[nodiscard]] math::Vec2 getCentre() const;

            /// @brief Whether this collider was created with `box()`.
            [[nodiscard]] bool isBox() const;

            /// @brief Whether this collider was created with `circle()`.
            [[nodiscard]] bool isCircle() const;

            /// @brief Whether this collider was created with `capsule()`.
            [[nodiscard]] bool isCapsule() const;

            /// @brief The shape's full width and height.
            ///
            /// For a circle, that's its diameter on both axes. For a capsule, it's the length along
            /// its axis and the diameter across it.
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

            struct CapsuleShape
            {
                math::Vec2 halfSegment;
                float radius;
            };

            using Shape = std::variant<
                BoxShape,
                CircleShape,
                CapsuleShape
            >;
            Shape shape_;

            math::Vec2 position_ {};
            math::Vec2 offset_   {};

            Collider2D(Shape shape, math::Vec2 offset);

            [[nodiscard]] math::Vec2 shapeOrigin() const;

    };
}
