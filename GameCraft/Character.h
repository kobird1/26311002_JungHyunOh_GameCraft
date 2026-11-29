#pragma once

#include "GameObject.h"
#include "Animator.h"
#include "ICollidable.h"
#include "Collider.h"
#include <vector>

class Character : public GameObject, public ICollidable
{
public:
	void TakeDamage(int damage);
	virtual void Attack(Character* other) = 0;

	void Move(const VEC2& moveDirection, long long deltaTime);
	bool IsAlive() const;

	int GetHp() const { return m_Hp; }

protected:
	Animator*         m_Animator  { AddComponent<Animator>() };
	vector<Animation> m_Flipbooks {};

	int   m_Hp	      {};
	int   m_MaxHp	  {};
	int   m_Damage	  {};

	float m_MoveSpeed {};
};

