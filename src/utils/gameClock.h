#pragma once

// Clock that can pause, for time based effects
namespace GameClock {
    inline float time = 0.0f;
    inline float delta = 0.0f;

    inline void tick(float deltaTime) {
        delta = deltaTime;
        time += deltaTime;
    }

    inline void reset() {
        time = 0.0f;
        delta = 0.0f;
    }
}