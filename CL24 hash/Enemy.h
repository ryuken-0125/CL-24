#pragma once
#include "GameObject.h"

class Enemy : public GameObject
{
private:
	static constexpr double MOVE_SPEED = 100.0;
	int m_hp = 100;

public:
	Enemy(GameWorld* owner, const Vec2& pos);

	void update() override;
	void draw() const override;
	void damage(int val) override;
};
