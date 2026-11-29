#pragma once

#include "GameScene.h"
#include "Player.h"
#include "Camera.h"
#include <memory>
#include <vector>

using std::vector;

class SceneStage1 : public GameScene
{
public:
	SceneStage1();

	int Init() override;
	int Update() override;
	int Render() override;
	int Destroy() override;

	void CheckCollisions();
	void RemoveInactiveObjects();
	bool KeepInsideMap(GameObject* object, const RECT& mapBounds);

	template<typename T>
	void SpawnEnemy(const VEC2& position)
	{
		auto monster = std::make_unique<T>(m_Player->m_Transform.position);
		monster->Init();
		monster->m_Transform.position = position;
		++m_EnemyCount;

		m_Camera.AddObject(5, monster.get());
		m_Objects.push_back(std::move(monster));
	}

protected:
	int	   m_TxBG { -1 };
	int    m_Font { -1 };

	Camera  m_Camera;
	Player* m_Player     {};
	int     m_TxPlayerHp { -1 };

	vector<std::unique_ptr<GameObject>> m_Objects;
	int m_EnemyCount {};
};
