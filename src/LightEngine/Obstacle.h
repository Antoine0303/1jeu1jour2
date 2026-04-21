#pragma once
#include "Entity.h"

class Obstacle : public Entity
{
	int mtype;
	bool mrebond = false;
	float cooldown = 2;
	bool msmallrebond = false;
	float msmallcooldown = 3;
public:
	void SetType(int type) { mtype = type; };
	int GetType() { return mtype; };

	void SetRebond(bool rebond) { mrebond = rebond; };
	void OnCollision(Entity* other) override;
	void OnUpdate() override;
};

