#include "stdafx.h"
#include "Attack.h"
#include "GameWorld.h"
#include "Enemy.h" // Enemyタグ判定用

Attack::Attack(GameWorld* owner, const Vec2& pos)
	: GameObject(owner, U"Attack")
{
	setPos(pos);

	setCollisionRadius(40.0); // 攻撃範囲
	m_activeTime.start();

	if (!TextureAsset::IsRegistered(U"EffectAttack"))
	{
		TextureAsset::Register(U"EffectAttack", 0xF04E5_icon, 64);
	}
}

void Attack::update()
{
	// 出現した瞬間(あるいは持続中)に敵にダメージ
	// ここでは毎フレーム判定するが、多段ヒットを防ぎたい場合は工夫が必要

	// 自分の攻撃範囲(Collision)と重なっている Enemy を取得
	auto enemies = m_owner->getObjectsIsOverlapping(getCollision(), U"Enemy");

	for (auto* enemy : enemies)
	{
		enemy->damage(100);
	}

	// 0.2秒後に消滅
	if (m_activeTime.sF() >= 0.2)
	{
		destroy();
	}
}

void Attack::draw() const
{
	TextureAsset(U"EffectAttack").drawAt(getPos(), Palette::Blue);
}
