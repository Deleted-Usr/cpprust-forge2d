#pragma once

/// @file Transform3D.hpp
/// @brief Position, rotation, and scale of a 3D object.

#include <forge2d/math/Mat4.hpp>
#include <forge2d/math/Vec3.hpp>

namespace forge::math
{
    /// @brief Where a 3D object is, how it's turned and how big it is.
    ///
    /// `Renderer3D`'s draw functions take one to place each mesh in the world. There, `position` is
    /// where the mesh's **origin** (usually its centre) goes, `scale` multiplies its size on each
    /// axis, and `rotation` turns it around that origin.
    ///
    /// ### Coordinates
    ///
    /// 3D space is **right-handed**: +X points right, +Y points **up** and +Z points backward,
    /// towards the viewer, so forward is -Z. This differs from 2D, where +Y points down.
    ///
    /// Designated initialisers keep calls readable, and any field left out keeps its default:
    ///
    /// @code
    /// using forge::math::radians;
    ///
    /// renderer.drawCube(
    ///     forge::math::Transform3D {
    ///         .position = { 16.0f, 24.5f, 10.3f },
    ///         .rotation = { radians(90.0f), radians(-45.0f), 0.0f },
    ///         .scale    = { 1.0f, 2.0f, 1.0f }   // twice as tall
    ///     },
    ///     forge::colours::Blue
    /// );
    /// @endcode
    struct Transform3D
    {
        /// Translation, in world units. Defaults to `{ 0, 0, 0 }`.
        Vec3 position {
            0.0f,
            0.0f,
            0.0f
        };

        /// Rotation around each axis, in **radians**: `x` is pitch, `y` is yaw and `z` is roll.
        /// Use `math::radians()` to write angles in degrees. Defaults to `{ 0, 0, 0 }`.
        ///
        /// A positive angle turns counter-clockwise when looking from the positive end of that
        /// axis towards the origin. For example, a positive `y` turns an object to its left.
        ///
        /// Roll is applied first, then pitch, then yaw, so yaw always turns around the vertical
        /// axis. At a pitch of ±90 degrees, yaw and roll turn around the same line (gimbal lock).
        Vec3 rotation {
            0.0f,
            0.0f,
            0.0f
        };

        /// Scale on each axis: `x` is width, `y` is height and `z` is depth. `1` keeps the mesh's
        /// own size, and a negative value mirrors it. Defaults to `{ 1, 1, 1 }`.
        Vec3 scale {
            1.0f,
            1.0f,
            1.0f
        };

        /// @brief Builds the matrix for this transform.
        ///
        /// @return `translate(position) * rotate(rotation) * scale(scale)`: points are scaled,
        ///         then rotated around the origin, then moved by `position`. The rotation is
        ///         `rotateY(rotation.y) * rotateX(rotation.x) * rotate(rotation.z)`.
        [[nodiscard]]
        Mat4 matrix() const;
    };
}
