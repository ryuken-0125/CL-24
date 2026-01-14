#include "stdafx.h"
#include "EnemySpawner.h"
#include "GameWorld.h"
#include "Enemy.h"

EnemySpawner::EnemySpawner(GameWorld* owner, const Vec2& pos)
	: GameObject(owner, U"Spawner")
{
	setPos(pos);
	m_timer.start();

	if (!TextureAsset::IsRegistered(U"SpawnerIcon"))
	{
		TextureAsset::Register(U"SpawnerIcon", 0xF0BCA_icon, 64);
	}
}

void EnemySpawner::update()
{
	// 3秒ごとに敵を生成
	if (m_timer.sF() >= 3.0)
	{
		m_timer.restart();

		// 画面上の敵が5体未満なら生成する
		auto enemies = m_owner->getObjectsByTag(U"Enemy");
		if (enemies.size() < 1000)
		{
			m_owner->registerObject(new Enemy(m_owner, getPos()));
		}
	}
}

void EnemySpawner::draw() const
{
	TextureAsset(U"SpawnerIcon").drawAt(getPos(), Palette::Yellow);
}
