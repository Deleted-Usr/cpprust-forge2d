#pragma once

#include <array>
#include <string_view>

#include <forge2d/graphics/Renderer2D.hpp>
#include <forge2d/math/Vec2.hpp>

namespace platformer
{
    /// The level: a fixed grid of square tiles, with (0, 0) at the world origin.
    class TileMap
    {
        public:
            static constexpr int   ROWS      = 15;
            static constexpr int   COLS      = 30;
            static constexpr float TILE_SIZE = 40.0f;

            static constexpr forge::math::Vec2 SIZE { COLS * TILE_SIZE, ROWS * TILE_SIZE };

            void render(forge::Renderer2D& renderer) const;

            /// Tiles outside the map are neither solid nor pickups.
            [[nodiscard]] static bool isSolid(int col, int row);
            [[nodiscard]] static bool isPickup(int col, int row);

            /// The column or row containing a world coordinate.
            [[nodiscard]] static int toTile(float worldCoordinate);

        private:
            // s = sky, g = grass, d = dirt, r = rock, c = cloud, p = pickup (a coin on sky)
            static constexpr std::array<std::string_view, ROWS> TILES {
                "ssssssssssssssssssssssssssssss",
                "sssssssssssssssssssssssssscsss",
                "ssssssssssssssssscscsssssccccs",
                "scssssssssssssssccccsssssccsss",
                "sccsssssssssssssspcsssssssssss",
                "sssssssssssssssgggssssssssssss",
                "ssssssssssssssrdddrsssssssssss",
                "ggsssssssssssssssrssssssssssss",
                "ddrsssssssssssssssssssssssssss",
                "rssssssssssssgssssssssssssssss",
                "sssssssssssssdgssssssssssssprr",
                "psssrsssssssdddpsssssspssssrrd",
                "gggggsssggggrrdgggsssgggggdddd",
                "drdrdsssddrrrrddddsssddddddddd",
                "dddrrrssddrrrrddddsssddrrddddd",
            };

            [[nodiscard]] static char tileAt(int col, int row);
    };
}
