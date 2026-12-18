#pragma once
#include "World.h"

class Player
{
public:
	float mX;
	float mY;
	float mZ;
	World* mWorld;
	void UpdatePlayer();
	Player();
};

