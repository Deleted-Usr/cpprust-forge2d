#include "TestSupport.hpp"

#include <forge2d/physics/collision/Collider2D.hpp>

#include <limits>
#include <string>

namespace
{
    using forge::math::Vec2;
    using forge::physics::CapsuleAxis;
    using forge::physics::Collider2D;

    Collider2D makeCircle(Vec2 centre, float radius = 0)
    {
        return Collider2D::circle({ .radius = radius }).withPosition(centre);
    }

    Collider2D makeBox(Vec2 min, Vec2 max)
    {
        return Collider2D::box({ .size = max - min }).withPosition(min);
    }

    // length is the full length, including both rounded ends.
    Collider2D makeCapsule(Vec2 centre, float radius, float length, CapsuleAxis axis = CapsuleAxis::Vertical)
    {
        return Collider2D::capsule({ .radius = radius, .length = length, .axis = axis }).withPosition(centre);
    }

    // Checks both argument orders, so every pair also tests the swapped overload.
    void checkPair(const Collider2D& a, const Collider2D& b, bool expected, const std::string& message)
    {
        check(a.intersects(b) == expected, message);
        check(b.intersects(a) == expected, message + " (swapped)");
    }

    bool sameBox(const Collider2D& box, Vec2 min, Vec2 max)
    {
        const auto position = box.getPosition();
        const auto end      = position + box.getSize();

        return box.isBox() && near(position.x, min.x) && near(position.y, min.y) && near(end.x, max.x) && near(end.y, max.y);
    }

    void placementTests()
    {
        const auto box = Collider2D::box({ .size = { 30, 40 }, .offset = { 2, -5 } });
        auto placed    = box.withPosition({ 8, 25 });

        check(near(box.getPosition().x, 0) && near(placed.getOffset().y, -5), "placement copies");
        check(sameBox(placed.getBounds(), { 10, 20 }, { 40, 60 }), "box bounds include offset");
        check(near(placed.getCentre().x, 25) && near(placed.getCentre().y, 40), "box centre");

        const auto point   = Collider2D::box({ .offset = {40, 60} });
        const auto overlap = placed.findIntersection(point);

        check(overlap && sameBox(*overlap, { 40, 60 }, { 40, 60 }), "both offsets applied");

        placed.setOffset({ });

        check(!placed.intersects(point) && !placed.findIntersection(point), "offset change");

        auto circle = Collider2D::circle({ .radius = 2, .offset = { 3, 5 } });
        circle.setPosition({ 3, 20 });

        const auto bounds = circle.getBounds();

        check(bounds.isCircle() && near(bounds.getPosition().x, 6) && near(bounds.getOffset().x, 0) && near(bounds.getSize().y, 4), "circle bounds preserve shape");
        check(circle.intersects(placed) && !circle.findIntersection(placed) && !placed.findIntersection(circle) && !circle.findIntersection(circle), "box-only overlap region");
    }

    void shapeTypeTests()
    {
        const auto box     = makeBox({ 0, 0 }, { 1, 1 });
        const auto circle  = makeCircle({ 0, 0 }, 1);
        const auto capsule = makeCapsule({ 0, 0 }, 1, 4);

        check(box.isBox()         && !box.isCircle()    && !box.isCapsule(),    "box type");
        check(circle.isCircle()   && !circle.isBox()    && !circle.isCapsule(), "circle type");
        check(capsule.isCapsule() && !capsule.isBox()   && !capsule.isCircle(), "capsule type");

        const auto hasSize = [](const Collider2D& collider, Vec2 size)
        {
            return near(collider.getSize().x, size.x) && near(collider.getSize().y, size.y);
        };
        check(hasSize(capsule, { 2, 4 }), "vertical capsule size");
        check(hasSize(makeCapsule({ 5, 5 }, 1, 4, CapsuleAxis::Horizontal), { 4, 2 }), "horizontal capsule size");
        check(hasSize(makeCapsule({ 0, 0 }, 3, 6), { 6, 6 }), "round capsule size matches a circle");
    }

