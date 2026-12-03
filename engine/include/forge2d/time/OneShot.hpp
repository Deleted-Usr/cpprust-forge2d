#pragma once

/// @file OneShot.hpp
/// @brief A callback that runs once per trigger, with an optional cooldown or repeating timer.

#include <functional>

namespace forge::time
{
    /// @brief Wraps a callback so it runs once when triggered, then not again until the cooldown
    ///        has passed, or runs repeatedly on a timer.
    ///
    /// Time only passes when you call `update()`, usually once per frame from `Game::update()`
    /// with the frame's `deltaTime`. That keeps it in step with the game, so pausing the game
    /// also pauses the cooldown.
    ///
    /// **Single shot** (the default): `trigger()` runs the callback and starts the cooldown.
    /// Further calls do nothing until the cooldown has passed. With no cooldown, every
    /// `trigger()` runs it.
    ///
    /// **Repeating**: `trigger()` runs the callback and starts a timer that runs it again every
    /// cooldown period from `update()`, until `stop()` or `reset()`.
    ///
    /// @code
    /// class MyGame final : public forge::Game
    /// {
    ///     public:
    ///         MyGame()
    ///         {
    ///             shoot_.setCooldown(0.5f);                       // at most twice a second
    ///             spawn_.setCooldown(2.0f, /*repeating*/ true);   // every 2 seconds
    ///         }
    ///
    ///         void onStart(forge::AssetManager&) override
    ///         {
    ///             spawn_.trigger();                               // spawn now, then every 2s
    ///         }
    ///
    ///         void update(float deltaTime, const forge::InputManager& input) override
    ///         {
    ///             shoot_.update(deltaTime);
    ///             spawn_.update(deltaTime);
    ///
    ///             if (input.isKeyDown(forge::Key::Space)) shoot_.trigger();
    ///         }
    ///
    ///     private:
    ///         forge::time::OneShot shoot_{ [this] { fireBullet(); } };
    ///         forge::time::OneShot spawn_{ [this] { spawnEnemy(); } };
    /// };
    /// @endcode
    ///
    /// The callback may call `trigger()`, `stop()` or `reset()` on its own `OneShot`.
    ///
    /// @note Not thread-safe. Use it from one thread, normally the main thread.
    class OneShot
    {
        public:
            /// @brief The function a `OneShot` runs.
            using Callback = std::function<void()>;

            /// @brief Creates a one-shot with no callback and no cooldown.
            OneShot() = default;

            /// @brief Creates a one-shot that runs @p callback, with no cooldown.
            explicit OneShot(Callback callback);

            /// @brief Replaces the callback. Doesn't change the cooldown or timer.
            void setCallback(Callback callback);

            /// @brief Sets how long to wait between runs, and whether to keep running on a timer.
            ///
            /// A cooldown already in progress keeps its remaining time; the new length applies
            /// from the next run.
            ///
            /// @param seconds   Seconds between runs. Negative values are treated as zero.
            /// @param repeating If `true`, `trigger()` starts a timer that runs the callback every
            ///                  @p seconds. With a zero cooldown it runs once per `update()`.
            void setCooldown(float seconds, bool repeating = false);

            /// @brief Runs the callback now if it's ready, and starts the cooldown (or the
            ///        repeating timer).
            ///
            /// Does nothing while the cooldown is still running, or while the repeating timer is
            /// already active.
            ///
            /// @return `true` if the callback ran.
            bool trigger();

            /// @brief Advances the cooldown by @p deltaTime seconds.
            ///
            /// If the repeating timer is active, runs the callback once for every full cooldown
            /// period that has passed, keeping any leftover time so the rhythm doesn't drift.
            /// A long frame can therefore run it several times.
            ///
            /// @param deltaTime Seconds since the last update. Negative values are ignored.
            void update(float deltaTime);

            /// @brief Stops the repeating timer. The remaining cooldown still counts down, so
            ///        `trigger()` can't skip it.
            void stop();

            /// @brief Stops the repeating timer and clears the cooldown, so the next `trigger()`
            ///        runs straight away.
            void reset();

            /// @brief Whether `trigger()` would run the callback now.
            [[nodiscard]]
            bool isReady() const;

            /// @brief Whether the repeating timer is running.
            [[nodiscard]]
            bool isActive() const;

            /// @brief Whether `setCooldown()` asked for a repeating timer.
            [[nodiscard]]
            bool isRepeating() const;

            /// @brief The cooldown length in seconds.
            [[nodiscard]]
            float getCooldown() const;

            /// @brief Seconds until the cooldown finishes (or the next repeat), or zero if ready.
            [[nodiscard]]
            float getRemaining() const;

        private:
            Callback callback_;

            float cooldown_  = 0.0f;
            float remaining_ = 0.0f;

            bool repeating_ = false;
            bool active_    = false;

            void invoke() const;
    };
}
