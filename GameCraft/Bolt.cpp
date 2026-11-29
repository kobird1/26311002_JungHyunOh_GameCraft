#include "Bolt.h"
#include "Player.h"

Bolt::Bolt(VEC2 dir, float speed)
    : Projectile(dir, speed)
{
}

int Bolt::Init()
{
    m_Animator->Init("resource/texture/Bolt_venom.png", 32, 32);

    auto* collider = AddComponent<Collider>();
    collider->bounds  = { -24, -12, 24, 12 };
    collider->enabled = false;

    m_Transform.scale = { m_Direction.x * 3.0f, 3.0f };
    m_Damage          = 1;

    m_Flipbooks.push_back(Animation{ 0, 8, 100 });
    m_Animator->SetAnimation(m_Flipbooks[0]);

    return 0;
}

int Bolt::Update()
{
    constexpr long long waitTime { 600 };
    constexpr float     centerX  { -68.0f };

    long long deltaTime = g_pApp->GetDeltaTime();
    long long moveTime  = deltaTime;

    m_Animator->Update(deltaTime);

    if (m_WaitElapsed < waitTime)
    {
        m_WaitElapsed += deltaTime;
        if (m_WaitElapsed < waitTime)
            return 0;

        moveTime = m_WaitElapsed - waitTime;
        GetComponent<Collider>()->enabled = true;
    }

    if (m_Transform.position.x == centerX)
    {
        m_IsActive = false;
        return 0;
    }

    Move(m_Direction, moveTime);

    if ((centerX - m_Transform.position.x) * m_Direction.x <= 0.0f)
        m_Transform.position.x = centerX;

    return 0;
}

void Bolt::OnTrigger(GameObject* other)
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