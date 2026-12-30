#include "PlatformerGame.hpp"

#include <algorithm>
#include <string>

#include <forge2d/assets/AssetManager.hpp>
#include <forge2d/core/Screen.hpp>
#include <forge2d/graphics/Renderer2D.hpp>
#include <forge2d/input/InputManager.hpp>

#include "assets/Assets.hpp"

using platformer::Bullet;
using platformer::Enemy;
using platformer::TileMap;

namespace
{
    // Caps the step after a pause (loading, dragging the window), so nothing falls through a tile.
    constexpr float MAX_DELTA_TIME = 1.0f / 30.0f;

    constexpr forge::math::Vec2 HEART_SIZE { 54.0f, 45.63f };
    constexpr forge::math::Vec2 COIN_SIZE  { 41.85f, 36.27f };

    // How far past the edge of the screen a bullet can go before it's removed.
    constexpr float BULLET_MARGIN = 20.0f;
}

void PlatformerGame::onStart(forge::AssetManager& assetManager)
{
    heartTexture_ = assetManager.loadTexture(platformer::assets::original::HEART);
    coinTexture_  = assetManager.loadTexture(platformer::assets::original::COIN);
    font_         = assetManager.loadFont(platformer::assets::font::PIXEL);

    startNewGame();
}

void PlatformerGame::startNewGame()
{
    player_ = {};
    pistol_ = {};

    enemies_.clear();
    enemies_.emplace_back(forge::math::Vec2 { 25.0f,  220.0f });
    enemies_.emplace_back(forge::math::Vec2 { 400.0f, 390.0f });
    enemies_.emplace_back(forge::math::Vec2 { 670.0f, 110.0f });

    coins_.clear();
    for (int row = 0; row < TileMap::ROWS; ++row)
    {
        for (int col = 0; col < TileMap::COLS; ++col)
        {
            if (TileMap::isPickup(col, row))
            {
                coins_.push_back(forge::physics::Collider2D::box({ .size = COIN_SIZE })
                    .withPosition({ col * TileMap::TILE_SIZE, row * TileMap::TILE_SIZE + 6.0f }));
            }
        }
    }

    updateCamera();
    state_ = State::Playing;
}

void PlatformerGame::update(const float deltaTime, const forge::InputManager& input)
{
    if (state_ == State::Lost)
    {
        if (input.isKeyDown(forge::Key::R)) startNewGame();
        return;
    }

    const float step = std::min(deltaTime, MAX_DELTA_TIME);

    player_.update(step, input);
    updateCamera();

    // The camera never zooms or rotates, so screen to world is just an offset.
    const forge::math::Vec2 mouseWorld = input.mousePosition() - forge::Screen::centre() + camera_.position();
    pistol_.update(step, player_.centre(), mouseWorld, input.isMouseButtonDown(forge::MouseButton::Left));

    for (Enemy& enemy : enemies_)
    {
        enemy.update(step);
    }

    handleBulletCollisions();
    handleEnemyAttacks();
    collectCoins();
}

void PlatformerGame::updateCamera()
{
    // Follow the player without showing anything outside the map. If the map is smaller than the
    // screen along an axis, centre it instead.
    const auto follow = [](const float target, const float mapSize, const float viewSize)
    {
        if (mapSize <= viewSize)
        {
            return mapSize * 0.5f;
        }

        return std::clamp(target, viewSize * 0.5f, mapSize - viewSize * 0.5f);
    };

    const forge::math::Vec2 target = player_.centre();
    const forge::math::Vec2 view   = forge::Screen::size();

    camera_.setPosition({
        follow(target.x, TileMap::SIZE.x, view.x),
        follow(target.y, TileMap::SIZE.y, view.y)
    });
}

