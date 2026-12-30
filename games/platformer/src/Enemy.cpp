#include "Enemy.hpp"

#include "TileMap.hpp"

namespace platformer
{
    Enemy::Enemy(const forge::math::Vec2 spawn) : Character(spawn, forge::colours::Red)
    {
        // Start on cooldown, so an enemy can't hit the moment it spawns.
        attackCooldown_.setCooldown(ATTACK_COOLDOWN);
        attackCooldown_.trigger();
    }

    void Enemy::update(const float deltaTime)
    {
        attackCooldown_.update(deltaTime);

        if (isGrounded_ && shouldTurnAround())
        {
            direction_ = -direction_;
        }

        velocity_.x = direction_ * PATROL_SPEED;
        move(deltaTime);
    }

    bool Enemy::shouldTurnAround() const
    {
        const float frontX = direction_ > 0.0f ? position_.x + SIZE.x : position_.x;

        const int frontCol = TileMap::toTile(frontX);
        const int feetRow  = TileMap::toTile(position_.y + SIZE.y - 1.0f);
        const int bodyRow  = TileMap::toTile(position_.y + SIZE.y / 2.0f);

        const bool wallAhead   = TileMap::isSolid(frontCol, feetRow) || TileMap::isSolid(frontCol, bodyRow);
        const bool groundAhead = TileMap::isSolid(frontCol, feetRow + 1);

        return wallAhead || !groundAhead || isAtMapEdge_;
    }
}
