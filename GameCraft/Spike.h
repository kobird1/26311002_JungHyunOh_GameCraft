#pragma once

#include "Projectile.h"

class Spike : public Projectile
{
public:
    Spike(VEC2 dir, float speed);
    ~Spike() override;

    int Init() override;
    int Update() override;
    int Render(const VEC2& viewOffset) override;

    void OnTrigger(GameObject* other) override;

protected:
    long long m_WaitTime{ 900 };
    long long m_WaitElapsed{};

    int m_TxWarning{ -1 };
};