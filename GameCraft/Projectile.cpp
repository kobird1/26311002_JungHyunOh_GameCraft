#include "Projectile.h"

Projectile::Projectile(VEC2 dir, float speed)
	: m_Direction(dir)
{
	m_MoveSpeed = speed;
}

int Projectile::Update()
{
	long long deltaTime = g_pApp->GetDeltaTime();

	Move(m_Direction, deltaTime);
	m_Animator->Update(deltaTime);

	return 0;
}

int Projectile::Render(const VEC2& viewOffset)
{
	m_Animator->Render(m_Transform, viewOffset);

	return 0;
}

void Projectile::Attack(Character* other)
{
	other->TakeDamage(m_Damage);
}