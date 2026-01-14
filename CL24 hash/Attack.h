#pragma once
#include "GameObject.h"

class Attack : public GameObject
{
private:
	Stopwatch m_activeTime;

public:
	Attack(GameWorld* owner, const Vec2& pos);

	void update() override;
	void draw() const override;
};
