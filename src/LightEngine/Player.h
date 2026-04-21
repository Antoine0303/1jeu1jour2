#pragma once
#include "Entity.h"

class Player : public Entity
{
	bool isDead = false;
public:
	void OnCollision(Entity* other) override;
	bool GetDead() { return isDead; };
	void OnUpdate() override;
};

