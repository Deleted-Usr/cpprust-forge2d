#include "Pistol.hpp"

#include <cmath>

namespace platformer
{
    namespace
    {
        constexpr auto GUN_METAL = forge::Colour::fromRGBA8(90, 90, 90);

        // drawRect() rotates around the rectangle's top-left corner. This finds where that corner
        // belongs so the rectangle turns around `pivot` instead, with `offset` being the corner's
        // unrotated position relative to the pivot.
        forge::math::Transform2D rotatedAround(
            const forge::math::Vec2 pivot,
            const forge::math::Vec2 offset,
            const forge::math::Vec2 size,
            const float             angle
        )
        {
            const float cos = std::cos(angle);
            const float sin = std::sin(angle);

            return {
                .position = pivot + forge::math::Vec2 { offset.x * cos - offset.y * sin, offset.x * sin + offset.y * cos },
                .rotation = angle,
                .scale    = size
            };
        }
    }

    forge::physics::Collider2D Bullet::collider() const
    {
        const forge::math::Vec2 bounds {
            SIZE.x * std::abs(direction.x) + SIZE.y * std::abs(direction.y),
            SIZE.x * std::abs(direction.y) + SIZE.y * std::abs(direction.x)
        };
        const forge::math::Vec2 centre = position + direction * (SIZE.x * 0.5f);

        return forge::physics::Collider2D::box({ .size = bounds }).withPosition(centre - bounds * 0.5f);
    }

    Pistol::Pistol()
    {
        // Start on cooldown, as if a shot had just been fired.
        fireCooldown_.setCooldown(FIRE_COOLDOWN);
        fireCooldown_.trigger();
    }

    void Pistol::update(
        const float             deltaTime,
        const forge::math::Vec2 holder,
        const forge::math::Vec2 target,
        const bool              triggerHeld
    )
    {
        fireCooldown_.update(deltaTime);

        for (Bullet& bullet : bullets_)
        {
            bullet.position += bullet.direction * (Bullet::SPEED * deltaTime);
        }

        const forge::math::Vec2 aim = target - holder;
        holder_ = holder;

        // With the mouse exactly on the holder there's no direction, so keep the last one.
        if (aim.length() > 0.0f)
        {
            angle_ = std::atan2(aim.y, aim.x);
        }

        if (triggerHeld && fireCooldown_.trigger())
        {
            const forge::math::Vec2 direction { std::cos(angle_), std::sin(angle_) };

            bullets_.push_back({
                .position  = holder + direction * MUZZLE_OFFSET,
                .direction = direction,
                .angle     = angle_
            });
        }
    }

    void Pistol::render(forge::Renderer2D& renderer) const
    {
        for (const Bullet& bullet : bullets_)
        {
            renderer.drawRect(
                rotatedAround(bullet.position, { 0.0f, -Bullet::SIZE.y / 2.0f }, Bullet::SIZE, bullet.angle),
                forge::colours::Yellow
            );
        }

        renderer.drawRect(rotatedAround(holder_, { 18.0f, -4.0f }, { 17.0f, 7.0f }, angle_), GUN_METAL);
    }
}
