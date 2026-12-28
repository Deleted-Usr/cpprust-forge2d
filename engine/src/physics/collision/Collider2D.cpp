#include <forge2D/physics/collision/Collider2D.hpp>

#include <forge2d/debug/Log.hpp>

namespace forge::physics
{
    Collider2D::Collider2D(Shape shape, math::Vec2 offset) : shape_(shape), offset_(offset) { }

    Collider2D Collider2D::box(const BoxColliderConfig& config)
    {
        if (!(config.size.x > 0.f && config.size.y > 0.f))
        {
            FORGE_LOG_ERROR("Invalid box collider size");
        }

        return Collider2D(
            BoxShape { config.size },
            config.offset
        );
    }

    Collider2D Collider2D::circle(const CircleColliderConfig& config)
    {
        if (!(config.radius > 0.f))
        {
            FORGE_LOG_ERROR("Invalid circle collider radius");
        }

        return Collider2D(
            CircleShape { config.radius },
            config.offset
        );
    }

    bool Collider2D::intersects(const Collider2D& other) const
    {
        return std::visit(
            [](const auto& a, const auto& b)
            {
                return

            }
        );
    }

    float Collider2D::findIntersection(const Collider2D& other) const
    {

    }
}