    void capsulePlacementTests()
    {
        // Covers x 11..15 and y 15..25 once placed.
        const auto capsule = Collider2D::capsule({ .radius = 2, .length = 10, .offset = { 3, 5 } });
        auto placed        = capsule.withPosition({ 10, 15 });

        check(near(capsule.getPosition().x, 0) && near(placed.getPosition().x, 10), "capsule placement copies");
        check(near(placed.getCentre().x, 13) && near(placed.getCentre().y, 20), "capsule centre includes offset");
        checkPair(placed, makeCircle({ 13, 25 }), true,  "capsule: offset applied to queries");
        checkPair(placed, makeCircle({ 10, 15 }), false, "capsule: position alone is not the centre");

        const auto bounds = placed.getBounds();
        check(bounds.isCapsule() && near(bounds.getPosition().x, 13) && near(bounds.getPosition().y, 20)&& near(bounds.getOffset().x, 0) && near(bounds.getOffset().y, 0), "capsule bounds preserve shape");
        checkPair(bounds, makeCircle({ 13, 25 }), true, "capsule bounds cover the same area");

        placed.setOffset({ });

        check(near(placed.getCentre().x, 10) && near(placed.getCentre().y, 15), "capsule offset change");
    }

    void validationTests()
    {
        const auto rejects = [](auto operation)
        {
            try
            {
                operation();
            }
            catch (const std::invalid_argument&)
            {
                return true;
            }

            return false;
        };

        const float inf = std::numeric_limits<float>::infinity();

        check(rejects([]  { return Collider2D::box({ .size = {1, -1} }); }),  "negative height");
        check(rejects([]  { return Collider2D::circle({  .radius = -1 }); }), "negative radius");
        check(rejects([]  { return Collider2D::capsule({ .radius = -1,  .length =  4 }); }),   "negative capsule radius");
        check(rejects([]  { return Collider2D::capsule({ .radius = 0,   .length = -4 }); }),   "negative capsule length");
        check(rejects([]  { return Collider2D::capsule({ .radius = 3,   .length =  5 }); }),   "capsule shorter than its diameter");
        check(rejects([&] { return Collider2D::capsule({ .radius = 1,   .length =  inf }); }), "infinite capsule length");
        check(rejects([]  { return Collider2D::capsule({ .radius = NAN, .length =  4 }); }),   "NaN capsule radius");
        check(rejects([&] { return Collider2D::capsule({ .radius = 1,   .length =  4, .offset = { inf, 0 } }); }), "infinite capsule offset");
        check(!rejects([] { return Collider2D::capsule({ .radius = 2,   .length =  4 }); }),   "length equal to the diameter is valid");
        check(!rejects([] { return Collider2D::capsule({ }); }), "zero-size capsule is valid");

        auto box = Collider2D::box({});
        check(rejects([&] { box.setPosition({ inf, 0 }); }), "infinite position");
        check(rejects([&] { box.setOffset({ 0, NAN }); }), "NaN offset");
    }

    void circleCircleTests()
    {
        const auto a = makeCircle({ 0, 0 }, 4);

        check(a.intersects(makeCircle({ 5, 0 },   2)),  "circles: overlapping");
        check(a.intersects(makeCircle({ 10, 0 },  6)),  "circles: touching counts");
        check(!a.intersects(makeCircle({ 11, 0 }, 6)),  "circles: separated");
        check(a.intersects(makeCircle({ 1, 1 },   1)),  "circles: one inside the other");
        check(a.intersects(makeCircle({ 3, 4 },   1)),  "circles: diagonal touching (3-4-5)");
        check(!a.intersects(makeCircle({ 4, 4 },  1)),  "circles: diagonal near miss");

        check(makeCircle({ 2, 0 }).intersects(a), "circles: zero-radius point inside");
        check(makeCircle({ 4, 0 }).intersects(a), "circles: zero-radius point on the edge");

        const auto b = makeCircle({ 7, 1 }, 3);
        check(a.intersects(b) == b.intersects(a), "circles: symmetric");
    }

