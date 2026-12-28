#include "PongGame.hpp"

#include <forge2d/core/Application.hpp>
#include <forge2d/debug/Log.hpp>

int main()
{
    try
    {
        const forge::ApplicationConfig config {
            .window {
                .title = "Forge2D Pong",

                .width  = PongMatch::width,
                .height = PongMatch::height,

                .clearColour = forge::Colour::fromRGBA8(12, 18, 34),
                .resizable = false,
                .vsync = true
            }
        };

        auto game = std::make_unique<PongGame>();
        forge::Application app(config, std::move(game));

        return app.run();
    }
    catch (std::exception& e)
    {
        FORGE_LOG_ERROR("Fatal Error: {}", e.what());
        return 1;
    }
}
