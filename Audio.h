#ifndef _AUDIO_INCLUDE
#define _AUDIO_INCLUDE
#include <string>

namespace Audio
{
    bool Init();
    void Shutdown();

    void PlayOneShot(const std::string& path, float volume = 1.0f);

    void PlayMusic(const std::string& path, float volume = 0.5f, bool loop = true);
    void StopMusic();
}
#endif

