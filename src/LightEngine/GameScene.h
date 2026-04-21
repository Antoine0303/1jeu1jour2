#pragma once
#include <vector>
#include "Scene.h"
class Obstacle;
class Player;

class GameScene : public Scene
{
	Player* pEntity1;
	std::vector<Obstacle*> mObstacles;
	float cooldown = 1;
	float mSpeed = 300;
	float mScore = 60;

	float maxCooldown = 1;
	int leftside;
	int rightside;
	bool endgame = false;
	int upside;
	int downside;
private:


public:
	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;
	void InitObstacle(int size, float x, float y);
	void GenerateObstacles();
	void CheckFusion();
};


