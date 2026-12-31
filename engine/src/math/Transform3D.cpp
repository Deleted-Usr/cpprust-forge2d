#include <forge2d/math/Transform3D.hpp>

namespace forge::math
{
    Mat4 Transform3D::matrix() const
    {
        const Mat4 translationMatrix = Mat4::translate(position);
        const Mat4 scaleMatrix       = Mat4::scale(scale);

        // Rightmost first: roll, then pitch, then yaw. Applying yaw last keeps it around the
        // vertical axis, so turning left or right stays level at any pitch.
        const Mat4 rotationMatrix = Mat4::rotateY(rotation.y)
                                  * Mat4::rotateX(rotation.x)
                                  * Mat4::rotate(rotation.z);

        return translationMatrix * rotationMatrix * scaleMatrix;
    }
}
