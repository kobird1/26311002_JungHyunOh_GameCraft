#pragma once

#include "Monster.h"
#include <random>

enum BossPattern
{
    BOSS_BOLT,
    BOSS_SPIKE,
    BOSS_LIGHTNING,
    BOSS_PATTERN_COUNT,
};

class Boss : public Monster
{
public:
    Boss(const VEC2& playerPos);

    int Init() override;
    int Destroy() override;
    int Update() override;
    int Render(const VEC2& viewOffset) override;

    int GetPhase() const { return m_Hp <= 15 ? 2 : 1; }

    void OnTrigger(GameObject* other) override {}
    int GetMaxHp() const { return m_MaxHp; }

protected:
    void UpdatePattern(long long deltaTime);
    void Attack(Character* other) override;

protected:
    int m_Width{ 160 };
    int m_Height{ 128 };

    std::mt19937 m_Random{ std::random_device{}() };

    BossPattern m_Pattern{ BOSS_BOLT };

};