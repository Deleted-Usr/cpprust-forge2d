#include "Character.hpp"

#include "TileMap.hpp"

namespace platformer
{
    namespace
    {
        // Calls onOverlap(tilePosition) for each solid tile the box overlaps. Merely touching a
        // tile's edge doesn't count. onOverlap returns true to stop the search.
        template <typename Callback>
        void forEachSolidOverlap(const forge::math::Vec2 position, const forge::math::Vec2 size, Callback onOverlap)
        {
            for (int row = TileMap::toTile(position.y); row <= TileMap::toTile(position.y + size.y); ++row)
            {
                for (int col = TileMap::toTile(position.x); col <= TileMap::toTile(position.x + size.x); ++col)
                {
                    if (!TileMap::isSolid(col, row)) continue;

                    const forge::math::Vec2 tile { col * TileMap::TILE_SIZE, row * TileMap::TILE_SIZE };

                    const bool overlaps =
                        position.x < tile.x + TileMap::TILE_SIZE && position.x + size.x > tile.x &&
                        position.y < tile.y + TileMap::TILE_SIZE && position.y + size.y > tile.y;

                    if (overlaps && onOverlap(tile)) return;
                }
            }
        }
    }

    Character::Character(const forge::math::Vec2 spawn, const forge::Colour colour)
        : position_(spawn), colour_(colour) {}

    void Character::render(forge::Renderer2D& renderer) const
    {
        renderer.drawRect({ .position = position_, .scale = SIZE }, colour_);
    }

    forge::physics::Collider2D Character::collider() const
    {
        return forge::physics::Collider2D::box({ .size = SIZE }).withPosition(position_);
    }

    void Character::move(const float deltaTime)
    {
        // Each axis is moved and resolved on its own. Resolving both at once can mistake the
        // floor for a wall at the seam between two tiles and stop the character dead.
        position_.x += velocity_.x * deltaTime;
        resolveHorizontal();

        // The half-step term makes the jump height the same at any frame rate.
        position_.y += (velocity_.y + GRAVITY * deltaTime * 0.5f) * deltaTime;
        velocity_.y += GRAVITY * deltaTime;
        resolveVertical();

        clampToMap();
    }

    void Character::resolveHorizontal()
    {
        forEachSolidOverlap(position_, SIZE, [this](const forge::math::Vec2 tile)
        {
            position_.x = velocity_.x > 0.0f ? tile.x - SIZE.x : tile.x + TileMap::TILE_SIZE;
            velocity_.x = 0.0f;
            return true;
        });
    }

    void Character::resolveVertical()
    {
        forEachSolidOverlap(position_, SIZE, [this](const forge::math::Vec2 tile)
        {
            // Compare positions, not velocity: at the top of a jump the velocity can already
            // point down in the same step that the head enters a tile.
            if (position_.y < tile.y)
            {
                position_.y = tile.y - SIZE.y;
                isGrounded_ = true;
            }
            else
            {
                position_.y = tile.y + TileMap::TILE_SIZE;
            }

            velocity_.y = 0.0f;
            return true;
        });
    }

    void Character::clampToMap()
    {
        const forge::math::Vec2 limit = TileMap::SIZE - SIZE;

        isAtMapEdge_ = position_.x < 0.0f || position_.x > limit.x;

        if (isAtMapEdge_)
        {
            position_.x = position_.x < 0.0f ? 0.0f : limit.x;
            velocity_.x = 0.0f;
        }

        if (position_.y < 0.0f)
        {
            position_.y = 0.0f;
            velocity_.y = 0.0f;
        }
        else if (position_.y > limit.y)
        {
            // The bottom of the map is solid ground, even in the pits.
            position_.y = limit.y;
            velocity_.y = 0.0f;
            isGrounded_ = true;
        }
    }
}
