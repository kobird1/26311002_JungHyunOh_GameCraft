#include "ScenePlayResult.h"
#include "GameInput.h"
#include "GameSound.h"
#include "App.h"

ScenePlayResult::ScenePlayResult(bool isClear)
    : m_IsClear(isClear)
{
    m_message = m_IsClear ? "GAME CLEAR" : "GAME OVER";
}

int ScenePlayResult::Init()
{
    m_TxBG    = g2_TextureLoad("resource/texture/TitleBackground.png", 0);
    m_TxPanel = g2_TextureLoad("resource/texture/ResultPanel.png", 0);

    if (m_Font < 0)
        m_Font = g2_FontCreate("¸¼Àº °íµñ", 36);

    GetGameSound()->Play(m_IsClear ? "ClearBGM" : "GameOverBGM", false);

    return 0;
}

int ScenePlayResult::Update()
{
    auto keyEvent = GetGameInput()->GetKeyState(VK_SPACE);
    if (EInput::EINPUT_DOWN == keyEvent)
    {
        g_pApp->ChangeScene(GAME_PHASE::SCENE_STAGE1);
        return 0;
    }

    keyEvent = GetGameInput()->GetKeyState(VK_ESCAPE);
    if (EInput::EINPUT_DOWN == keyEvent)
        g_pApp->ChangeScene(GAME_PHASE::SCENE_BEGIN);

    return 0;
}

int ScenePlayResult::Render()
{
    VEC2 bgScale { static_cast<float>(g2_GetScnW()) / g2_TextureWidth(m_TxBG)
                 , static_cast<float>(g2_GetScnH()) / g2_TextureHeight(m_TxBG) };

    g2_Draw2D(m_TxBG, nullptr, nullptr, &bgScale, nullptr, 0.0f, 0xFF404040);

    RECT frame    { 0, 0, 104, 104 };
    VEC2 position { 328.0f, 152.0f };
    VEC2 scale    { 6, 4 };

    g2_Draw2D(m_TxPanel, &frame, &position, &scale);

    DWORD color = m_IsClear ? 0xFFFFD45C : 0xFFFF6666;

    g2_FontDrawText(m_Font, { 510, 250, 840, 300 }, color, "%s", m_message.c_str());
    g2_FontDrawText(m_Font, { 495, 380, 850, 430 },  0xFFFFFFFF, "SPACE : RETRY");
    g2_FontDrawText(m_Font, { 495, 440, 850, 490 }, 0xFFFFFFFF, "ESC : TITLE");

    return 0;
}

int ScenePlayResult::Destroy()
{
    GetGameSound()->Stop(m_IsClear ? "ClearBGM" : "GameOverBGM");

    g2_TextureRelease(m_TxBG);
    g2_TextureRelease(m_TxPanel);

    return 0;
}