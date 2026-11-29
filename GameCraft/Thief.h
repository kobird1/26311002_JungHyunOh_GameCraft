#pragma once

#include "Monster.h"

class Thief : public Monster
{
public:
	Thief(const VEC2& playerPos);

	int Init() override;
	int Destroy() override;
	int Update() override;
	int Render(const VEC2& viewOffset) override;

protected:
	void Attack(Character* other) override;
	void BeginAttack(Character* target) override;
	bool UpdateAttack(long long deltaTime, Character* target) override;

protected:
	int	m_Width  { 48 };
	int	m_Height { 32 };

	long long m_WaitElapsed   {};
	VEC2      m_DashDirection {};
	bool      m_IsDashing     {};
	bool      m_HasHit        {};
};

