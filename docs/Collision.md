# Collision

`forge::physics::Collider2D` tests axis-aligned boxes, circles and capsules for overlap.
Game code chooses which pairs to test and how to respond.

```cpp
#include <forge2d/physics/collision/Collider2D.hpp>

using forge::physics::Collider2D;

auto paddle = Collider2D::box({ .size = {14, 100} }).withPosition({30, 250});
auto ball = Collider2D::circle({ .radius = 10 });
ball.setPosition({54, 300});

bool hit = ball.intersects(paddle); // true, touching the right edge
```

## Shapes

| Shape   | Created with            | Settings                             | Origin          |
| ------- | ----------------------- | ------------------------------------ | --------------- |
| Box     | `Collider2D::box()`     | `size`, `offset`                     | Top-left corner |
| Circle  | `Collider2D::circle()`  | `radius`, `offset`                   | Centre          |
| Capsule | `Collider2D::capsule()` | `radius`, `length`, `axis`, `offset` | Centre          |

A capsule is a rectangle with fully rounded ends. It suits characters, because the
ends slide past corners that a box would catch on.

```cpp
using forge::physics::CapsuleAxis;

// 16 wide and 32 tall. Capsules are vertical by default.
auto standing = Collider2D::capsule({ .radius = 8, .length = 32 });

// 32 wide and 16 tall.
auto sliding = Collider2D::capsule({
    .radius = 8, .length = 32, .axis = CapsuleAxis::Horizontal
});
```

`length` is the full distance from tip to tip, including both rounded ends, so it
must be at least twice the radius. At exactly twice the radius the capsule is a circle.

Dimensions and radii can be zero. Negative dimensions or radii, capsules shorter
than their diameter and non-finite inputs throw `std::invalid_argument`.

## Placement

A collider starts at position `{0, 0}`. The sum of position and offset gives
the top-left corner of a box, or the centre of a circle or capsule. Use the same coordinate
space for both colliders. Placement translates the shape without scaling or rotating it.

```cpp
// Place a circle in the middle of a 32 by 32 sprite.
auto body = Collider2D::circle({ .radius = 12, .offset = {16, 16} });
body.setPosition({100, 50});
auto next = body.withPosition({102, 50}); // body stays at {100, 50}
```

- `setPosition()` and `setOffset()` change the collider in place.
- `getPosition()` and `getOffset()` return the two placement values.
- `getBounds()` returns a copy with the offset added to the position and the
  offset cleared. The shape is kept: a circle or capsule does not become a box.
- `getCentre()` includes the offset. `getSize()` gives the full width and
  height: the diameter on both axes for a circle, or the length along the axis and
  the diameter across it for a capsule.
- `isBox()`, `isCircle()` and `isCapsule()` identify the shape.

## Queries

`a.intersects(b)` works in either order for every shape pair. Touching counts,
including a shared box corner, and so does one shape inside another. Circle and
capsule tests use the actual rounded outline, so a ball can pass close to a paddle
corner without touching it.

`a.findIntersection(b)` returns an `std::optional<Collider2D>` containing the
overlap box in the same coordinate space, with zero offset. Boxes touching at
an edge produce a zero-width or zero-height box. Separated boxes and any pair
involving a circle or capsule return `std::nullopt`, even if they overlap.

```cpp
auto a = Collider2D::box({ .size = {10, 10} });
auto b = a.withPosition({6, 4});
auto overlap = a.findIntersection(b); // position {6, 4}, size {4, 6}
```

## Limits

Colliders cannot be rotated or scaled, and capsules are only horizontal or vertical.
There is no collision response or broad phase.

Queries check only the current placements. For fast objects, use short simulation
steps as in [Pong](../games/pong/src/PongMatch.cpp) to reduce missed contacts.
