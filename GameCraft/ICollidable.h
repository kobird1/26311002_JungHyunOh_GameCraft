#pragma once

class GameObject;

class ICollidable
{
public:
	virtual ~ICollidable() = default;
	virtual void OnTrigger(GameObject* other) {};
};

