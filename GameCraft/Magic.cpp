#include "Magic.h"
#include "Player.h"

Magic::Magic(VEC2 dir, float speed)
	:Projectile(dir, speed)
{
}

int Magic::Init()
{
	m_Animator->Init("resource/texture/Magic.png", 15, 15);
	AddComponent<Collider>()->bounds = { -10, -10, 11, 11 };
	m_Transform.scale = { 3, 3 };
	m_Damage          = 1;

	m_Flipbooks.push_back(Animation{ 0, 1, 1, false });

	m_Animator->SetAnimation(m_Flipbooks[0]);

	return 0;
}

void Magic::OnTrigger(GameObject* other)
{
	auto* player = dynamic_cast<Player*>(other);
	if (!player || !player->IsAlive())
		return;

	m_IsActive = false;
	Attack(player);
}