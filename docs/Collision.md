# Collision

Forge2D provides simple 2D collision **detection**: overlap tests between circles and
axis-aligned boxes. There is no physics world, collider registry or automatic response.
Game code builds shapes from its own objects, tests the pairs it cares about, and decides
what a hit means.

```c++
#include <forge2d/physics/collision/Collisions2D.hpp>

using namespace forge::physics::collision;

void handleCollisions()
{
    for (Bullet& bullet : bullets)
    {
        for (Enemy& enemy : enemies)
        {
            if (intersects(bullet.getCollider(), enemy.getCollider()))
            {
                enemy.hit();
                bullet.destroy();
            }
        }
    }
}
```

Everything lives in `forge::physics::collision` and is included through
`forge2d/physics/collision/Collisions2D.hpp`.

## Shapes

| Shape    | Fields             | Matches this draw call                                                 |
| -------- | ------------------ | ---------------------------------------------------------------------- |
| `Circle` | `centre`, `radius` | `drawCircle(centre, radius, colour)`                                   |
| `AABB`   | `min`, `max`       | `drawRect({.position = min, .scale = max - min}, colour)`, unrotated   |

Both are plain structs: cheap to copy and usually built fresh from an object's position
every time it's tested, so a collider can never fall out of sync with the object.

```c++
struct Coin
{
    forge::math::Vec2 position;
    float radius = 8.0f;

    [[nodiscard]] forge::physics::collision::Circle collider() const
    {
        return {.centre = position, .radius = radius};
    }
};
```

An `AABB` ("axis-aligned bounding box") is described by its two opposite corners. `min`
has the smallest X and Y, so with the engine's Y-down coordinates it is the **top-left**
corner, and `max` is the **bottom-right**. `AABB::fromPositionSize(position, size)` builds
one from the same top-left position and size the renderer uses for rectangles and
sprites:

```c++
const auto playerBox = AABB::fromPositionSize(player.position, {16, 32});
```

Boxes can't rotate. For a rotated object, use a box or circle that covers it.

## Tests

| Function                       | Answers                                             |
| ------------------------------ | --------------------------------------------------- |
| `intersects(Circle, Circle)`   | Do the circles overlap?                             |
| `intersects(AABB, AABB)`       | Do the boxes overlap?                               |
| `intersects(Circle, AABB)`     | Does the circle overlap the box? (either order)     |
| `findIntersection(AABB, AABB)` | Where do the boxes overlap? (`std::optional<AABB>`) |

All tests share these rules:

- **Touching counts.** Shapes that only share an edge or a single point intersect.
- **Any space works**, as long as both shapes use the same one. World units are usual;
  test HUD elements against `InputManager::mousePosition()` in screen space instead.
- **Tests are instantaneous.** They check where shapes are now, not where they moved.
  A fast, small object can pass straight through a thin one between two frames
  (tunnelling). Make thin walls thicker, or split large movements into smaller steps.
- **They're stateless.** No allocation, no global state, safe from any thread.

`intersects(Circle, AABB)` clamps the circle's centre into the box to find the box's
closest point, then compares that distance against the radius. A circle near a corner
is therefore tested against the corner itself, not the box's square outline, and a
circle whose centre is inside the box always intersects.

## Resolving overlaps

Detection doesn't move anything. For simple solid walls, `findIntersection()` returns
the overlap region. Its narrower side is the shortest way out, so push the moving box
back along that axis:

```c++
if (const auto overlap = findIntersection(playerBox, wallBox))
{
    const forge::math::Vec2 depth        = overlap->max - overlap->min;
    const forge::math::Vec2 playerCentre = (playerBox.min + playerBox.max) * 0.5f;
    const forge::math::Vec2 wallCentre   = (wallBox.min   + wallBox.max)   * 0.5f;

    if (depth.x < depth.y)
    {
        player.position.x += playerCentre.x < wallCentre.x ? -depth.x : depth.x;
    }
    else
    {
        player.position.y += playerCentre.y < wallCentre.y ? -depth.y : depth.y;
    }
}
```

Touching boxes return a zero-width or zero-height overlap, so the player rests against
the wall without being pushed. Rebuild `playerBox` after moving the player if it's
tested against more walls in the same frame.

## Preconditions

The tests don't validate their input:

- An `AABB`'s `min` must not be greater than its `max` on either axis. An inverted box
  gives wrong answers, and testing it against a circle is undefined behaviour (it is
  passed to `std::clamp`). `fromPositionSize()` with a negative size makes an inverted
  box.
- A `Circle`'s radius must not be negative.

## Performance

Each test is a handful of comparisons and multiplications, but checking every object
against every other is O(n²). That's fine for dozens of objects. For hundreds, check
only the pairs that matter (such as bullets against enemies, not bullets against
bullets) or add a broad phase, like a uniform grid, in game code.

## Not included

- Rotated boxes, polygons, capsules and line or ray casts.
- Contact normals, penetration depth for circles, and collision response.
- Swept (continuous) tests to prevent tunnelling.
- A broad phase or physics world.
- `forge::physics::Collider2D` exists as an empty placeholder for a future collider
  type. Don't use it yet.
