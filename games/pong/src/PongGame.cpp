#include "PongGame.hpp"

#include <forge2d/graphics/Renderer2D.hpp>

#include <string>

void PongGame::onStart(forge::AssetManager& assetManager)
{
    font_ = assetManager.loadFont("pixelfont.ttf");
}

void PongGame::update(float deltaTime, const forge::InputManager& input)
{
    using forge::Key;
    if (input.isKeyPressed(Key::Space))
    {
        match_.serve();
    }

    match_.update(deltaTime,
        input.isKeyDown(Key::S)    - input.isKeyDown(Key::W),
        input.isKeyDown(Key::Down) - input.isKeyDown(Key::Up));
}

void PongGame::render(forge::Renderer2D& renderer)
{
    constexpr auto cyan  = forge::Colour::fromRGBA8(88,  228, 240);
    constexpr auto coral = forge::Colour::fromRGBA8(255, 131, 111);
    constexpr auto net   = forge::Colour::fromRGBA8(49,  66,  94);

    constexpr auto centre = PongMatch::centre;

    const auto label = [&](std::string_view text, forge::math::Vec2 at, float size, forge::Colour colour)
    {
        renderer.drawText(text, font_, at - font_.measureText(text, size) * 0.5f, size, colour);
    };

    for (float y = 6; y < PongMatch::height; y += 24)
    {
        if (match_.state != PongMatch::State::Playing && y > 180 && y < 420)
        {
            continue;
        }

        renderer.drawRect(
            forge::math::Transform2D {
                .position = { centre.x - 2, y },
                .scale    = { 4, 12 }
            },
            net
        );
    }

    label(std::to_string(match_.leftScore),  { centre.x - 70, 54 }, 64, cyan);
    label(std::to_string(match_.rightScore), { centre.x + 70, 54 }, 64, coral);

    // Left Paddle
    renderer.drawRect(
        forge::math::Transform2D {
            .position = match_.left.getPosition(),
            .scale    = match_.left.getSize()
        },
        cyan
    );

    // Right Paddle
    renderer.drawRect(
        forge::math::Transform2D {
            .position = match_.right.getPosition(),
            .scale    = match_.right.getSize()
        },
        coral
    );

    // Ball
    renderer.drawCircle(
        match_.ball.getCentre(),
        PongMatch::radius,
        forge::colours::White
    );

    if (match_.state == PongMatch::State::Playing)
    {
        return;
    }

    const bool finished = match_.state == PongMatch::State::Finished;
    if (finished)
    {
        const bool leftWon = match_.leftScore == PongMatch::winningScore;
        label(leftWon ? "LEFT WINS" : "RIGHT WINS", {centre.x, 235}, 42, leftWon ? cyan : coral);
    }
    else
    {
        label("FIRST TO " + std::to_string(PongMatch::winningScore), {centre.x, 235}, 32, forge::colours::White);
    }

    label(finished ? "SPACE  REMATCH" : "SPACE  SERVE", {centre.x, 365}, 24, forge::colours::White);
    label("W / S",     { 200, 540 }, 22, cyan);
    label("UP / DOWN", { 600, 540 }, 22, coral);
}
