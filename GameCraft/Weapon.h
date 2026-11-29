#pragma once

#include "GameObject.h"
#include "Animator.h"
#include <memory>

class Weapon : public GameObject
{
public:
	Weapon(const VEC2& pivot, const VEC3i& mousePos);

	int Init() override;
	int Destroy() override;
	int Update() override;
	int Render(const VEC2& viewOffset) override;

	void Attack();
	void CancelAttack();

protected:
	Animator*    m_Animator      { AddComponent<Animator>() };
	int			 m_Width         { 48 };
	int			 m_Height        { 48 };

	const VEC2&	 m_ParentPivot;
	const VEC3i& m_MousePos;

	VEC2         m_AimDirection  {};
	float        m_CoolTime      { 2.0f };
	float        m_CoolRemaining {};
	bool         m_IsAttacking   {};

	vector<Animation> m_Flipbooks;
};

