#pragma once

#include <forge2d/graphics/Renderer2D.hpp>
#include <forge2d/physics/collision/Collider2D.hpp>

class Enemy
{
    public:
        Enemy();

        void update(float deltaTime);
        void render(forge::Renderer2D& renderer);

        [[nodiscard]] forge::math::Vec2 getPosition() const { return position; }
        static constexpr float getRadius() { return 15.0f; }

        [[nodiscard]]
        forge::physics::Collider2D getCollider() const
        {
            return forge::physics::Collider2D::circle({ .radius = getRadius() }).withPosition(getPosition());
        }

    private:
        forge::math::Vec2 position;
        float speed;
};
