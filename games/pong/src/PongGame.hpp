#pragma once

#include "PongMatch.hpp"

#include <forge2d/core/Game.hpp>

class PongGame final : public forge::Game
{
    public:
        void onStart(forge::AssetManager& assetManager) override;

        void update(float deltaTime, const forge::InputManager& input) override;
        void render(forge::Renderer2D& renderer) override;

    private:
        PongMatch match_;
        forge::Font font_;
};
