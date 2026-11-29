#pragma once

#include "Monster.h"

class Wizard : public Monster
{
public:
	Wizard(const VEC2& playerPos);

	int Init() override;
	int Destroy() override;
	int Update() override;
	int Render(const VEC2& viewOffset) override;

protected:
	void Attack(Character* other) override;
	void BeginAttack(Character* target) override;
	bool UpdateAttack(long long deltaTime, Character* target) override;

protected:
	int	 m_Width    { 32 };
	int	 m_Height   { 32 };

	bool m_HasFired {};
};