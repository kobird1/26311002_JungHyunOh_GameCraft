#pragma once

#include "GameScene.h"

class ScenePlayResult : public GameScene
{
public:
    ScenePlayResult(bool isClear = false);

    int Init() override;
    int Update() override;
    int Render() override;
    int Destroy() override;

protected:
    bool m_IsClear {};

    int m_TxBG     { -1 };
    int m_TxPanel  { -1 };
    int m_Font     { -1 };
};