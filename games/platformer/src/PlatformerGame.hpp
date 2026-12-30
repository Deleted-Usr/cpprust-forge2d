#pragma once

#include <vector>

#include <forge2d/core/Game.hpp>
#include <forge2d/graphics/Camera2D.hpp>
#include <forge2d/graphics/Font.hpp>
#include <forge2d/graphics/Texture2D.hpp>
#include <forge2d/math/Vec2.hpp>
#include <forge2d/physics/collision/Collider2D.hpp>

#include "Enemy.hpp"
#include "Pistol.hpp"
#include "Player.hpp"
#include "TileMap.hpp"

class PlatformerGame final : public forge::Game
{
    public:
        void onStart(forge::AssetManager& assetManager) override;

        void update(float deltaTime, const forge::InputManager& input) override;
        void render(forge::Renderer2D& renderer) override;

    private:
        enum class State { Playing, Lost };

        void startNewGame();

        void updateCamera();
        void handleBulletCollisions();
        void handleEnemyAttacks();
        void collectCoins();

        void renderHud(forge::Renderer2D& renderer) const;
        void renderLoseScreen(forge::Renderer2D& renderer) const;

        State state_ = State::Playing;

        platformer::TileMap            tileMap_;
        platformer::Player             player_;
        platformer::Pistol             pistol_;
        std::vector<platformer::Enemy> enemies_;
        std::vector<forge::physics::Collider2D> coins_;

        forge::Camera2D  camera_;
        forge::Texture2D heartTexture_;
        forge::Texture2D coinTexture_;
        forge::Font      font_;
};
