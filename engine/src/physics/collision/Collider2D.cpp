#include <forge2d/physics/collision/Collider2D.hpp>

#include <physics/collision/internal/Collisions2D.hpp>
#include <physics/collision/internal/AABB.hpp>
#include <physics/collision/internal/Circle.hpp>
#include <physics/collision/internal/Capsule.hpp>

#include <cmath>
#include <stdexcept>
#include <type_traits>
#include <algorithm>

namespace forge::physics
{
    namespace collision = internal::physics::collision;

    namespace
    {
        bool isFinite(math::Vec2 value)
        {
            return std::isfinite(value.x) && std::isfinite(value.y);
        }
    }

    Collider2D::Collider2D(Shape shape, math::Vec2 offset) : shape_(shape), offset_(offset) { }

    Collider2D Collider2D::box(const BoxColliderConfig& config)
    {
        if (
            !isFinite(config.size) ||
            config.size.x < 0.f    ||
            config.size.y < 0.f    ||
            !isFinite(config.offset)
        )
        {
            throw std::invalid_argument("Invalid box collider size or offset");
        }

        return Collider2D(
            BoxShape { config.size },
            config.offset
        );
    }

    Collider2D Collider2D::circle(const CircleColliderConfig& config)
    {
        if (!std::isfinite(config.radius) || config.radius < 0.f || !isFinite(config.offset))
        {
            throw std::invalid_argument("Invalid circle collider radius or offset");
        }

        return Collider2D(
            CircleShape { config.radius },
            config.offset
        );
    }

    Collider2D Collider2D::capsule(const CapsuleColliderConfig& config)
    {
        if (
            !std::isfinite(config.radius) ||
            !std::isfinite(config.length) ||
            !isFinite(config.offset) ||
            config.radius < 0.0f ||
            config.length < 0.0f ||
            config.radius > config.length * 0.5f
        )
        {
            throw std::invalid_argument(
                "Invalid capsule collider dimensions"
            );
        }

        const float halfLength = config.length * 0.5f - config.radius;

        const math::Vec2 halfSegment = config.axis == CapsuleAxis::Vertical
                ? math::Vec2 { 0.0f, halfLength }
                : math::Vec2 { halfLength, 0.0f };

        return Collider2D(
            CapsuleShape {
                .halfSegment = halfSegment,
                .radius      = config.radius,
            },
            config.offset
        );
    }

    void Collider2D::setPosition(math::Vec2 position)
    {
        if (!isFinite(position))
        {
            throw std::invalid_argument("Invalid collider position");
        }

        position_ = position;
    }

    void Collider2D::setOffset(math::Vec2 offset)
    {
        if (!isFinite(offset))
        {
            throw std::invalid_argument("Invalid collider offset");
        }

        offset_ = offset;
    }

    Collider2D Collider2D::withPosition(math::Vec2 position) const
    {
        Collider2D result = *this;
        result.setPosition(position);

        return result;
    }

    math::Vec2 Collider2D::shapeOrigin() const
    {
        return position_ + offset_;
    }

    Collider2D Collider2D::getBounds() const
    {
        Collider2D result = *this;
        result.position_  = shapeOrigin();
        result.offset_    = {};

        return result;
    }

    bool Collider2D::intersects(const Collider2D& other) const
    {
        // The low-level algorithms consume plain geometric values. These are temporary
        // arguments only; the collider never stores or exposes a second world-shape state.

        const auto geometry = [](const auto& shape, math::Vec2 origin)
        {
            using T = std::decay_t<decltype(shape)>;

            if constexpr (std::is_same_v<T, BoxShape>)
            {
                return collision::AABB::fromPositionSize(origin, shape.size);
            }
            else if constexpr (std::is_same_v<T, CircleShape>)
            {
                return collision::Circle { .centre = origin, .radius = shape.radius };
            }
            else if constexpr (std::is_same_v<T, CapsuleShape>)
            {
                return collision::Capsule {
                    .start  = origin - shape.halfSegment,
                    .end    = origin + shape.halfSegment,
                    .radius = shape.radius,
                };
            }
        };

        const math::Vec2 aOrigin = shapeOrigin();
        const math::Vec2 bOrigin = other.shapeOrigin();

        return std::visit(
            [&](const auto& a, const auto& b)
            {
                return collision::intersects(geometry(a, aOrigin), geometry(b, bOrigin));
            },
            shape_, other.shape_
        );
    }

    std::optional<Collider2D> Collider2D::findIntersection(const Collider2D& other) const
    {
        if (!isBox() || !other.isBox())
        {
            return std::nullopt;
        }

        const auto overlap = collision::findIntersection(
            collision::AABB::fromPositionSize(shapeOrigin(), getSize()),
            collision::AABB::fromPositionSize(other.shapeOrigin(), other.getSize())
        );
        if (!overlap)
        {
            return std::nullopt;
        }

        return box({ .size = overlap->max - overlap->min }).withPosition(overlap->min);
    }

    math::Vec2 Collider2D::getPosition() const { return position_; }
    math::Vec2 Collider2D::getOffset()   const { return offset_;   }

    math::Vec2 Collider2D::getCentre() const
    {
        if (const auto* box = std::get_if<BoxShape>(&shape_))
        {
            return shapeOrigin() + box->size * 0.5f;
        }

        return shapeOrigin();
    }

    bool Collider2D::isBox() const
    {
        return std::holds_alternative<BoxShape>(shape_);
    }

    bool Collider2D::isCircle() const
    {
        return std::holds_alternative<CircleShape>(shape_);
    }

    bool Collider2D::isCapsule() const
    {
        return std::holds_alternative<CapsuleShape>(shape_);
    }

    math::Vec2 Collider2D::getSize() const
    {
        if (const auto* box = std::get_if<BoxShape>(&shape_))
        {
            return box->size;
        }

        if (const auto* capsule = std::get_if<CapsuleShape>(&shape_))
        {
            const float diameter = capsule->radius * 2.f;

            return capsule->halfSegment * 2.f + math::Vec2 { diameter, diameter };
        }

        const float diameter = std::get<CircleShape>(shape_).radius * 2.f;

        return { diameter, diameter };
    }
}
