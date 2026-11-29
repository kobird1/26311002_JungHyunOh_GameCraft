#pragma once

#include "GameScene.h"

class SceneBegin : public GameScene
{
public:
	SceneBegin();

	int Init() override;
	int Update() override;
	int Render() override;
	int Destroy() override;

protected:
	int m_TxBG { -1 };
	int m_Font { -1 };
};

