#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include "MathUtils.h"
#include <string>

enum SoundZone {
    SOUND_OCEAN = 0,
    SOUND_RESIDENTIAL,
    SOUND_KRUSTY_KRAB,
    SOUND_JELLYFISH,
    SOUND_HARBOR,
    SOUND_ROCKET
};

class SoundManager {
private:
    SoundZone currentZone;
    bool enabled;

    void playZoneAudio(SoundZone zone);

public:
    SoundManager();
    ~SoundManager();

    void update(const Vec3& playerPos, bool rocketActive);
    void toggleEnabled();
    bool isEnabled() const { return enabled; }
    const char* getCurrentZoneName() const;
    void playEffect(const char* wavPath);
};

extern SoundManager gSoundMgr;

#endif
