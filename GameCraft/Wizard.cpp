#include "Wizard.h"
#include "App.h"
#include "GameSound.h"
#include "ObjectSpawner.h"
#include "Magic.h"

Wizard::Wizard(const VEC2& playerPos)
    : Monster(playerPos)
{

}

int Wizard::Init()
{
    m_Animator->Init("resource/texture/Wizard.png", m_Width, m_Height);
    AddComponent<Collider>()->bounds = { -48, -48, 48, 48 };
    m_Transform.position = { 650, 100 };
    m_Transform.scale    = { 3, 3 };
    m_MoveSpeed          = 50;
    m_MaxHp              = 1;
    m_Hp = m_MaxHp;      
                         
    m_AttackRange        = 350;
    m_AttackCoolTime     = 3.0f;

    m_Flipbooks.push_back(Animation{ 2,  5, 200, true,  4 });        //´ë±â
    m_Flipbooks.push_back(Animation{ 2,  6, 200, true,  3 });        //°È±â
    m_Flipbooks.push_back(Animation{ 2, 10, 100, false, 0 });        //°ø°Ý
    m_Flipbooks.push_back(Animation{ 2,  1, 200, false, 2 });        //¸Â±â
    m_Flipbooks.push_back(Animation{ 2,  4, 200, false, 5 });        //»ç¸Á

    m_Animator->SetAnimation(m_Flipbooks[m_State]);

    return 0;
}

int Wizard::Destroy()
{
    return 0;
}

int Wizard::Update()
{
    long long deltaTime = g_pApp->GetDeltaTime();

    if (!IsAlive())
    {
        if (m_State != MONSTER_DEAD)
            GetGameSound()->Play("EnemyDeath", false);

        m_State = MONSTER_DEAD;

        m_Animator->SetAnimation(m_Flipbooks[m_State]);
        m_Animator->Update(deltaTime);

        if (m_Animator->IsFinished())
            m_IsActive = false;

        return 0;
    }
    m_Direction = (m_PlayerPos.x > m_Transform.position.x) ? MONSTER_RIGHT : MONSTER_LEFT;

    UpdateBehavior(deltaTime);
    m_Animator->SetAnimation(m_Flipbooks[m_State]);
    m_Animator->Update(deltaTime);

    return 0;
}

int Wizard::Render(const VEC2& viewOffset)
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

void Wizard::Attack(Character* other)
{
    const float offsetX = (m_Direction == MONSTER_RIGHT) ? 16.5f : -16.5f;
    VEC2 spawnPos { m_Transform.position.x + offsetX
                  , m_Transform.position.y - 25.5f };

    VEC2 direction { m_PlayerPos.x - spawnPos.x
                   , m_PlayerPos.y - spawnPos.y };

    GetGameSound()->Play("FireBall", false);
    auto* projectile = GetObjectSpawner()->Spawn<Magic>(6, direction, 250.0f);
    if (projectile)
        projectile->m_Transform.position = spawnPos;
}

void Wizard::BeginAttack(Character* target)
{
    m_HasFired = false;
}

bool Wizard::UpdateAttack(long long, Character* target)
{
    if (!m_HasFired && m_Animator->IsCurrentFrame(5))
    {
        m_HasFired = true;
        Attack(target);
    }

    return m_Animator->IsFinished();
}