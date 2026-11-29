#pragma once

#include "GameScene.h"
#include "Player.h"
#include "Boss.h"
#include "Camera.h"
#include <memory>
#include <vector>

class SceneStageBoss : public GameScene
{
public:
    SceneStageBoss();

    int Init() override;
    int Update() override;
    int Render() override;
    int Destroy() override;

    void CheckCollisions();
    void RemoveInactiveObjects();
    bool KeepInsideMap(GameObject* object, const RECT& mapBounds);

protected:
    void DrawBossHp();

protected:
    int m_TxBG{ -1 };
    int m_Font{ -1 };

    Camera  m_Camera;
    Player* m_Player{};
    Boss* m_Boss{};

    int m_TxPlayerHp{ -1 };
    int m_TxBossHp{ -1 };

    vector<std::unique_ptr<GameObject>> m_Objects;
};