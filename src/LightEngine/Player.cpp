#include "Player.h"

#include <iostream>

void Player::OnCollision(Entity* other)
{
	Destroy();
	isDead = true;
}

void Player::OnUpdate()
{
	
}
 