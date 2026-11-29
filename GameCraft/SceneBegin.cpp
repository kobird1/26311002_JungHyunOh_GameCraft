#include "SceneBegin.h"
#include "GameInput.h"
#include "GameSound.h"
#include "App.h"

SceneBegin::SceneBegin()
{
	m_message = "SceneBegin";
}

int SceneBegin::Init()
{
	m_TxBG = g2_TextureLoad("resource/texture/TitleBackground.png");
	m_Font = g2_FontCreate("¸¼Àº °íµñ", 30);
	GetGameSound()->Play("TitleBGM", true);

	return 0;
}

int SceneBegin::Update()
{
	auto keyEvent = GetGameInput()->GetKeyState(VK_SPACE);
	if (EInput::EINPUT_DOWN == keyEvent)
	{
		g_pApp->ChangeScene(GAME_PHASE::SCENE_STAGE1);
	}

	return 0;
}

int SceneBegin::Render()
{
	VEC2 scale { static_cast<float>(g2_GetScnW()) / g2_TextureWidth(m_TxBG)
			   , static_cast<float>(g2_GetScnH()) / g2_TextureHeight(m_TxBG) };

	g2_Draw2D(m_TxBG, nullptr, nullptr, &scale);
	g2_FontDrawText(m_Font, { 560, 650, 800, 700 }, 0xFFFFFFFF, "-Space¸¦ ´­·¯ ½ÃÀÛ-");

	return 0;
}

int SceneBegin::Destroy()
{
	g2_TextureRelease(m_TxBG);
	GetGameSound()->Stop("TitleBGM");

	return 0;
}
