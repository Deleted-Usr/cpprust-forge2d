#include "TestSupport.hpp"

#include <forge2d/math/Math.hpp>
#include <forge2d/math/Transform2D.hpp>
#include <forge2d/math/Transform3D.hpp>

namespace
{
    using namespace forge::math;

    Vec3 apply(const Mat4& matrix, Vec3 value, float w = 1.0f)
    {
        const Vec4 result = matrix * Vec4{value.x, value.y, value.z, w};
        return {result.x, result.y, result.z};
    }

    bool same(Vec3 a, Vec3 b)
    {
        return near(a.x, b.x) && near(a.y, b.y) && near(a.z, b.z);
    }

    constexpr Vec3 Right    { 1,  0,  0 };
    constexpr Vec3 Up       { 0,  1,  0 };
    constexpr Vec3 Backward { 0,  0,  1 };
    constexpr Vec3 Forward  { 0,  0, -1 };
    constexpr Vec3 Left     {-1,  0,  0 };

    void mat4Tests()
    {
        const float quarter = radians(90.0f);

        check(same(apply(Mat4::translate(Vec3{1, 2, 3}), {10, 20, 30}), {11, 22, 33}), "3D translate moves points");
        check(same(apply(Mat4::translate(Vec3{1, 2, 3}), {10, 20, 30}, 0), {10, 20, 30}), "3D translate leaves directions");
        check(same(apply(Mat4::scale(Vec3{2, 3, 4}), {1, 1, 1}), {2, 3, 4}), "3D scale");

        check(same(apply(Mat4::rotateX(quarter), Up), Backward),    "rotateX turns +Y towards +Z");
        check(same(apply(Mat4::rotateX(quarter), Right), Right),    "rotateX leaves the X axis");
        check(same(apply(Mat4::rotateY(quarter), Backward), Right), "rotateY turns +Z towards +X");
        check(same(apply(Mat4::rotateY(quarter), Up), Up),          "rotateY leaves the Y axis");
        check(same(apply(Mat4::rotate(quarter), Right), Up),        "rotate turns +X towards +Y");

        // The Vec2 overloads must still leave Z alone.
        check(same(apply(Mat4::translate(Vec2{1, 2}), {0, 0, 5}), {1, 2, 5}), "2D translate keeps Z");
        check(same(apply(Mat4::scale(Vec2{2, 3}), {1, 1, 5}), {2, 3, 5}),     "2D scale keeps Z");
    }

    void transform3DTests()
    {
        const float quarter = radians(90.0f);

        check(same(apply(Transform3D{}.matrix(), {1, 2, 3}), {1, 2, 3}), "default transform changes nothing");

        const Transform3D placed{.position = {10, 20, 30}, .scale = {2, 3, 4}};
        check(same(apply(placed.matrix(), {1, 1, 1}), {12, 23, 34}), "scaled, then moved");

        // Scale and position differ on every axis, so any other order gives another answer.
        const Transform3D all{.position = {10, 20, 30}, .rotation = {0, quarter, 0}, .scale = {2, 3, 4}};
        check(same(apply(all.matrix(), {1, 1, 1}), {14, 23, 28}), "scaled, then rotated, then moved");

        const Transform3D yaw{.rotation = {0, quarter, 0}};
        check(same(apply(yaw.matrix(), Forward), Left), "positive yaw turns left");

        const Transform3D pitch{.rotation = {quarter, 0, 0}};
        check(same(apply(pitch.matrix(), Forward), Up), "positive pitch looks up");

        const Transform3D roll{.rotation = {0, 0, quarter}};
        check(same(apply(roll.matrix(), Right), Up), "positive roll raises the right side");

        // Each pair of axes gives a different result if its order is swapped.
        const Transform3D yawPitch{.rotation = {quarter, quarter, 0}};
        check(same(apply(yawPitch.matrix(), Up), Right), "pitch before yaw");

        const Transform3D pitchRoll{.rotation = {quarter, 0, quarter}};
        check(same(apply(pitchRoll.matrix(), Right), Backward), "roll before pitch");

        const Transform3D yawRoll{.rotation = {0, quarter, quarter}};
        check(same(apply(yawRoll.matrix(), Right), Up), "roll before yaw");

        const Transform3D level{.rotation = {radians(30.0f), radians(70.0f), 0}};
        check(near(apply(level.matrix(), Right).y, 0), "yaw stays level when pitched");
    }

    void transform2DTests()
    {
        const Transform2D transform{.position = {10, 20}, .rotation = radians(90.0f), .scale = {2, 3}};
        check(same(apply(transform.matrix(), {1, 1, 0}), {7, 22, 0}), "2D scaled, then rotated, then moved");
    }
}

int main()
{
    try
    {
        mat4Tests();
        transform3DTests();
        transform2DTests();

        std::cout << "Math tests passed (" << checks << " checks)\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
