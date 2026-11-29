#pragma once

#include "Projectile.h"

class Arrow : public Projectile
{
public:
	Arrow(VEC2 dir, float speed);

	int Init() override;

	void OnTrigger(GameObject* other) override;
};

