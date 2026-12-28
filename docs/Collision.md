# Collision

`forge::physics::Collider2D` tests circles and axis-aligned boxes for overlap.
Game code chooses which pairs to test and how to respond.

```cpp
#include <forge2d/physics/collision/Collider2D.hpp>

using forge::physics::Collider2D;

auto paddle = Collider2D::box({ .size = {14, 100} }).withPosition({30, 250});
auto ball = Collider2D::circle({ .radius = 10 });
ball.setPosition({54, 300});

bool hit = ball.intersects(paddle); // true, touching the right edge
```

## Placement

A collider starts at position `{0, 0}`. The sum of position and offset gives
the top-left corner of a box or the centre of a circle. Use the same coordinate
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
  offset cleared. A circle stays a circle.
- `getCentre()` includes the offset. `getSize()` gives the box dimensions or
  the circle diameter on both axes. Check the shape with `isBox()` or `isCircle()`.

Dimensions and radii can be zero. Negative dimensions or radii and non-finite
inputs throw `std::invalid_argument`.

## Queries

`a.intersects(b)` works in either order for every shape pair. Touching counts,
including a shared box corner. Circle tests use the actual circumference, so
a ball can pass close to a paddle corner without touching it.

`a.findIntersection(b)` returns an `std::optional<Collider2D>` containing the
overlap box in the same coordinate space, with zero offset. Boxes touching at
an edge produce a zero-width or zero-height box. Separated boxes and any pair
involving a circle return `std::nullopt`.

```cpp
auto a = Collider2D::box({ .size = {10, 10} });
auto b = a.withPosition({6, 4});
auto overlap = a.findIntersection(b); // position {6, 4}, size {4, 6}
```

Queries check only the current placements. For fast objects, use short simulation
steps as in [Pong](../games/pong/src/PongMatch.cpp) to reduce missed contacts.
