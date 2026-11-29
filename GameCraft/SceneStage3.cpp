#include "SceneStage3.h"
#include "GameInput.h"
#include "GameSound.h"
#include "App.h"
#include "Collider.h"
#include "ICollidable.h"
#include "Projectile.h"
#include "ObjectSpawner.h"
#include "Knight.h"
#include "Wizard.h"
#include "Thief.h"

SceneStage3::SceneStage3()
{
	m_message = "Scene Play";
}

int SceneStage3::Init()
{
	m_TxBG = g2_TextureLoad("resource/texture/Stage03.png");
	GetGameSound()->Play("StageBGM", true);
	m_Font = g2_FontCreate("¸¼Àº °íµñ", 30);

	m_Camera.Init();

	auto player = std::make_unique<Player>();
	player->Init();
	m_Player = player.get();
	m_TxPlayerHp = g2_TextureLoad("resource/texture/PlayerHp.png");

	m_Camera.AddObject(5, m_Player);
	m_Objects.push_back(std::move(player));

	SpawnEnemy<Knight>({ -310, 20 });
	SpawnEnemy<Knight>({ 210, -40 });
	SpawnEnemy<Knight>({ 710, -100 });
	SpawnEnemy<Knight>({ 1230, -40 });
	SpawnEnemy<Wizard>({ 170, -380 });
	SpawnEnemy<Wizard>({ 750, -380 });
	SpawnEnemy<Thief>({ -310, -380 });
	SpawnEnemy<Thief>({ 1230, -270 });

	return 0;
}

int SceneStage3::Update()
{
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

	if (!m_Player->m_IsActive)
	{
		g_pApp->ChangeScene(GAME_PHASE::SCENE_PLAYRESULT);
		return 0;
	}

	RemoveInactiveObjects();

	m_Camera.m_Transform.position = m_Player->m_Transform.position;

	const auto& pos = m_Player->m_Transform.position;
	const bool atStairs = pos.x >= 376.0f && pos.x <= 544.0f && pos.y <= -440.0f;

	if (0 == m_EnemyCount && m_Player->IsAlive() && atStairs)
		g_pApp->ChangeScene(GAME_PHASE::SCENE_STAGEBOSS);

	return 0;
}

int SceneStage3::Render()
{
	VEC2 viewOffset = m_Camera.GetViewOffset();

	VEC2 position{ -500.0f + viewOffset.x
				  , -644.0f + viewOffset.y };

	VEC2 scale{ 3.0f, 3.0f };

	g2_Draw2D(m_TxBG, nullptr, &position, &scale);
	m_Camera.Draw();
	
	int hp = m_Player->GetHp();
	if (hp > 0)
	{
		RECT frame    { 0, (3 - hp) * 128, 128, (4 - hp) * 128 };
		VEC2 position { 20.0f, 20.0f };
		VEC2 scale    { 0.5f, 0.5f };

		g2_Draw2D(m_TxPlayerHp, &frame, &position, &scale);
	}

	g2_FontDrawText(m_Font, { 1150, 20, 1260, 60 }, 0xFFFFFFFF, "STAGE 3");

	return 0;
}

int SceneStage3::Destroy()
{
	g2_TextureRelease(m_TxBG);
	GetGameSound()->Stop("StageBGM");

	m_Camera.ClearObjects();
	m_Objects.clear();
	m_Player = nullptr;
	g2_TextureRelease(m_TxPlayerHp);
	m_EnemyCount = 0;

	return 0;
}

void SceneStage3::CheckCollisions()
{
	for (int i = 0; i < static_cast<int>(m_Objects.size()); ++i)
	{
		const RECT mapBounds{ -500, -500, 1420, 652 };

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

void SceneStage3::RemoveInactiveObjects()
{
	for (auto it = m_Objects.begin(); it != m_Objects.end();)
	{
		if (!(*it)->m_IsActive)
		{
			if (dynamic_cast<Monster*>(it->get()))
				--m_EnemyCount;

			m_Camera.RemoveObject(it->get());
			it = m_Objects.erase(it);
			continue;
		}
		++it;
	}
}

bool SceneStage3::KeepInsideMap(GameObject* object, const RECT& mapBounds)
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
