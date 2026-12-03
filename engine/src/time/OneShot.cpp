#include <forge2d/time/OneShot.hpp>

#include <algorithm>
#include <utility>

namespace forge::time
{
    OneShot::OneShot(Callback callback) : callback_(std::move(callback)) { }

    void OneShot::setCallback(Callback callback)
    {
        callback_ = std::move(callback);
    }

    void OneShot::setCooldown(const float seconds, const bool repeating)
    {
        cooldown_  = std::max(seconds, 0.0f);
        repeating_ = repeating;

        if (!repeating_) active_ = false;
    }

    bool OneShot::trigger()
    {
        if (!isReady()) return false;

        // Update the state before running the callback, so a callback that triggers its own
        // one-shot is refused instead of recursing.
        remaining_ = cooldown_;
        active_    = repeating_;

        invoke();
        return true;
    }

    void OneShot::update(const float deltaTime)
    {
        if (deltaTime > 0.0f)
        {
            remaining_ -= deltaTime;
        }

        if (!active_)
        {
            remaining_ = std::max(remaining_, 0.0f);
            return;
        }

        if (cooldown_ <= 0.0f)
        {
            // A zero-length period would loop forever; run once per update instead.
            remaining_ = 0.0f;
            invoke();
            return;
        }

        // Check active_ each time round: the callback may stop or reset this one-shot.
        while (active_ && remaining_ <= 0.0f)
        {
            remaining_ += cooldown_;
            invoke();
        }

        if (!active_)
        {
            remaining_ = std::max(remaining_, 0.0f);
        }
    }

    void OneShot::stop()
    {
        active_ = false;
    }

    void OneShot::reset()
    {
        active_    = false;
        remaining_ = 0.0f;
    }

    bool OneShot::isReady() const
    {
        return !active_ && remaining_ <= 0.0f;
    }

    bool OneShot::isActive() const
    {
        return active_;
    }

    bool OneShot::isRepeating() const
    {
        return repeating_;
    }

    float OneShot::getCooldown() const
    {
        return cooldown_;
    }

    float OneShot::getRemaining() const
    {
        return std::max(remaining_, 0.0f);
    }

    void OneShot::invoke() const
    {
        if (callback_) callback_();
    }
}
