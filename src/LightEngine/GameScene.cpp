#include "GameScene.h"

#include "Player.h"
#include "Obstacle.h"
#include "Debug.h"

int GenerateRandomNumber(int min, int max)
{
	return rand() % (max - min + 1) + min;
}

void GameScene::OnInitialize()
{
	pEntity1 = CreateEntity<Player>(25, sf::Color::White);
	pEntity1->SetPosition(GetWindowWidth()/2, GetWindowHeight()/2);

	leftside = GetWindowWidth() / 4;
	rightside = GetWindowWidth() - GetWindowWidth() / 4;

	upside = GetWindowHeight() / 4;
	downside = GetWindowHeight() - GetWindowHeight() / 4;
	
}

void GameScene::OnEvent(const sf::Event& event)
{
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		

		int x = event.mouseButton.x;
		int y = event.mouseButton.y;

		if (event.mouseButton.x <= leftside)
		{
			x = leftside;
			
		}
		if (event.mouseButton.x >= rightside)
		{
			x = rightside;
			
		}
		if (event.mouseButton.y <= upside)
		{
			y = upside;
			
		}
		if (event.mouseButton.y >= downside)
		{
			y = downside;
			
		}

		pEntity1->GoToPosition(x, y, 1000.f);
		
	}
}

void GameScene::OnUpdate()
{
	if (pEntity1->GetDead() == false && mScore > 0)
	{
		

		Debug::DrawRectangle(leftside - 25, upside - 25, leftside * 2 + 50, upside * 2 + 50, sf::Color::White);

		GenerateObstacles();
		mSpeed += 3 * GetDeltaTime();
		mScore -= GetDeltaTime();
		maxCooldown -= 0.015 * GetDeltaTime();

		Debug::DrawText(GetWindowWidth() / 2, 50, std::to_string((int)mScore), 0.5, 0.5, sf::Color::White, 50);

		for (int i = mObstacles.size() - 1; i >= 0; i--)
		{
			for (int y = mObstacles.size() - 1; y >= 0; y--)
			{
				if (mObstacles[i] == mObstacles[y])
					continue;
				if (mObstacles[i]->IsColliding(mObstacles[y]))
				{
					sf::Vector2f newDir = { (mObstacles[i]->GetDirection().x + mObstacles[y]->GetDirection().x) / 2,
						(mObstacles[i]->GetDirection().y + mObstacles[y]->GetDirection().y) / 2 };

					Obstacle* biggest = nullptr;

					if (mObstacles[i]->GetRadius() <= mObstacles[y]->GetRadius() && mObstacles[y]->GetType() != 2 && mObstacles[y]->GetDirection().x != NULL)
						biggest = mObstacles[y];
					else
						biggest = mObstacles[i];

					int type = GenerateRandomNumber(1, 5);
					int size = mObstacles[i]->GetRadius() + mObstacles[y]->GetRadius();
					sf::Color color = sf::Color(255, 0, 0, 255);
					if (type == 1)
						color = sf::Color(0, 255, 0, 255);
					
					mObstacles.push_back(CreateEntity<Obstacle>(size, color));
					mObstacles[mObstacles.size() - 1]->SetType(type);
					mObstacles[mObstacles.size() - 1]->SetRebond(true);
					mObstacles[mObstacles.size() - 1]->SetPosition(biggest->GetPosition().x, biggest->GetPosition().y);
					
					
					mObstacles[mObstacles.size() - 1]->SetDirection(biggest->GetDirection().x, biggest->GetDirection().y, mSpeed);

					mObstacles[i]->Destroy();
					mObstacles[y]->Destroy();

					if (y > i)
					{

						mObstacles.erase(mObstacles.begin() + y);
						mObstacles.erase(mObstacles.begin() + i);

					}
					else
					{

						mObstacles.erase(mObstacles.begin() + y);
						mObstacles.erase(mObstacles.begin() + i - 1);

					}
					return;
				}
			}
		}
	}
	if(pEntity1->GetDead() == true)
	{
		endgame = true;
		
	}
	if (endgame == true)
	{
		Debug::DrawText(GetWindowWidth() / 2, GetWindowHeight() / 2 - 50, "You survived for", 0.5, 0.5, sf::Color::Red, 100);
		Debug::DrawText(GetWindowWidth() / 2, GetWindowHeight() / 2 + 50, std::to_string(60 - (int)mScore) + " seconds", 0.5, 0.5, sf::Color::White, 100);
		return;
	}
	if (mScore <= 0)
	{
		pEntity1->Destroy();
		Debug::DrawText(GetWindowWidth() / 2, GetWindowHeight() / 2 - 50, "You won !", 0.5, 0.5, sf::Color::Green, 100);
		return;
	}
}

void GameScene::GenerateObstacles()
{
	int randomSize = GenerateRandomNumber(10, 20);
	int side = GenerateRandomNumber(1, 4);
	float x = 0;
	float y = 0;
	switch(side)
	{

	case 1:
	{
		y = GenerateRandomNumber(0, GetWindowHeight());
		x = -50;
		break;
	}
	case 2:
	{
		y = GenerateRandomNumber(0, GetWindowHeight());
		x = GetWindowWidth() + 50;
		break;
	}
	case 3:
	{
		x = GenerateRandomNumber(0, GetWindowWidth());
		y = -50;
		break;
	}
	case 4:
	{
		x = GenerateRandomNumber(0, GetWindowWidth());
		y = GetWindowHeight() + 50;
		break;
	}
	}
	
	if (cooldown > 0)
	{
		cooldown -= GetDeltaTime();
	}
	else
	{
		cooldown = maxCooldown;
		InitObstacle(randomSize, x, y);
	}
}

void GameScene::InitObstacle(int size, float x, float y)
{
	int type = GenerateRandomNumber(1, 6);
	sf::Color color = sf::Color(255, 0, 0, 255);
	if (type == 1)
		color = sf::Color(0,255, 0, 255);
	if (type == 6)
		color = sf::Color(0,0, 255, 255);
	mObstacles.push_back(CreateEntity<Obstacle>(size, color));
	mObstacles[mObstacles.size() - 1]->SetType(type);
	mObstacles[mObstacles.size() - 1]->SetPosition(x, y - size);
	if(type == 6)
		mObstacles[mObstacles.size() - 1]->GoToPosition(pEntity1->GetPosition().x, pEntity1->GetPosition().y, mSpeed);
	else
		mObstacles[mObstacles.size() - 1]->GoToDirection(pEntity1->GetPosition().x, pEntity1->GetPosition().y, mSpeed);
}