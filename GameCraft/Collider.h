#pragma once
#include "Component.h"
#include "glc2d.h"

class Collider : public Component
{
public:
	RECT GetWorldBounds(const VEC2& position) const;

public:
	RECT bounds  {};
	bool enabled { true };
};

