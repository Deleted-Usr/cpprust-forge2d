#include "TestSupport.hpp"

#include <forge2d/physics/collision/Collider2D.hpp>

#include <limits>

namespace
{
    using forge::math::Vec2;
    using forge::physics::Collider2D;

    Collider2D makeCircle(Vec2 centre, float radius = 0)
    {
        return Collider2D::circle({ .radius = radius }).withPosition(centre);
    }

    Collider2D makeBox(Vec2 min, Vec2 max)
    {
        return Collider2D::box({ .size = max - min }).withPosition(min);
    }

    bool sameBox(const Collider2D& box, Vec2 min, Vec2 max)
    {
        const auto position = box.getPosition();
        const auto end = position + box.getSize();
        return box.isBox() && near(position.x, min.x) && near(position.y, min.y) &&
               near(end.x, max.x) && near(end.y, max.y);
    }

    void placementTests()
    {
        const auto box = Collider2D::box({ .size = {30, 40}, .offset = {2, -5} });
        auto placed = box.withPosition({8, 25});
        check(near(box.getPosition().x, 0) && near(placed.getOffset().y, -5), "placement copies");
        check(sameBox(placed.getBounds(), {10, 20}, {40, 60}), "box bounds include offset");
        check(near(placed.getCentre().x, 25) && near(placed.getCentre().y, 40), "box centre");

        const auto point = Collider2D::box({ .offset = {40, 60} });
        const auto overlap = placed.findIntersection(point);
        check(overlap && sameBox(*overlap, {40, 60}, {40, 60}), "both offsets applied");
        placed.setOffset({});
        check(!placed.intersects(point) && !placed.findIntersection(point), "offset change");

        auto circle = Collider2D::circle({ .radius = 2, .offset = {3, 5} });
        circle.setPosition({3, 20});
        const auto bounds = circle.getBounds();
        check(bounds.isCircle() && near(bounds.getPosition().x, 6) && near(bounds.getOffset().x, 0)
              && near(bounds.getSize().y, 4), "circle bounds preserve shape");
        check(circle.intersects(placed) && !circle.findIntersection(placed) &&
              !placed.findIntersection(circle) && !circle.findIntersection(circle), "box-only overlap region");
    }

    void validationTests()
    {
        const auto rejects = [](auto operation)
        {
            try { operation(); }
            catch (const std::invalid_argument&) { return true; }
            return false;
        };
        const float inf = std::numeric_limits<float>::infinity();
        check(rejects([] { return Collider2D::box({ .size = {1, -1} }); }), "negative height");
        check(rejects([] { return Collider2D::circle({ .radius = -1 }); }), "negative radius");
        auto box = Collider2D::box({});
        check(rejects([&] { box.setPosition({inf, 0}); }), "infinite position");
        check(rejects([&] { box.setOffset({0, NAN}); }), "NaN offset");
    }

    void circleCircleTests()
    {
        const auto a = makeCircle({0, 0}, 4);

        check(a.intersects(makeCircle({5, 0}, 2)),  "circles: overlapping");
        check(a.intersects(makeCircle({10, 0}, 6)),  "circles: touching counts");
        check(!a.intersects(makeCircle({11, 0}, 6)),  "circles: separated");
        check(a.intersects(makeCircle({1, 1}, 1)),  "circles: one inside the other");
        check(a.intersects(makeCircle({3, 4}, 1)),  "circles: diagonal touching (3-4-5)");
        check(!a.intersects(makeCircle({4, 4}, 1)),  "circles: diagonal near miss");

        check(makeCircle({2, 0}).intersects(a), "circles: zero-radius point inside");
        check(makeCircle({4, 0}).intersects(a), "circles: zero-radius point on the edge");

        const auto b = makeCircle({7, 1}, 3);
        check(a.intersects(b) == b.intersects(a), "circles: symmetric");
    }

    void boxBoxTests()
    {
        const auto a = makeBox({0, 0}, {10, 10});

        check(a.intersects(makeBox({5, 5}, {15, 15})),  "boxes: overlapping");
        check(a.intersects(makeBox({2, 2}, {4,  4})),   "boxes: one inside the other");
        check(a.intersects(makeBox({10, 3}, {20, 7})),   "boxes: shared edge counts");
        check(a.intersects(makeBox({10, 10}, {20, 20})),  "boxes: shared corner counts");
        check(!a.intersects(makeBox({11, 0}, {20, 10})),  "boxes: separated on X");
        check(!a.intersects(makeBox({0, -20}, {10, -1})),  "boxes: separated on Y");
        check(!a.intersects(makeBox({11, 11}, {20, 20})),  "boxes: separated diagonally");
        check(!a.intersects(makeBox({5, 11}, {15, 20})),  "boxes: overlap on X only is not a hit");

        const auto b = makeBox({-5, 8}, {3, 12});
        check(a.intersects(b) && b.intersects(a), "boxes: symmetric");
    }

    void circleBoxTests()
    {
        const auto box = makeBox({0, 0}, {10, 10});

        check(makeCircle({5, 5}, 1).intersects(box),   "circle/box: centre inside");
        check(makeCircle({5, 5}, 0).intersects(box),   "circle/box: zero-radius point inside");
        check(makeCircle({12, 5}, 3).intersects(box),   "circle/box: overlapping a side");
        check(makeCircle({12, 5}, 2).intersects(box),   "circle/box: touching a side counts");
        check(!makeCircle({13, 5}, 2).intersects(box),   "circle/box: separated from a side");
        check(makeCircle({5, 50}, 100).intersects(box), "circle/box: box inside the circle");

        // Near a corner the test uses the corner point, not the box's corner square.
        check(makeCircle({13, 14}, 5).intersects(box), "circle/box: touching a corner (3-4-5)");
        check(!makeCircle({14, 14}, 5).intersects(box), "circle/box: inside the corner square but outside the corner");

        const auto circle = makeCircle({11, -1}, 2);
        check(circle.intersects(box) == box.intersects(circle), "circle/box: argument order doesn't matter");
        check(box.intersects(makeCircle({5, 5}, 1)), "circle/box: swapped overload");
    }

    void findIntersectionTests()
    {
        const auto a = makeBox({0, 0}, {10, 10});

        const auto overlap = a.findIntersection(makeBox({6, 4}, {15, 8}));
        check(overlap.has_value() && sameBox(*overlap, {6, 4}, {10, 8}), "findIntersection: overlap region");

        const auto inside = a.findIntersection(makeBox({2, 3}, {4, 5}));
        check(inside.has_value() && sameBox(*inside, {2, 3}, {4, 5}), "findIntersection: contained box is the overlap");

        const auto touching = a.findIntersection(makeBox({10, 2}, {20, 6}));
        check(touching.has_value() && sameBox(*touching, {10, 2}, {10, 6}), "findIntersection: touching gives zero width");

        check(!a.findIntersection(makeBox({11, 0}, {20, 10})).has_value(), "findIntersection: separated is nullopt");

        const auto b = makeBox({-3, 7}, {5, 20});
        const auto ab = a.findIntersection(b);
        const auto ba = b.findIntersection(a);
        check(ab && ba && sameBox(*ab, ba->getPosition(), ba->getPosition() + ba->getSize()), "findIntersection: symmetric");
    }
}

int main()
{
    try
    {
        placementTests();
        validationTests();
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
