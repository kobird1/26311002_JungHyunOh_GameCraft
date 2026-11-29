#include "SceneStageBoss.h"
#include "GameInput.h"
#include "GameSound.h"
#include "App.h"
#include "Collider.h"
#include "ICollidable.h"
#include "Projectile.h"
#include "ObjectSpawner.h"
#include "Boss.h"

SceneStageBoss::SceneStageBoss()
{

}

int SceneStageBoss::Init()
{
	m_TxBG = g2_TextureLoad("resource/texture/StageBoss.png");
	GetGameSound()->Play("BossBGM", true);
	m_Font = g2_FontCreate("¸¼Àº °íµñ", 30);

	m_Camera.Init();

	auto player = std::make_unique<Player>();
	player->Init();
	m_Player = player.get();
	m_Player->m_Transform.position = { -68.0f, 52.0f };
	m_TxPlayerHp = g2_TextureLoad("resource/texture/PlayerHp.png");

	m_Camera.AddObject(5, m_Player);
	m_Objects.push_back(std::move(player));

	auto boss = std::make_unique<Boss>(m_Player->m_Transform.position);
	boss->Init();
	m_Boss = boss.get();
	m_TxBossHp = g2_TextureLoad("resource/texture/BosshpBar.png");

	m_Camera.AddObject(5, m_Boss);
	m_Objects.push_back(std::move(boss));

	return 0;
}

int SceneStageBoss::Update()
{
	if (!m_Player->IsAlive())
	{
		m_Player->Update();

		if (!m_Player->m_IsActive)
			g_pApp->ChangeScene(GAME_PHASE::SCENE_PLAYRESULT);

		return 0;
	}

	if (m_Boss && !m_Boss->IsAlive())
	{
		m_Boss->Update();

		if (!m_Boss->m_IsActive)
			g_pApp->ChangeScene(GAME_PHASE::SCENE_CLEAR);

		return 0;
	}

	for (auto& object : m_Objects)
	{
		if (object->m_IsActive)
			object->Update();
	}

	for (auto& spawned : GetObjectSpawner()->TakeSpawnedObjects())
	{
		spawned.object->Update();
		m_Camera.AddObject(spawned.layer, spawned.object.get());
		m_Objects.push_back(std::move(spawned.object));
	}

	CheckCollisions();
	RemoveInactiveObjects();

	m_Camera.m_Transform.position = m_Player->m_Transform.position;

	return 0;
}

int SceneStageBoss::Render()
{
	VEC2 viewOffset = m_Camera.GetViewOffset();

	VEC2 position{ -500.0f + viewOffset.x
				 , -500.0f + viewOffset.y };

	VEC2 scale{ 3.0f, 3.0f };

	g2_Draw2D(m_TxBG, nullptr, &position, &scale);
	m_Camera.Draw();

	DrawBossHp();

	int hp = m_Player->GetHp();
	if (hp > 0)
	{
		RECT frame{ 0, (3 - hp) * 128, 128, (4 - hp) * 128 };
		VEC2 position{ 20.0f, 20.0f };
		VEC2 scale{ 0.5f, 0.5f };

		g2_Draw2D(m_TxPlayerHp, &frame, &position, &scale);
	}

	g2_FontDrawText(m_Font, { 1120, 20, 1260, 60 }, 0xFFFFFFFF, "STAGE BOSS");

	return 0;
}

int SceneStageBoss::Destroy()
{
	g2_TextureRelease(m_TxBG);
	GetGameSound()->Stop("BossBGM");

	m_Camera.ClearObjects();
	m_Objects.clear();

	m_Player = nullptr;
	m_Boss = nullptr;

	g2_TextureRelease(m_TxPlayerHp);
	g2_TextureRelease(m_TxBossHp);
	m_TxBossHp = -1;

	return 0;
}

