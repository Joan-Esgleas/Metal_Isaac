#include "Audio.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <atomic>

namespace {
    ma_engine gEngine{};
    std::atomic<bool> gInited{ false };

    ma_sound gMusic{};
    bool gMusicInited = false;

    inline float clamp01(float v) { return v < 0.f ? 0.f : (v > 1.f ? 1.f : v); }
}

bool Audio::Init()
{
    if (gInited.load()) return true;
    if (ma_engine_init(nullptr, &gEngine) != MA_SUCCESS) return false;
    gInited.store(true);
    return true;
}

void Audio::Shutdown()
{
    if (!gInited.load()) return;
    StopMusic();
    ma_engine_uninit(&gEngine);
    gInited.store(false);
}

void Audio::PlayOneShot(const std::string& path, float volume)
{
    if (!gInited.load()) return;

    float oldVolume = ma_engine_get_volume(&gEngine);
    ma_engine_set_volume(&gEngine, clamp01(volume));
    ma_engine_play_sound(&gEngine, path.c_str(), nullptr);
    ma_engine_set_volume(&gEngine, oldVolume);
}

void Audio::PlayMusic(const std::string& path, float volume, bool loop)
{
    if (!gInited.load()) return;

    if (gMusicInited) {
        ma_sound_uninit(&gMusic);
        gMusicInited = false;
    }

    if (ma_sound_init_from_file(&gEngine, path.c_str(), MA_SOUND_FLAG_STREAM, nullptr, nullptr, &gMusic) == MA_SUCCESS) {
        ma_sound_set_looping(&gMusic, loop ? MA_TRUE : MA_FALSE);
        ma_sound_set_volume(&gMusic, clamp01(volume));
        ma_sound_start(&gMusic);
        gMusicInited = true;
    }
}

void Audio::StopMusic()
{
    if (!gInited.load() || !gMusicInited) return;
    ma_sound_uninit(&gMusic);
    gMusicInited = false;
}