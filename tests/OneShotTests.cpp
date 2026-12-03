#include "TestSupport.hpp"

#include <forge2d/time/OneShot.hpp>

namespace
{
    using forge::time::OneShot;

    void noCooldownTests()
    {
        int calls = 0;
        OneShot shot{ [&calls] { ++calls; } };

        check(shot.isReady(), "no cooldown: ready at start");
        check(shot.trigger() && calls == 1, "no cooldown: trigger runs the callback");
        check(shot.trigger() && calls == 2, "no cooldown: every trigger runs it");

        shot.update(1.0f);
        check(calls == 2, "no cooldown: update alone never runs it");

        OneShot empty;
        check(empty.trigger(), "no callback: trigger still succeeds");
    }

    void cooldownTests()
    {
        int calls = 0;
        OneShot shot{ [&calls] { ++calls; } };
        shot.setCooldown(0.5f);

        check(shot.trigger() && calls == 1, "cooldown: first trigger runs");
        check(!shot.isReady() && near(shot.getRemaining(), 0.5f), "cooldown: started after the run");
        check(!shot.trigger() && calls == 1, "cooldown: trigger refused while cooling down");

        shot.update(0.25f);
        check(!shot.trigger() && near(shot.getRemaining(), 0.25f), "cooldown: half way, still refused");

        shot.update(0.25f);
        check(shot.isReady() && near(shot.getRemaining(), 0.0f), "cooldown: ready once it has passed");
        check(calls == 1, "cooldown: update doesn't run a single-shot");
        check(shot.trigger() && calls == 2, "cooldown: trigger runs again after the cooldown");

        shot.update(5.0f);
        check(near(shot.getRemaining(), 0.0f), "cooldown: remaining never goes negative");

        shot.trigger();
        shot.reset();
        check(shot.isReady() && shot.trigger() && calls == 4, "cooldown: reset clears the cooldown");

        shot.update(-1.0f);
        check(near(shot.getRemaining(), 0.5f), "cooldown: negative delta is ignored");

        OneShot negative;
        negative.setCooldown(-3.0f);
        check(near(negative.getCooldown(), 0.0f), "cooldown: negative cooldown clamps to zero");
    }

    void repeatingTests()
    {
        int calls = 0;
        OneShot shot{ [&calls] { ++calls; } };
        shot.setCooldown(0.5f, true);

        check(shot.isRepeating() && !shot.isActive(), "repeating: idle until triggered");
        shot.update(2.0f);
        check(calls == 0, "repeating: no runs before the first trigger");

        check(shot.trigger() && calls == 1 && shot.isActive(), "repeating: trigger runs and starts the timer");
        check(!shot.trigger() && calls == 1, "repeating: trigger refused while the timer is active");

        shot.update(0.4f);
        check(calls == 1, "repeating: not yet a full period");
        shot.update(0.1f);
        check(calls == 2, "repeating: runs after one period");

        shot.update(1.2f);
        check(calls == 4, "repeating: long frame catches up on every period");
        check(near(shot.getRemaining(), 0.3f), "repeating: leftover time is kept");

        shot.stop();
        check(!shot.isActive() && !shot.isReady(), "repeating: stop keeps the remaining cooldown");
        shot.update(1.0f);
        check(calls == 4 && shot.isReady(), "repeating: no runs after stop, then ready");

        shot.trigger();
        check(calls == 5 && shot.isActive(), "repeating: trigger restarts the timer");
        shot.setCooldown(0.5f, false);
        shot.update(1.0f);
        check(calls == 5 && !shot.isActive(), "repeating: switching to single-shot stops the timer");
    }

    void zeroPeriodRepeatingTests()
    {
        int calls = 0;
        OneShot shot{ [&calls] { ++calls; } };
        shot.setCooldown(0.0f, true);

        shot.trigger();
        shot.update(0.016f);
        shot.update(0.016f);
        check(calls == 3, "zero period: runs once per update rather than looping");
    }

    void reentrancyTests()
    {
        int calls = 0;
        OneShot shot;
        shot.setCallback([&] { ++calls; check(!shot.trigger(), "reentrancy: nested trigger refused"); });
        shot.setCooldown(1.0f);
        shot.trigger();
        check(calls == 1, "reentrancy: callback ran once");

        int repeats = 0;
        OneShot stopper;
        stopper.setCallback([&] { if (++repeats == 2) stopper.stop(); });
        stopper.setCooldown(0.1f, true);
        stopper.trigger();
        stopper.update(1.0f);
        check(repeats == 2 && !stopper.isActive(), "reentrancy: callback can stop its own timer");

        int resets = 0;
        OneShot resetter;
        resetter.setCallback([&] { if (++resets == 2) resetter.reset(); });
        resetter.setCooldown(0.1f, true);
        resetter.trigger();
        resetter.update(1.0f);
        check(resets == 2 && resetter.isReady(), "reentrancy: callback can reset its own timer");
    }
}

int main()
{
    try
    {
        noCooldownTests();
        cooldownTests();
        repeatingTests();
        zeroPeriodRepeatingTests();
        reentrancyTests();

        std::cout << "OneShot tests passed (" << checks << " checks)\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
