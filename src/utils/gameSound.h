#pragma once
#include <ofMain.h>
#include <unordered_set>
#include <vector>

class GameSound;

namespace SoundManager {
    inline std::unordered_set<GameSound*> sounds;
    inline std::vector<GameSound*> pausedByUs;

    void pauseAll();
    void resumeAll();
    void stopAll();
}

class GameSound : public ofSoundPlayer {
public:
    GameSound() { SoundManager::sounds.insert(this); }
    GameSound(const GameSound& o) : ofSoundPlayer(o) { SoundManager::sounds.insert(this); }
    GameSound& operator=(const GameSound&) = default;
    ~GameSound() {
        SoundManager::sounds.erase(this);
        auto& p = SoundManager::pausedByUs;
        p.erase(std::remove(p.begin(), p.end(), this), p.end());
    }
};

namespace SoundManager {
    inline void pauseAll() {
        pausedByUs.clear();
        for (auto* s : sounds)
            if (s->isPlaying()) { s->setPaused(true); pausedByUs.push_back(s); }
    }
    inline void resumeAll() {
        for (auto* s : pausedByUs) s->setPaused(false);
        pausedByUs.clear();
    }
    inline void stopAll() {
        pausedByUs.clear();
        for (auto* s : sounds) s->stop();
    }
}