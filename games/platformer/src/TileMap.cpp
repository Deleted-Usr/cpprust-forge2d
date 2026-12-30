#include "TileMap.hpp"

#include <cmath>
#include <cstddef>

#include <forge2d/math/Math.hpp>

namespace platformer
{
    namespace
    {
        constexpr auto SKY   = forge::Colour::fromRGBA8(135, 206, 235);
        constexpr auto GRASS = forge::Colour::fromRGBA8(34,  139, 34);
        constexpr auto BLADE = forge::Colour::fromRGBA8(0,   180, 0);
        constexpr auto DIRT  = forge::Colour::fromRGBA8(160, 82,  45);
        constexpr auto ROCK  = forge::Colour::fromRGBA8(128, 128, 128);

        // Blades get a new random height every frame, which makes the grass shimmer.
        void drawGrassBlades(forge::Renderer2D& renderer, const forge::math::Vec2 tilePosition)
        {
            for (float x = 0.0f; x < TileMap::TILE_SIZE; x += 2.0f)
            {
                const auto height = static_cast<float>(forge::math::randomInt(1, 10));

                renderer.drawRect(
                    {
                        .position = { tilePosition.x + x, tilePosition.y - height },
                        .scale    = { 1.0f, height }
                    },
                    BLADE
                );
            }
        }
    }

    void TileMap::render(forge::Renderer2D& renderer) const
    {
        for (int row = 0; row < ROWS; ++row)
        {
            for (int col = 0; col < COLS; ++col)
            {
                const forge::math::Vec2 position { col * TILE_SIZE, row * TILE_SIZE };
                forge::Colour colour = SKY;

                switch (tileAt(col, row))
                {
                    case 'g':
                        drawGrassBlades(renderer, position);
                        colour = GRASS;
                        break;
                    case 'd': colour = DIRT; break;
                    case 'r': colour = ROCK; break;
                    case 'c': colour = forge::colours::White; break;
                    default: break;
                }

                renderer.drawRect({ .position = position, .scale = { TILE_SIZE, TILE_SIZE } }, colour);
            }
        }
    }

    bool TileMap::isSolid(const int col, const int row)
    {
        const char tile = tileAt(col, row);
        return tile == 'g' || tile == 'd' || tile == 'r';
    }

    bool TileMap::isPickup(const int col, const int row)
    {
        return tileAt(col, row) == 'p';
    }

    int TileMap::toTile(const float worldCoordinate)
    {
        return static_cast<int>(std::floor(worldCoordinate / TILE_SIZE));
    }

    char TileMap::tileAt(const int col, const int row)
    {
        if (col < 0 || col >= COLS || row < 0 || row >= ROWS)
        {
            return 's';
        }

        return TILES[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
    }
}
