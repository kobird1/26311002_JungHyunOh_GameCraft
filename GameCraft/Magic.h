#pragma once

#include "Projectile.h"

class Magic : public Projectile
{
public:
	Magic(VEC2 dir, float speed);

	int Init() override;

	void OnTrigger(GameObject* other) override;
};

