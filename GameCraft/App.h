#pragma once

#include <vector>
#include "GameTime.h"
#include "GraphicEngine.h"
#include "GameScene.h"

class GameInput;
class GameScene;
class ObjectSpawner;
class GameSound;

class App
{
public:
	App();
	virtual ~App();

	int Init();
	int Destroy();
	int Update();
	int Render();
	int Run();

public:
	void	       ChangeScene(GAME_PHASE nextScene);
	long long      GetDeltaTime() const;

protected:
	GraphicEngine::GAME_WINDOW  m_gameWin
	{
		50, 50
		, 1280, 720
		, "GameTitle"
		, true
		, 1.0f
	};

	GraphicEngine			m_graphicEngine  {};
	GameTime				m_gameTime       {};
	GameInput*				m_pGameInput     {};
	ObjectSpawner*          m_pObjectSpawner {};
	GameSound*				m_pGameSound	 {};

	std::vector<GameScene*>	m_sceneList;
	GameScene*				m_pGameScene	 {};
	bool					m_sceneChanged	 {};
	GAME_PHASE				m_sceneCurrent	 { SCENE_BEGIN };
	GAME_PHASE				m_sceneNext		 {};
};

extern App* g_pApp;