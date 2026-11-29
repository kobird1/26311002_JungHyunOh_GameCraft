#include "Thief.h"
#include "App.h"
#include "GameSound.h"
#include <cmath>

Thief::Thief(const VEC2& playerPos)
    : Monster(playerPos)
{

}

int Thief::Init()
{
    m_Animator->Init("resource/texture/Thief.png", m_Width, m_Height);
    AddComponent<Collider>()->bounds = { -48, -48, 48, 48 };
    m_Transform.position = { 650, 100 };
    m_Transform.scale    = { 3, 3 };
    m_MoveSpeed          = 80;
    m_Damage             = 1;
    m_MaxHp              = 2;
    m_Hp                 = m_MaxHp;

    m_AttackRange        = 250;
    m_AttackCoolTime     = 2.0f;

    m_Flipbooks.push_back(Animation{ 0, 8, 200 });                  //´ë±â
    m_Flipbooks.push_back(Animation{ 0, 7, 200, true,  1 });        //°È±â
    m_Flipbooks.push_back(Animation{ 0, 6, 100, false, 2 });        //°ø°Ý
    m_Flipbooks.push_back(Animation{ 0, 2, 200, false, 4 });        //¸Â±â
    m_Flipbooks.push_back(Animation{ 0, 4, 200, false, 3 });        //»ç¸Á

    m_Animator->SetAnimation(m_Flipbooks[m_State]);

    return 0;
}

int Thief::Destroy()
{
    return 0;
}

int Thief::Update()
{
    long long deltaTime = g_pApp->GetDeltaTime();

    if (!IsAlive())
    {
        if (m_State != MONSTER_DEAD)
            GetGameSound()->Play("EnemyDeath", false);

        m_State = MONSTER_DEAD;

        m_Animator->SetAnimation(m_Flipbooks[m_State]);
        m_Animator->StopAnimation(false);
        m_Animator->Update(deltaTime);

        if (m_Animator->IsFinished())
            m_IsActive = false;

        return 0;
    }
    if (m_State != MONSTER_ATTACK)
        m_Direction = (m_PlayerPos.x > m_Transform.position.x) ? MONSTER_RIGHT : MONSTER_LEFT;

    UpdateBehavior(deltaTime);
    m_Animator->SetAnimation(m_Flipbooks[m_State]);
    m_Animator->Update(deltaTime);

    return 0;
}

int Thief::Render(const VEC2& viewOffset)
{
    if (!IsAlive())
    {
        m_Animator->Render(m_Transform, viewOffset);
        return 0;
    }
    m_Transform.scale.x = (m_Direction == MONSTER_LEFT) ? -3.0f : 3.0f;

    m_Animator->Render(m_Transform, viewOffset);

    return 0;
}

void Thief::Attack(Character* other)
{
    if (nullptr == other)
        return;

    other->TakeDamage(m_Damage);
}

void Thief::BeginAttack(Character* target)
{
    m_WaitElapsed   = 0;
    m_DashDirection = {};
    m_IsDashing     = false;
    m_HasHit        = false;

    m_DashDirection = { m_PlayerPos.x - m_Transform.position.x
                      , m_PlayerPos.y - m_Transform.position.y };

    const float length = std::sqrt(m_DashDirection.x * m_DashDirection.x + m_DashDirection.y * m_DashDirection.y);

    if (length > 0.0f)
    {
        m_DashDirection.x /= length;
        m_DashDirection.y /= length;
    }
    else
        m_DashDirection = { MONSTER_RIGHT == m_Direction ? 1.0f : -1.0f, 0.0f };

    m_Animator->StopAnimation(false);
}

bool Thief::UpdateAttack(long long deltaTime, Character* target)
{
    constexpr int       pauseFrame { 1 };
    constexpr long long waitTime   { 600 };
    constexpr float     dashSpeed  { 600.0f };

    if (m_Animator->IsFinished())
    {
        m_IsDashing = false;
        return true;
    }

    long long moveTime = deltaTime;

    if (!m_IsDashing)
    {
        if (!IsPlayerInAttackRange(m_AttackRange))
        {
            m_Animator->StopAnimation(false);
            return true;
        }

        if (!m_Animator->IsCurrentFrame(pauseFrame))
            return false;

        m_Animator->StopAnimation(true);

        m_WaitElapsed += deltaTime;
        if (m_WaitElapsed < waitTime)
            return false;

        moveTime = m_WaitElapsed - waitTime;

        m_IsDashing = true;
        m_Animator->StopAnimation(false);
        GetGameSound()->Play("Slash", false);
    }

    const float distance    = dashSpeed * moveTime * 0.001f;
    m_Transform.position.x += m_DashDirection.x * distance;
    m_Transform.position.y += m_DashDirection.y * distance;

    if (!m_HasHit && target && target->IsAlive())
    {
        Attack(target);
        m_HasHit = true;
    }

    return false;
}
