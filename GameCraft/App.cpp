#include "App.h"
#include "GameInput.h"
#include "GameSound.h"
#include "GameScene.h"
#include "SceneBegin.h"
#include "SceneLobby.h"
#include "SceneStage1.h"
#include "SceneStage2.h"
#include "SceneStage3.h"
#include "SceneStageBoss.h"
#include "ScenePlayResult.h"
#include "ObjectSpawner.h"

App* g_pApp;

App::App()
{
	g_pApp           = this;
	m_pGameInput     = new GameInput;
	m_pObjectSpawner = new ObjectSpawner;
	m_pGameSound     = new GameSound;

	m_sceneList.push_back(new SceneBegin);
	m_sceneList.push_back(new SceneLobby);
	m_sceneList.push_back(new SceneStage1);
	m_sceneList.push_back(new SceneStage2);
	m_sceneList.push_back(new SceneStage3);
	m_sceneList.push_back(new SceneStageBoss);
	m_sceneList.push_back(new ScenePlayResult);
	m_sceneList.push_back(new ScenePlayResult(true));

	m_pGameScene = m_sceneList[m_sceneCurrent];
}

App::~App()
{

}

int App::Init()
{
	// Glc2d 초기화
	if (0 > m_graphicEngine.Init(m_gameWin))
		return -1;

	m_graphicEngine.SetColor(0xFF303030);


	// GameTime 초기화
	m_gameTime.Init();

	// 폰트 파일 로드
	//g2_FontRegisterFile(파일 경로);

	// Input 초기화
	if (m_pGameInput->Init() < 0)
	{
		Destroy();
		return -2;
	}

	if (m_pGameSound->Init() < 0)
	{
		Destroy();
		return -3;
	}

	// GameScene 초기화
	if (m_pGameScene->Init() < 0)
	{
		Destroy();
		return -4;
	}

	if (m_pObjectSpawner->Init() < 0)
	{
		Destroy();
		return -5;
	}

	return 0;
}

int App::Destroy()
{
	if (m_pGameScene)
		m_pGameScene->Destroy();

	for (auto* scene : m_sceneList)
		delete scene;

	m_sceneList.clear();
	if (m_pGameScene)
		m_pGameScene = nullptr;

	if (m_pGameInput)
		delete m_pGameInput; m_pGameInput = nullptr;

	if (m_pObjectSpawner)
	{
		m_pObjectSpawner->Clear();
		delete m_pObjectSpawner;
		m_pObjectSpawner = nullptr;
	}
	
	if (m_pGameSound)
	{
		m_pGameSound->Destroy();
		delete m_pGameSound;
		m_pGameSound = nullptr;
	}

	return 0;
}

int App::Update()
{
	if (m_sceneChanged)
	{
		m_pGameScene->Destroy();
		m_pObjectSpawner->Clear();

		m_sceneChanged = false;
		m_sceneCurrent = m_sceneNext;
		m_pGameScene   = m_sceneList[m_sceneCurrent];

		m_pGameScene->Init();
	}

	m_gameTime.Update();

	if (m_pGameInput->Update() < 0)
	{
		return -1;
	}

	if (m_pGameScene->Update() < 0)
	{
		return -2;
	}

	return 0;
}

int App::Render()
{
	// GameScene 렌더링
	if (m_pGameScene->Render() < 0)
	{
		return -1;
	}

	return 0;
}

int App::Run()
{
	m_graphicEngine.Run();

	this->Destroy();

	return 0;
}

void App::ChangeScene(GAME_PHASE nextScene)
{
	m_sceneChanged = true;
	m_sceneNext    = nextScene;
}

long long App::GetDeltaTime() const
{
	return m_gameTime.deltaTime;
}