void PlatformerGame::handleBulletCollisions()
{
    // Bullets hit walls slightly early, before they visibly sink into them.
    constexpr float WALL_MARGIN = 2.0f;

    const auto hitsWall = [](const forge::physics::Collider2D& collider)
    {
        const forge::math::Vec2 min = collider.getPosition();
        const forge::math::Vec2 max = min + collider.getSize();

        for (int row = TileMap::toTile(min.y - WALL_MARGIN); row <= TileMap::toTile(max.y + WALL_MARGIN); ++row)
        {
            for (int col = TileMap::toTile(min.x - WALL_MARGIN); col <= TileMap::toTile(max.x + WALL_MARGIN); ++col)
            {
                if (TileMap::isSolid(col, row))
                {
                    return true;
                }
            }
        }

        return false;
    };

    const forge::math::Vec2 margin { BULLET_MARGIN, BULLET_MARGIN };
    const forge::math::Vec2 min = camera_.position() - forge::Screen::centre() - margin;
    const forge::math::Vec2 max = camera_.position() + forge::Screen::centre() + margin;

    for (Bullet& bullet : pistol_.bullets())
    {
        const auto collider = bullet.collider();

        const auto hit = std::ranges::find_if(enemies_, [&collider](const Enemy& enemy)
        {
            return !enemy.isDead() && collider.intersects(enemy.collider());
        });

        const bool offScreen =
            bullet.position.x < min.x || bullet.position.x > max.x ||
            bullet.position.y < min.y || bullet.position.y > max.y;

        if (hit != enemies_.end())
        {
            hit->takeDamage();
            bullet.active = false;
        }
        else if (offScreen || hitsWall(collider))
        {
            bullet.active = false;
        }
    }

    std::erase_if(pistol_.bullets(), [](const Bullet& bullet) { return !bullet.active; });
    std::erase_if(enemies_, [](const Enemy& enemy) { return enemy.isDead(); });
}

void PlatformerGame::handleEnemyAttacks()
{
    for (Enemy& enemy : enemies_)
    {
        if (enemy.collider().intersects(player_.collider()) && enemy.attack())
        {
            player_.takeDamage();
        }
    }

    if (player_.isDead())
    {
        state_ = State::Lost;
    }
}

void PlatformerGame::collectCoins()
{
    std::erase_if(coins_, [this](const forge::physics::Collider2D& coin)
    {
        if (!coin.intersects(player_.collider())) return false;

        player_.addCoin();
        return true;
    });
}

void PlatformerGame::render(forge::Renderer2D& renderer)
{
    renderer.setCamera(camera_);

    tileMap_.render(renderer);

    for (const auto& coin : coins_)
    {
        renderer.drawSprite(coinTexture_, { .position = coin.getPosition(), .scale = COIN_SIZE });
    }

    player_.render(renderer);
    pistol_.render(renderer);

    for (const Enemy& enemy : enemies_)
    {
        enemy.render(renderer);
    }

    renderer.resetCamera();
    renderHud(renderer);

    if (state_ == State::Lost)
    {
        renderLoseScreen(renderer);
    }
}

void PlatformerGame::renderHud(forge::Renderer2D& renderer) const
{
    for (int i = 0; i < player_.health(); ++i)
    {
        renderer.drawSprite(heartTexture_, {
            .position = { 8.0f + static_cast<float>(i) * 56.0f, 6.0f },
            .scale    = HEART_SIZE
        });
    }

    renderer.drawText("Score: " + std::to_string(player_.score()), font_, { 10.4f, 60.0f }, 24.0f, forge::colours::Black);
}

void PlatformerGame::renderLoseScreen(forge::Renderer2D& renderer) const
{
    renderer.drawRect({ .scale = forge::Screen::size() }, forge::Colour::fromRGBA8(0, 0, 0, 150));

    renderer.drawText("You Lose!", font_, { 250.0f, 212.0f }, 50.0f);
    renderer.drawText("Final Score: " + std::to_string(player_.score()), font_, { 250.0f, 307.0f }, 30.0f);
    renderer.drawText("Press R to Restart", font_, { 250.0f, 405.0f }, 20.0f);
}
