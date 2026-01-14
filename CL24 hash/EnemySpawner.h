#pragma once
#include "GameObject.h"

class EnemySpawner : public GameObject
{
private:
	Stopwatch m_timer;

public:
	EnemySpawner(GameWorld* owner, const Vec2& pos);

	void update() override;
	void draw() const override;
};
