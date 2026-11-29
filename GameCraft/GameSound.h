#pragma once

#include <string>
#include <unordered_map>

class GameSound
{
public:
	int Init();
	int Destroy();

	bool Play(const std::string& name, bool loop);
	bool Stop(const std::string& name);
	bool IsPlaying(const std::string& name) const;

protected:
	std::unordered_map<std::string, int> m_sounds;
};

GameSound* GetGameSound();