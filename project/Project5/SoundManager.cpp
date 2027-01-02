#include "SoundManager.h"
#include <windows.h>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

SoundManager gSoundMgr;

SoundManager::SoundManager() : currentZone(SOUND_OCEAN), enabled(true) {}

SoundManager::~SoundManager() {
    PlaySoundA(NULL, NULL, 0);
}

void SoundManager::toggleEnabled() {
    enabled = !enabled;
    if (!enabled) {
        PlaySoundA(NULL, NULL, 0);
    } else {
        playZoneAudio(currentZone);
    }
}

const char* SoundManager::getCurrentZoneName() const {
    switch (currentZone) {
    case SOUND_RESIDENTIAL: return "Residential Zone (Pineapple House)";
    case SOUND_KRUSTY_KRAB: return "Krusty Krab Restaurant";
    case SOUND_JELLYFISH:   return "Jellyfish Fields & Park";
    case SOUND_HARBOR:      return "Marine Harbor";
    case SOUND_ROCKET:      return "Rocket Launch Pad!";
    default:                return "Bikini Bottom Ocean Ambience";
    }
}

void SoundManager::playZoneAudio(SoundZone zone) {
    if (!enabled) return;

    // Place optional .wav files inside a "sounds/" folder next to the .exe
    const char* path = "sounds/ocean.wav";
    switch (zone) {
    case SOUND_RESIDENTIAL: path = "sounds/residential.wav"; break;
    case SOUND_KRUSTY_KRAB: path = "sounds/krusty_krab.wav"; break;
    case SOUND_JELLYFISH:   path = "sounds/jellyfish.wav";   break;
    case SOUND_HARBOR:      path = "sounds/harbor.wav";      break;
    case SOUND_ROCKET:      path = "sounds/rocket.wav";      break;
    default:                path = "sounds/ocean.wav";       break;
    }

    // SND_NODEFAULT prevents Windows beep if optional .wav file is not present
    PlaySoundA(path, NULL, SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
}

void SoundManager::playEffect(const char* wavPath) {
    if (!enabled) return;
    PlaySoundA(wavPath, NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
}

void SoundManager::update(const Vec3& p, bool rocketActive) {
    SoundZone nextZone = SOUND_OCEAN;

    if (rocketActive && Vec3::distance(p, Vec3(6.0f, 2.0f, 2.0f)) < 26.0f) {
        nextZone = SOUND_ROCKET;
    } else if (p.x >= -48.0f && p.x <= -8.0f && p.z >= -34.0f && p.z <= -14.0f) {
        nextZone = SOUND_RESIDENTIAL;
    } else if (p.x >= -34.0f && p.x <= -10.0f && p.z >= 2.0f && p.z <= 22.0f) {
        nextZone = SOUND_KRUSTY_KRAB;
    } else if (p.x >= 8.0f && p.x <= 46.0f && p.z >= -36.0f && p.z <= -4.0f) {
        nextZone = SOUND_JELLYFISH;
    } else if (p.x >= 8.0f && p.x <= 48.0f && p.z >= 10.0f && p.z <= 48.0f) {
        nextZone = SOUND_HARBOR;
    }

    if (nextZone != currentZone) {
        currentZone = nextZone;
        playZoneAudio(currentZone);
    }
}