    void boxBoxTests()
    {
        const auto a = makeBox({ 0, 0 }, { 10, 10 });

        check(a.intersects(makeBox({ 5, 5 },    { 15, 15 })),  "boxes: overlapping");
        check(a.intersects(makeBox({ 2, 2 },    { 4,  4 })),   "boxes: one inside the other");
        check(a.intersects(makeBox({ 10, 3 },   { 20, 7 })),   "boxes: shared edge counts");
        check(a.intersects(makeBox({ 10, 10 },  { 20, 20 })),  "boxes: shared corner counts");
        check(!a.intersects(makeBox({ 11, 0 },  { 20, 10 })),  "boxes: separated on X");
        check(!a.intersects(makeBox({ 0, -20 }, { 10, -1 })),  "boxes: separated on Y");
        check(!a.intersects(makeBox({ 11, 11 }, { 20, 20 })),  "boxes: separated diagonally");
        check(!a.intersects(makeBox({ 5, 11 },  { 15, 20 })),  "boxes: overlap on X only is not a hit");

        const auto b = makeBox({ -5, 8 }, { 3, 12 });
        check(a.intersects(b) && b.intersects(a), "boxes: symmetric");
    }

    void circleBoxTests()
    {
        const auto box = makeBox({ 0, 0 }, { 10, 10 });

        check(makeCircle({ 5, 5}, 1).intersects(box),   "circle/box: centre inside");
        check(makeCircle({ 5, 5 }, 0).intersects(box),   "circle/box: zero-radius point inside");
        check(makeCircle({ 12, 5 }, 3).intersects(box),   "circle/box: overlapping a side");
        check(makeCircle({ 12, 5 }, 2).intersects(box),   "circle/box: touching a side counts");
        check(!makeCircle({ 13, 5 }, 2).intersects(box),   "circle/box: separated from a side");
        check(makeCircle({ 5, 50 }, 100).intersects(box), "circle/box: box inside the circle");

        // Near a corner the test uses the corner point, not the box's corner square.
        check(makeCircle({ 13, 14 }, 5).intersects(box), "circle/box: touching a corner (3-4-5)");
        check(!makeCircle({ 14, 14 }, 5).intersects(box), "circle/box: inside the corner square but outside the corner");

        const auto circle = makeCircle({ 11, -1 }, 2);
        check(circle.intersects(box) == box.intersects(circle), "circle/box: argument order doesn't matter");
        check(box.intersects(makeCircle({ 5, 5 }, 1)), "circle/box: swapped overload");
    }

    void capsuleShapeTests()
    {
        // Zero-radius circles probe single points of the outline.
        const auto vertical = makeCapsule({ 0, 0 }, 2, 10);
        checkPair(vertical, makeCircle({ 0, 0 }),    true,  "capsule: centre");
        checkPair(vertical, makeCircle({ 0, 5 }),    true,  "capsule: bottom tip is half the length away");
        checkPair(vertical, makeCircle({ 0, -5 }),   true,  "capsule: top tip is half the length away");
        checkPair(vertical, makeCircle({ 0, 5.5f }), false, "capsule: beyond the tip");
        checkPair(vertical, makeCircle({ 2, 0 }),    true,  "capsule: side is one radius away");
        checkPair(vertical, makeCircle({ 2.5f, 0  }), false, "capsule: beyond the side");
        checkPair(vertical, makeCircle({ 2, 5 }),    false, "capsule: ends are rounded, not square");

        const auto horizontal = makeCapsule({ 0, 0 }, 2, 10, CapsuleAxis::Horizontal);
        checkPair(horizontal, makeCircle({ 5, 0 }),    true,  "horizontal capsule: tip");
        checkPair(horizontal, makeCircle({ 5.5f, 0 }), false, "horizontal capsule: beyond the tip");
        checkPair(horizontal, makeCircle({ 0, 2 }),    true,  "horizontal capsule: side");
        checkPair(horizontal, makeCircle({ 0, 5 }),    false, "horizontal capsule: not vertical");

        const auto round = makeCapsule({ 0, 0 }, 3, 6);
        checkPair(round, makeCircle({ 3, 0 }), true,  "capsule as a circle: side");
        checkPair(round, makeCircle({ 0, 3 }), true,  "capsule as a circle: tip");
        checkPair(round, makeCircle({ 0, 4 }), false, "capsule as a circle: outside");

        const auto line = makeCapsule({ 0, 0 }, 0, 10);
        checkPair(line, makeCircle({ 0, 5 }), true,  "zero-radius capsule: line end");
        checkPair(line, makeCircle({ 1, 0 }), false, "zero-radius capsule: beside the line");
    }

