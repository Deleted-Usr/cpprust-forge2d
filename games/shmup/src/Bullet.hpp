#pragma once

#include <forge2d/graphics/Renderer2D.hpp>
#include <forge2d/physics/collision/Collider2D.hpp>

class Bullet
{
    public:
        Bullet(forge::math::Vec2 position);

        void update(float deltaTime);
        void render(forge::Renderer2D& renderer);

        // Getters
        [[nodiscard]] forge::math::Vec2 getPosition() const { return position; }
        static constexpr float getRadius() { return 4.0f; }
        bool isActive() const              { return active; }

        [[nodiscard]]
        forge::physics::Collider2D getCollider() const
        {
            return forge::physics::Collider2D::circle({ .radius = getRadius() }).withPosition(getPosition());
        }

        // Setters
        void setActive(bool active) { this->active = active; }

    private:
        forge::math::Vec2 position = {};
        float speed = 300;

        bool active = true;
};
