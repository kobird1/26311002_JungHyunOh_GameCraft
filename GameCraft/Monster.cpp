#include "Monster.h"
#include "App.h"
#include "Player.h"

Monster::Monster(const VEC2& playerPos)
	: m_PlayerPos(playerPos)
{

}

void Monster::UpdateBehavior(long long deltaTime)
{
	m_AttackCoolRemaining -= deltaTime * 0.001f;

	Character* target = m_Player;
	m_Player = nullptr;

	if (MONSTER_ATTACK == m_State)
	{
		if (UpdateAttack(deltaTime, target))
			EndAttack();

		return;
	}

	if (!IsPlayerInAttackRange(m_AttackRange))
	{
		Movement(deltaTime);

		return;
	}

	m_State = MONSTER_IDLE;

	if (m_AttackCoolRemaining <= 0.0f)
	{
		m_AttackCoolRemaining = m_AttackCoolTime;
		m_State = MONSTER_ATTACK;
		BeginAttack(target);
	}
}

void Monster::SetPlayer(Character* player)
{
	if (m_Player)
		return;

	m_Player = player;
}

void Monster::OnTrigger(GameObject* other)
{
	if (!IsAlive())
		return;

	auto* player = dynamic_cast<Player*>(other);
	if (player && player->IsAlive())
		SetPlayer(player);
}

void Monster::Movement(long long deltaTime)
{
	VEC2 moveDir{ m_PlayerPos.x - m_Transform.position.x
				, m_PlayerPos.y - m_Transform.position.y };

	Move(moveDir, deltaTime);
	m_State = MONSTER_WALK;
}

bool Monster::IsPlayerInAttackRange(float range) const
{
	float dx = m_PlayerPos.x - m_Transform.position.x;
	float dy = m_PlayerPos.y - m_Transform.position.y;

	float distanceSquared = dx * dx + dy * dy;

	return distanceSquared < range * range;
}

void Monster::BeginAttack(Character* target)
{
	Attack(target);
}

bool Monster::UpdateAttack(long long deltaTime, Character* target)
{
	return m_Animator->IsFinished();
}

void Monster::EndAttack()
{
	m_State = MONSTER_IDLE;
}