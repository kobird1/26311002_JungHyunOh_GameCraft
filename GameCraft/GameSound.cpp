#include "GameSound.h"
#include <glc2d.h>

static GameSound* g_sound {};

GameSound* GetGameSound()
{
    return g_sound;
}

int GameSound::Init()
{
    if (!m_sounds.empty())
        return 0;

    struct SoundFile
    {
        const char* name;
        const char* path;
    };

    const SoundFile files[]
    {
        { "TitleBGM",    "resource/audio/TitleBGM.mp3" },
        { "StageBGM",    "resource/audio/NormalStageBGM.mp3" },
        { "BossBGM",     "resource/audio/BossBGM.mp3" },
        { "ClearBGM",    "resource/audio/ClearBGM.mp3" },
        { "GameOverBGM", "resource/audio/GameOverBGM.mp3" },

        { "Slash",       "resource/audio/Slash.mp3" },
        { "Arrow",       "resource/audio/Arrow.mp3" },
        { "FireBall",    "resource/audio/FireBall.mp3" },
        { "EnemyDeath",  "resource/audio/EnemyDeath.mp3" },
        { "Footstep",    "resource/audio/Footstep.mp3" }
    };

    for (const auto& file : files)
    {
        int handle = g2_SoundLoad(file.path);
        if (handle < 0)
        {
            Destroy();

            return -1;
        }

        m_sounds.emplace(file.name, handle);
    }

    g_sound = this;

    return 0;
}

int GameSound::Destroy()
{
    for (const auto& sound : m_sounds)
    {
        int handle = sound.second;

        g2_SoundStop(handle);
        g2_SoundRelease(handle);
    }

    m_sounds.clear();

    return 0;
}

bool GameSound::Play(const std::string& name, bool loop)
{
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
        return false;

    int handle = it->second;
    g2_SoundStop(handle);
    g2_SoundReset(handle);
    g2_SoundPlay(handle, loop);

    return true;
}

bool GameSound::Stop(const std::string& name)
{
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
        return false;

    int handle = it->second;
    g2_SoundStop(handle);
    g2_SoundReset(handle);

    return true;
}

bool GameSound::IsPlaying(const std::string& name) const
{
    auto it = m_sounds.find(name);

    if (it == m_sounds.end())
        return false;

    return g2_SoundIsPlaying(it->second);
}
