#include "Arrow.h"
#include "Monster.h"

Arrow::Arrow(VEC2 dir, float speed)
	:Projectile(dir, speed)
{
}

int Arrow::Init()
{
	m_Animator->Init("resource/texture/Arrow.png", 3, 15);
	AddComponent<Collider>()->bounds = { -5, -5, 5, 5 };
	m_Transform.scale = { 3, 3 };
	m_Damage          = 1;

	m_Flipbooks.push_back(Animation{ 0, 1, 1, false });

	m_Animator->SetAnimation(m_Flipbooks[0]);

	return 0;
}

void Arrow::OnTrigger(GameObject* other)
{
	auto* monster = dynamic_cast<Monster*>(other);
	if (!monster || !monster->IsAlive())
		return;

	m_IsActive = false;
	Attack(monster);
}