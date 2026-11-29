#pragma once

#include "Projectile.h"

class Bolt : public Projectile
{
public:
    Bolt(VEC2 dir, float speed);

    int Init() override;
    int Update() override;

    void OnTrigger(GameObject* other) override;

protected:
    long long m_WaitElapsed{};
};