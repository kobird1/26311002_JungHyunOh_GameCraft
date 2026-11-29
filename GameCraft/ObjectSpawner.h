#pragma once

#include "GameObject.h"
#include <vector>
#include <memory>
#include <utility>

struct SpawnedObject
{
	int layer;
	std::unique_ptr<GameObject> object;
};

class ObjectSpawner
{
public:
	template<typename T>
	T* Spawn(int layer, VEC2 dir, float speed)
	{
		auto object = std::make_unique<T>(dir, speed);
		if (object->Init() < 0)
			return nullptr;

		T* result = object.get();
		m_SpawnedObjects.push_back(SpawnedObject { layer, std::move(object) });

		return result;
	}

	int                   Init();
	vector<SpawnedObject> TakeSpawnedObjects();
	void                  Clear();

protected:
	vector<SpawnedObject> m_SpawnedObjects;
};

ObjectSpawner* GetObjectSpawner();