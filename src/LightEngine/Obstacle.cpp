#include "Obstacle.h"


#include <iostream>

void Obstacle::OnCollision(Entity* other)
{

}

void Obstacle::OnUpdate()
{
	cooldown -= GetDeltaTime();
	if (cooldown < 0)
		mrebond = true;
	msmallcooldown -= GetDeltaTime();
	if (msmallcooldown < 0)
		msmallrebond = true;
	int leftside = 0 + GetRadius();
	int rightside = GetScene()->GetWindowWidth() - GetRadius();

	int upside = 0 + GetRadius();
	int downside = GetScene()->GetWindowHeight()- GetRadius();

	if (mtype == 1 && mrebond == true)
	{
		if (GetPosition().x <= leftside || GetPosition().x >= rightside)
		{
			SetDirection(-GetDirection().x, GetDirection().y);
		}
		
		if (GetPosition().y <= upside || GetPosition().y >= downside)
		{
			SetDirection(GetDirection().x, -GetDirection().y);
		}
	}

}
