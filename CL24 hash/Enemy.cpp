#include "stdafx.h"
#include "Enemy.h"
#include "GameWorld.h"
#include "item.h"
#include "Player.h"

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
		auto players = m_owner->getObjectsByTag(U"Player");
		if (!players.isEmpty())
		{
			// Player* にキャストして関数を呼ぶ
			if (auto* player = dynamic_cast<Player*>(players[0]))
			{
				player->addScore(10);
			}
		}

		// ドロップするアイテムの候補リスト
		const Array<ItemType> dropCandidates = {
			ItemType::Score,
			ItemType::Potion,
			ItemType::Mushroom

		};
		// リストからランダムに1つ選ぶ (Siv3Dの choice() 機能)
		ItemType dropType = dropCandidates.choice();

		// アイテムを生成（自分の位置に）
		m_owner->registerObject(new Item(m_owner, getPos(), dropType));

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

	// 自分の当たり判定とプレイヤーの当たり判定が重なっているか
	if (getCollision().intersects(target->getCollision()))
	{
		// プレイヤーに10ダメージを与える
		// (プレイヤー側で無敵時間の判定を行うので、毎フレーム呼んでも大丈夫)
		target->damage(10);
	}

}

void Enemy::draw() const
{
	// ダメージを受けている場合などで色を変えるとわかりやすい
	TextureAsset(U"EnemyIcon").drawAt(getPos(), Palette::Red);
}