    void circleCapsuleTests()
    {
        const auto capsule = makeCapsule({ 0, 0 }, 5, 20); // Inner segment: y -5..5.

        checkPair(capsule, makeCircle({ 7, 0 }, 3),    true,  "circle/capsule: overlapping the side");
        checkPair(capsule, makeCircle({ 8, 0 }, 3),    true,  "circle/capsule: touching the side counts");
        checkPair(capsule, makeCircle({ 9, 0 }, 3),    false, "circle/capsule: separated from the side");
        checkPair(capsule, makeCircle({ 0, 13 }, 3),   true,  "circle/capsule: touching the tip counts");
        checkPair(capsule, makeCircle({ 0, 14 }, 3),   false, "circle/capsule: separated from the tip");
        checkPair(capsule, makeCircle({ 6, 13 }, 5),   true,  "circle/capsule: touching the rounded end (6-8-10)");
        checkPair(capsule, makeCircle({ 7, 13 }, 5),   false, "circle/capsule: rounded end near miss");
        checkPair(capsule, makeCircle({ 1, 1 }, 1),    true,  "circle/capsule: circle inside");
        checkPair(capsule, makeCircle({ 0, 0 }, 100),  true,  "circle/capsule: capsule inside");
    }

    void boxCapsuleTests()
    {
        const auto capsule = makeCapsule({ 0, 0 }, 5, 20); // Inner segment: y -5..5.

        checkPair(capsule, makeBox({ 4, -1 }, { 9, 1 }),       true,  "box/capsule: overlapping the side");
        checkPair(capsule, makeBox({ 5, -1 }, { 9, 1 }),       true,  "box/capsule: touching the side counts");
        checkPair(capsule, makeBox({ 6, -1 }, { 9, 1 }),       false, "box/capsule: separated from the side");
        checkPair(capsule, makeBox({ -1, 10 }, { 1, 12 }),     true,  "box/capsule: touching the tip counts");
        checkPair(capsule, makeBox({ -1, 11 }, { 1, 12 }),     false, "box/capsule: separated from the tip");
        checkPair(capsule, makeBox({ 3, 9 }, { 8, 14 }),       true,  "box/capsule: corner touching the rounded end (3-4-5)");
        checkPair(capsule, makeBox({ 4, 9 }, { 8, 14 }),       false, "box/capsule: corner near miss");
        checkPair(capsule, makeBox({ -50, -50 }, { 50, 50 }),  true,  "box/capsule: capsule inside");
        checkPair(capsule, makeBox({ 1, 1 }, { 2, 2 }),        true,  "box/capsule: box inside, clear of the inner segment");
        checkPair(capsule, makeBox({ -50, -1 }, { 50, 1 }),    true,  "box/capsule: capsule passes right through");
        checkPair(capsule, makeBox({ 5, 0 }, { 5, 0 }),        true,  "box/capsule: zero-size box on the edge");

        const auto flat = makeCapsule({ 0, 0 }, 5, 20, CapsuleAxis::Horizontal);
        checkPair(flat, makeBox({ 10, -1 }, { 12, 1 }), true,  "box/horizontal capsule: touching the tip");
        checkPair(flat, makeBox({ -1, 6 }, { 1, 8 }),   false, "box/horizontal capsule: separated from the side");
    }

