#pragma once

#include <forge2d/graphics/Renderer2D.hpp>
#include <forge2d/physics/collision/Circle.hpp>

class Enemy
{
    public:
        Enemy();

        void update(float deltaTime);
        void render(forge::Renderer2D& renderer);

        [[nodiscard]] forge::math::Vec2 getPosition() const { return position; }
        static constexpr float getRadius() { return 15.0f; }

        [[nodiscard]]
        forge::physics::collision::Circle getCollider() const
        {
            return {
                .centre = getPosition(),
                .radius = getRadius(),
            };
        }

    private:
        forge::math::Vec2 position;
        float speed;
};
