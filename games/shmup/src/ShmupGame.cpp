#include "ShmupGame.hpp"

#include <forge2d/core/Screen.hpp>
#include <forge2d/physics/collision/Collisions2D.hpp>

void ShmupGame::onStart(forge::AssetManager &assetManager)
{
    // Enemies start above the screen; remove them only after they leave below it.
    std::erase_if(enemies, [](const Enemy& enemy)
    {
        return enemy.getPosition().y - enemy.getRadius() > forge::Screen::height();
    });

    auto& bullets = player.getBullets();
    std::erase_if(bullets, [](const Bullet& bullet)
    {
        return !bullet.isActive() || bullet.getPosition().y + bullet.getRadius() < 0;
    });

    handleCollisions();

    std::erase_if(bullets, [](const Bullet& bullet) { return !bullet.isActive(); });
}

void ShmupGame::onStop()
{

}

void ShmupGame::update(float deltaTime, const forge::InputManager& input)
{
    player.update(deltaTime, input);

    if (enemySpawnClock.getElapsedTime().asSeconds() >= 1.0)
    {
        enemies.emplace_back();
        enemySpawnClock.restart();
    }

    for (auto& enemy : enemies)
    {
        enemy.update(deltaTime);
    }

    handleCollisions();
}

void ShmupGame::render(forge::Renderer2D& renderer)
{
    player.render(renderer);

    for (auto& enemy : enemies)
    {
        enemy.render(renderer);
    }
}

void ShmupGame::handleCollisions()
{
    for (auto& bullet : player.getBullets())
    {
        if (!bullet.isActive()) continue;

        const auto hit = std::ranges::find_if(enemies, [&bullet](const Enemy& enemy)
        {
            return forge::physics::collision::intersects(
                bullet.getCollider(),
                enemy.getCollider()
            );
        });

        if (hit != enemies.end())
        {
            bullet.setActive(false);
            enemies.erase(hit);
        }
    }
}