    void capsuleCapsuleTests()
    {
        const auto a = makeCapsule({ 0, 0 }, 5, 20); // Inner segment: y -5..5.

        checkPair(a, a,                            true,  "capsules: identical");
        checkPair(a, makeCapsule({ 9, 0 }, 5, 20),   true,  "capsules: parallel, overlapping");
        checkPair(a, makeCapsule({ 10, 0 }, 5, 20),  true,  "capsules: parallel, touching counts");
        checkPair(a, makeCapsule({ 11, 0 }, 5, 20),  false, "capsules: parallel, separated");
        checkPair(a, makeCapsule({ 0, 20 }, 5, 20),  true,  "capsules: end to end, touching counts");
        checkPair(a, makeCapsule({ 0, 21 }, 5, 20),  false, "capsules: end to end, separated");
        checkPair(a, makeCapsule({ 6, 18 }, 5, 20),  true,  "capsules: rounded ends touching (6-8-10)");
        checkPair(a, makeCapsule({ 7, 18 }, 5, 20),  false, "capsules: rounded ends near miss");
        checkPair(a, makeCapsule({ 1, 1 }, 1, 4),    true,  "capsules: one inside the other");

        const auto horizontal = CapsuleAxis::Horizontal;
        checkPair(a, makeCapsule({ 0, 0 }, 1, 60, horizontal),   true,  "capsules: crossing");
        checkPair(a, makeCapsule({ 15, 0 }, 5, 20, horizontal),  true,  "capsules: tip touching a side");
        checkPair(a, makeCapsule({ 16, 0 }, 5, 20, horizontal),  false, "capsules: tip separated from a side");

        checkPair(makeCapsule({ 0, 0 }, 5, 20, horizontal), makeCapsule({ 20, 0 }, 5, 20, horizontal), true,"horizontal capsules: end to end, touching");
        checkPair(makeCapsule({ 0, 0 }, 5, 20, horizontal), makeCapsule({ 0, 11 }, 5, 20, horizontal), false,"horizontal capsules: stacked, separated");
    }

    void capsuleFindIntersectionTests()
    {
        const auto box     = makeBox({ 0, 0 }, { 10, 10 });
        const auto capsule = makeCapsule({ 5, 5 }, 2, 8);

        check(capsule.intersects(box) && !capsule.findIntersection(box) && !box.findIntersection(capsule),"findIntersection: box/capsule has no region");
        check(!capsule.findIntersection(makeCircle({ 5, 5 }, 1)) && !makeCircle({ 5, 5 }, 1).findIntersection(capsule),"findIntersection: circle/capsule has no region");
        check(!capsule.findIntersection(capsule), "findIntersection: capsule/capsule has no region");
    }

    void findIntersectionTests()
    {
        const auto a = makeBox({ 0, 0 }, { 10, 10 });

        const auto overlap = a.findIntersection(makeBox({ 6, 4 }, { 15, 8 }));
        check(overlap.has_value() && sameBox(*overlap, { 6, 4 }, { 10, 8 }), "findIntersection: overlap region");

        const auto inside = a.findIntersection(makeBox({ 2, 3 }, { 4, 5 }));
        check(inside.has_value() && sameBox(*inside, { 2, 3 }, {4, 5 }), "findIntersection: contained box is the overlap");

        const auto touching = a.findIntersection(makeBox({ 10, 2 }, { 20, 6 }));
        check(touching.has_value() && sameBox(*touching, { 10, 2 }, { 10, 6 }), "findIntersection: touching gives zero width");

        check(!a.findIntersection(makeBox({ 11, 0 }, { 20, 10 })).has_value(), "findIntersection: separated is nullopt");

        const auto b = makeBox({ -3, 7 }, { 5, 20 });
        const auto ab = a.findIntersection(b);
        const auto ba = b.findIntersection(a);
        check(ab && ba && sameBox(*ab, ba->getPosition(), ba->getPosition() + ba->getSize()), "findIntersection: symmetric");
    }
}

int main()
{
    try
    {
        shapeTypeTests();
        placementTests();
        capsulePlacementTests();
        validationTests();
        circleCircleTests();
        boxBoxTests();
        circleBoxTests();
        capsuleShapeTests();
        circleCapsuleTests();
        boxCapsuleTests();
        capsuleCapsuleTests();
        findIntersectionTests();
        capsuleFindIntersectionTests();

        std::cout << "Collision tests passed (" << checks << " checks)\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
