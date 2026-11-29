#include "Lightning.h"
#include "Player.h"

Lightning::Lightning(VEC2 dir, float speed)
    : Projectile(dir, speed)
{
}

Lightning::~Lightning()
{
    if (m_TxWarning >= 0)
        g2_TextureRelease(m_TxWarning);
}

int Lightning::Init()
{
    m_Animator->Init("resource/texture/lightning_strike.png", 32, 32);

    m_TxWarning = g2_TextureLoad("resource/texture/Magic.png", 0);
    if (m_TxWarning < 0)
        return -1;

    auto* collider = AddComponent<Collider>();
    collider->bounds  = { -16, -16, 16, 16 };
    collider->enabled = false;

    m_Transform.scale = { 3, 3 };
    m_Damage          = 1;

    m_Flipbooks.push_back(Animation{ 2, 8, 80, false });
    m_Animator->SetAnimation(m_Flipbooks[0]);

    return 0;
}

int Lightning::Update()
{
    constexpr long long hitTime{ 250 };

    long long deltaTime   = g_pApp->GetDeltaTime();
    long long prevElapsed = m_WaitElapsed;

    m_WaitElapsed += deltaTime;
    if (m_WaitElapsed < m_WaitTime)
        return 0;

    auto* collider = GetComponent<Collider>();

    if (prevElapsed < m_WaitTime)
    {
        deltaTime = m_WaitElapsed - m_WaitTime;
        collider->enabled = true;
    }

    if (m_WaitElapsed >= m_WaitTime + hitTime)
        collider->enabled = false;

    m_Animator->Update(deltaTime);

    if (m_Animator->IsFinished())
        m_IsActive = false;

    return 0;
}

int Lightning::Render(const VEC2& viewOffset)
{
    if (m_WaitElapsed < m_WaitTime)
    {
        const RECT& bounds = GetComponent<Collider>()->bounds;
        RECT pixel{ 7, 7, 8, 8 };

        VEC2 position{ m_Transform.position.x + bounds.left + viewOffset.x
                     , m_Transform.position.y + bounds.top + viewOffset.y };

        VEC2 scale{ static_cast<float>(bounds.right - bounds.left)
                  , static_cast<float>(bounds.bottom - bounds.top) };

        g2_Draw2D(m_TxWarning, &pixel, &position, &scale, nullptr, 0.0f, 0x80FF0000, true);

        return 0;
    }

    Transform transform   = m_Transform;
    transform.position.y -= 48.0f;

    m_Animator->Render(transform, viewOffset);

    return 0;
}

void Lightning::OnTrigger(GameObject* other)
{
    auto* collider = GetComponent<Collider>();
    if (!m_IsActive || !collider->enabled)
        return;

    auto* player = dynamic_cast<Player*>(other);
    if (!player || !player->IsAlive())
        return;

    collider->enabled = false;
    Attack(player);
}