void SceneStageBoss::CheckCollisions()
{
	for (int i = 0; i < static_cast<int>(m_Objects.size()); ++i)
	{
		const RECT mapBounds{ -500, -500, 364, 124 };

		GameObject* object = m_Objects[i].get();
		if (!object || !object->m_IsActive)
			continue;

		auto* colliderA = object->GetComponent<Collider>();
		if (!colliderA || !colliderA->enabled)
			continue;

		if (KeepInsideMap(object, mapBounds))
		{
			if (auto* projectile = dynamic_cast<Projectile*>(object))
				projectile->m_IsActive = false;
		}

		for (int j = i + 1; j < static_cast<int>(m_Objects.size()); ++j)
		{
			if (!object->m_IsActive || !colliderA->enabled)
				break;

			GameObject* other = m_Objects[j].get();
			if (!other || !other->m_IsActive)
				continue;

			auto* colliderB = other->GetComponent<Collider>();
			if (!colliderB || !colliderB->enabled)
				continue;

			RECT overlap{};
			const RECT boundsA = colliderA->GetWorldBounds(object->m_Transform.position);
			const RECT boundsB = colliderB->GetWorldBounds(other->m_Transform.position);

			if (!IntersectRect(&overlap, &boundsA, &boundsB))
				continue;

			if (auto* receiver = dynamic_cast<ICollidable*>(object))
				receiver->OnTrigger(other);

			if (auto* receiver = dynamic_cast<ICollidable*>(other))
				receiver->OnTrigger(object);
		}
	}
}

void SceneStageBoss::RemoveInactiveObjects()
{
	for (auto it = m_Objects.begin(); it != m_Objects.end();)
	{
		if (!(*it)->m_IsActive)
		{
			if (it->get() == m_Boss)
				m_Boss = nullptr;

			m_Camera.RemoveObject(it->get());
			it = m_Objects.erase(it);
			continue;
		}

		++it;
	}
}

bool SceneStageBoss::KeepInsideMap(GameObject* object, const RECT& mapBounds)
{
	auto* collider = object->GetComponent<Collider>();
	if (!collider)
		return false;

	auto& position = object->m_Transform.position;
	const VEC2  before = position;
	const RECT& bounds = collider->bounds;

	if (position.x + bounds.left < mapBounds.left)
		position.x = static_cast<float>(mapBounds.left - bounds.left);

	else if (position.x + bounds.right > mapBounds.right)
		position.x = static_cast<float>(mapBounds.right - bounds.right);

	if (position.y + bounds.top < mapBounds.top)
		position.y = static_cast<float>(mapBounds.top - bounds.top);

	else if (position.y + bounds.bottom > mapBounds.bottom)
		position.y = static_cast<float>(mapBounds.bottom - bounds.bottom);

	return position.x != before.x || position.y != before.y;
}

void SceneStageBoss::DrawBossHp()
{
	if (!m_Boss || m_TxBossHp < 0)
		return;

	const int hp    = m_Boss->GetHp();
	const int maxHp = m_Boss->GetMaxHp();

	VEC2 position { (g2_GetScnW() - 336.0f) * 0.5f
				   , g2_GetScnH() - 125.0f };

	VEC2 scale { 3, 3 };

	RECT emptyFrame { 784, 0, 896, 32 };
	g2_Draw2D(m_TxBossHp, &emptyFrame, &position, &scale);
	
	const int width = 71 * hp / maxHp;

	if (width > 0)
	{
		RECT fillFrame { 25, 16, 25 + width, 23 };

		VEC2 fillPosition { position.x + 25.0f * scale.x
						  , position.y + 16.0f * scale.y };

		g2_Draw2D(m_TxBossHp, &fillFrame, &fillPosition, &scale);
	}

	g2_FontDrawText(m_Font, { g2_GetScnW() / 2 - 60, g2_GetScnH() - 36
					      , g2_GetScnW() / 2 + 90, g2_GetScnH() - 4 } 
						  , 0xFFFFFFFF, "%d / %d", hp, maxHp);
}