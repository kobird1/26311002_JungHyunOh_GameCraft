#include "Boss.h"
#include "App.h"
#include "GameSound.h"
#include "ObjectSpawner.h"
#include "Bolt.h"
#include "Spike.h"
#include "Lightning.h"

Boss::Boss(const VEC2& playerPos)
    : Monster(playerPos)
{
}

int Boss::Init()
{
    m_Animator->Init("resource/texture/Boss.png", m_Width, m_Height);
    AddComponent<Collider>()->bounds = { -60, -24, 72, 156 };

    m_Transform.position = { -68.0f, -300.0f };
    m_Transform.scale = { 3, 3 };
    m_MoveSpeed = 0;
    m_MaxHp = 30;
    m_Hp = m_MaxHp;

    m_AttackCoolTime = 2.5f;
    m_AttackCoolRemaining = m_AttackCoolTime;

    m_Flipbooks.push_back(Animation{ 0,  8, 150 });                // 대기
    m_Flipbooks.push_back(Animation{ 0,  8, 100, true,  1 });      // 이동
    m_Flipbooks.push_back(Animation{ 0, 13, 100, false, 2 });      // 시전
    m_Flipbooks.push_back(Animation{ 0,  5, 100, false, 5 });      // 피격
    m_Flipbooks.push_back(Animation{ 0,  9, 100, false, 6 });      // 사망

    m_Animator->SetAnimation(m_Flipbooks[m_State]);

    std::uniform_int_distribution<int> distribution(0, BOSS_PATTERN_COUNT - 1);
    m_Pattern = static_cast<BossPattern>(distribution(m_Random));

    return 0;
}

int Boss::Destroy()
{
    return 0;
}

int Boss::Update()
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

    UpdatePattern(deltaTime);

    m_Animator->SetAnimation(m_Flipbooks[m_State]);
    m_Animator->Update(deltaTime);

    return 0;
}

int Boss::Render(const VEC2& viewOffset)
{
    m_Animator->Render(m_Transform, viewOffset);

    return 0;
}

void Boss::UpdatePattern(long long deltaTime)
{
    if (MONSTER_ATTACK == m_State)
    {
        if (m_Animator->IsFinished())
        {
            m_State = MONSTER_IDLE;
            m_AttackCoolRemaining = GetPhase() == 2 ? 1.5f : m_AttackCoolTime;
        }

        return;
    }

    m_AttackCoolRemaining -= deltaTime * 0.001f;
    if (m_AttackCoolRemaining > 0.0f)
        return;

    m_State = MONSTER_ATTACK;
    Attack(nullptr);
}

void Boss::Attack(Character* other)
{
    const VEC2 target = m_PlayerPos;

    if (BOSS_BOLT == m_Pattern)
    {
        for (int i = 0; i < 2; ++i)
        {
            VEC2 direction{ i == 0 ? 1.0f : -1.0f, 0.0f };
            VEC2 spawnPos{ i == 0 ? -468.0f : 332.0f, target.y };

            auto* bolt = GetObjectSpawner()->Spawn<Bolt>(6, direction, 300.0f);
            if (bolt)
                bolt->m_Transform.position = spawnPos;
        }
    }
    else if (BOSS_SPIKE == m_Pattern)
    {
        auto* spike = GetObjectSpawner()->Spawn<Spike>(6, {}, 0.0f);
        if (spike)
            spike->m_Transform.position = target;
    }
    else if (BOSS_LIGHTNING == m_Pattern)
    {
        auto* lightning = GetObjectSpawner()->Spawn<Lightning>(6, {}, 0.0f);
        if (lightning)
            lightning->m_Transform.position = target;
    }

    std::uniform_int_distribution<int> distribution(1, BOSS_PATTERN_COUNT - 1);

    m_Pattern = static_cast<BossPattern>((m_Pattern + distribution(m_Random)) % BOSS_PATTERN_COUNT);
}