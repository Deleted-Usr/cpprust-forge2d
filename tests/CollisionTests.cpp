#include "TestSupport.hpp"

#include <forge2d/physics/collision/Collisions2D.hpp>

#include <optional>

namespace
{
    using namespace forge::physics::collision;

    bool sameBox(const AABB& box, forge::math::Vec2 min, forge::math::Vec2 max)
    {
        return near(box.min.x, min.x) && near(box.min.y, min.y) &&
               near(box.max.x, max.x) && near(box.max.y, max.y);
    }

    void fromPositionSizeTests()
    {
        const AABB box = AABB::fromPositionSize({10, 20}, {30, 40});
        check(sameBox(box, {10, 20}, {40, 60}), "fromPositionSize: min is position, max is position + size");

        const AABB point = AABB::fromPositionSize({5, 5}, {0, 0});
        check(sameBox(point, {5, 5}, {5, 5}), "fromPositionSize: zero size gives a point box");
    }

    void circleCircleTests()
    {
        const Circle a{.centre = {0, 0}, .radius = 4};

        check(intersects(a,  Circle{.centre  = {5, 0},  .radius = 2}),  "circles: overlapping");
        check(intersects(a,  Circle{.centre  = {10, 0}, .radius = 6}),  "circles: touching counts");
        check(!intersects(a, Circle{.centre  = {11, 0}, .radius = 6}),  "circles: separated");
        check(intersects(a,  Circle{.centre  = {1, 1},  .radius = 1}),  "circles: one inside the other");
        check(intersects(a,  Circle{.centre  = {3, 4},  .radius = 1}),  "circles: diagonal touching (3-4-5)");
        check(!intersects(a, Circle{.centre  = {4, 4},  .radius = 1}),  "circles: diagonal near miss");

        check(intersects(Circle{.centre = {2, 0}}, a), "circles: zero-radius point inside");
        check(intersects(Circle{.centre = {4, 0}}, a), "circles: zero-radius point on the edge");

        const Circle b{.centre = {7, 1}, .radius = 3};
        check(intersects(a, b) == intersects(b, a), "circles: symmetric");
    }

    void boxBoxTests()
    {
        const AABB a{.min = {0, 0}, .max = {10, 10}};

        check(intersects(a,  AABB{.min  = {5, 5},   .max = {15, 15}}),  "boxes: overlapping");
        check(intersects(a,  AABB{.min  = {2, 2},   .max = {4,  4}}),   "boxes: one inside the other");
        check(intersects(a,  AABB{.min  = {10, 3},  .max = {20, 7}}),   "boxes: shared edge counts");
        check(intersects(a,  AABB{.min  = {10, 10}, .max = {20, 20}}),  "boxes: shared corner counts");
        check(!intersects(a, AABB{.min = {11, 0},   .max = {20, 10}}),  "boxes: separated on X");
        check(!intersects(a, AABB{.min = {0, -20},  .max = {10, -1}}),  "boxes: separated on Y");
        check(!intersects(a, AABB{.min = {11, 11},  .max = {20, 20}}),  "boxes: separated diagonally");
        check(!intersects(a, AABB{.min = {5, 11},   .max = {15, 20}}),  "boxes: overlap on X only is not a hit");

        const AABB b{.min = {-5, 8}, .max = {3, 12}};
        check(intersects(a, b) && intersects(b, a), "boxes: symmetric");
    }

    void circleBoxTests()
    {
        const AABB box{.min = {0, 0}, .max = {10, 10}};

        check(intersects(Circle{.centre  = {5, 5},  .radius = 1}, box),   "circle/box: centre inside");
        check(intersects(Circle{.centre  = {5, 5},  .radius = 0}, box),   "circle/box: zero-radius point inside");
        check(intersects(Circle{.centre  = {12, 5}, .radius = 3}, box),   "circle/box: overlapping a side");
        check(intersects(Circle{.centre  = {12, 5}, .radius = 2}, box),   "circle/box: touching a side counts");
        check(!intersects(Circle{.centre = {13, 5}, .radius = 2}, box),   "circle/box: separated from a side");
        check(intersects(Circle{.centre  = {5, 50}, .radius = 100}, box), "circle/box: box inside the circle");

        // Near a corner the test uses the corner point, not the box's corner square.
        check(intersects(Circle{.centre  = {13, 14}, .radius = 5}, box), "circle/box: touching a corner (3-4-5)");
        check(!intersects(Circle{.centre = {14, 14}, .radius = 5}, box), "circle/box: inside the corner square but outside the corner");

        const Circle circle{.centre = {11, -1}, .radius = 2};
        check(intersects(circle, box) == intersects(box, circle), "circle/box: argument order doesn't matter");
        check(intersects(box, Circle{.centre = {5, 5}, .radius = 1}), "circle/box: swapped overload");
    }

    void findIntersectionTests()
    {
        const AABB a{.min = {0, 0}, .max = {10, 10}};

        const auto overlap = findIntersection(a, AABB{.min = {6, 4}, .max = {15, 8}});
        check(overlap.has_value() && sameBox(*overlap, {6, 4}, {10, 8}), "findIntersection: overlap region");

        const auto inside = findIntersection(a, AABB{.min = {2, 3}, .max = {4, 5}});
        check(inside.has_value() && sameBox(*inside, {2, 3}, {4, 5}), "findIntersection: contained box is the overlap");

        const auto touching = findIntersection(a, AABB{.min = {10, 2}, .max = {20, 6}});
        check(touching.has_value() && sameBox(*touching, {10, 2}, {10, 6}), "findIntersection: touching gives zero width");

        check(!findIntersection(a, AABB{.min = {11, 0}, .max = {20, 10}}).has_value(), "findIntersection: separated is nullopt");

        const AABB b{.min = {-3, 7}, .max = {5, 20}};
        const auto ab = findIntersection(a, b);
        const auto ba = findIntersection(b, a);
        check(ab && ba && sameBox(*ab, ba->min, ba->max), "findIntersection: symmetric");
    }
}

int main()
{
    try
    {
        fromPositionSizeTests();
        circleCircleTests();
        boxBoxTests();
        circleBoxTests();
        findIntersectionTests();

        std::cout << "Collision tests passed (" << checks << " checks)\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
