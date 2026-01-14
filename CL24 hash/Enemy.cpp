#include "stdafx.h"
#include "Enemy.h"
#include "GameWorld.h"

Enemy::Enemy(GameWorld* owner, const Vec2& pos)
	: GameObject(owner, U"Enemy")
{
	setPos(pos);
	setCollisionRadius(20.0);

	if (!TextureAsset::IsRegistered(U"EnemyIcon"))
	{
		TextureAsset::Register(U"EnemyIcon", 0xF11EA_icon, 64);
	}
}

void Enemy::damage(int val)
{
	m_hp -= val;
	// エフェクトなどはここで発生させると良い
}

void Enemy::update()
{
	if (m_hp <= 0)
	{
		destroy();
		return;
	}

	// プレイヤーを探して追いかける
	auto players = m_owner->getObjectsByTag(U"Player");
	if (players.isEmpty()) return;

	// 一番最初に見つかったプレイヤーをターゲットにする
	GameObject* target = players[0];
	Vec2 toPlayer = target->getPos() - getPos();

	if (!toPlayer.isZero())
	{
		// プレイヤーに向かって移動
		setPos(getPos() + toPlayer.normalized() * MOVE_SPEED * Scene::DeltaTime());
	}
}

void Enemy::draw() const
{
	// ダメージを受けている場合などで色を変えるとわかりやすい
	TextureAsset(U"EnemyIcon").drawAt(getPos(), Palette::Red);
}
