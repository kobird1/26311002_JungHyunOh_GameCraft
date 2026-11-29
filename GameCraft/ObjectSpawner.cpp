#include "ObjectSpawner.h"

static ObjectSpawner* g_spawner {};

ObjectSpawner* GetObjectSpawner()
{
    return g_spawner;
}

int ObjectSpawner::Init()
{
    g_spawner = this;
    return 0;
}

vector<SpawnedObject> ObjectSpawner::TakeSpawnedObjects()
{
    vector<SpawnedObject> objects;
    objects.swap(m_SpawnedObjects);

    return objects;
}

void ObjectSpawner::Clear()
{
    m_SpawnedObjects.clear();
}
