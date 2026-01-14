/*
#include "stdafx.h"
#include "Item.h"
#include "GameWorld.h"

Item::Item(GameWorld* owner, const Vec2& pos, ItemType type)
	: GameObject(owner, U"Item")
	, m_type(type)
{
	setPos(pos);
	setCollisionRadius(15.0);
}

void Item::update()
{
	// 下方向に移動
	Vec2 nextPos = getPos();
	nextPos.y += m_fallSpeed * Scene::DeltaTime();
	setPos(nextPos);

	// 画面外に出たら消える
	if (nextPos.y > Scene::Size().y + 50)
	{
		destroy();
	}

	// プレイヤーとの接触判定
	auto players = m_owner->getObjectsIsOverlapping(getCollision(), U"Player");
	for (auto* player : players)
	{
		// 取得処理 (今回はログのみ)
		if (m_type == ItemType::Heal) Print << U"Healed!";
		if (m_type == ItemType::Score) Print << U"Score Up!";

		// 自分を消す
		destroy();
		break; // 1人に取られたら終了
	}
}

void Item::draw() const
{
	if (m_type == ItemType::Score)
	{
		getCollision().draw(Palette::Yellow);
	}
	else if (m_type == ItemType::Heal)
	{
		getCollision().draw(Palette::Lawngreen);
	}
}

/////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Item.h"
#include "GameWorld.h"
#include "Player.h" // Playerの機能を使うためインクルード

Item::Item(GameWorld* owner, const Vec2& pos, ItemType type)
	: GameObject(owner, U"Item")
	, m_type(type)
{
	setPos(pos);
	setCollisionRadius(15.0);

	// アイテムアイコンの登録（Heal用）
	if (!TextureAsset::IsRegistered(U"ItemHeal"))
	{
		TextureAsset::Register(U"ItemHeal", 0xF0243_icon, 64); // フラスコのアイコン
	}
}

bool Item::isStockable() const
{
	// Healはストック可能とする
	return m_type == ItemType::Heal;
}

void Item::update()
{
	// 下方向に移動
	Vec2 nextPos = getPos();
	nextPos.y += m_fallSpeed * Scene::DeltaTime();
	setPos(nextPos);

	// 画面外に出たら消える
	if (nextPos.y > Scene::Size().y + 50)
	{
		destroy();
	}

	// プレイヤーとの接触判定
	auto players = m_owner->getObjectsIsOverlapping(getCollision(), U"Player");
	for (auto* obj : players)
	{
		// 安全にPlayerクラスにキャスト
		Player* player = dynamic_cast<Player*>(obj);
		if (!player) continue;

		if (isStockable())
		{
			// ストック可能なアイテムの場合、インベントリへの追加を試みる
			if (player->addItem(m_type))
			{
				Print << U"Item Stocked!";
				destroy(); // 追加できたら自身を消す
			}
			// インベントリがいっぱいなら拾えない（何もしない）
		}
		else
		{
			// 即時効果アイテムの場合
			if (m_type == ItemType::Score)
			{
				Print << U"Score Up!";
				// ここにスコア加算処理などを書く
			}
			destroy();
		}

		break; // 1人に接触したら終了
	}
}

void Item::draw() const
{
	if (m_type == ItemType::Score)
	{
		getCollision().draw(Palette::Yellow);
	}
	else if (m_type == ItemType::Heal)
	{
		// アイテム状態の描画
		TextureAsset(U"ItemHeal").resized(30).drawAt(getPos());
	}
}
*/

#include "stdafx.h"
#include "Item.h"
#include "GameWorld.h"
#include "Player.h"

Item::Item(GameWorld* owner, const Vec2& pos, ItemType type)
	: GameObject(owner, U"Item")
	, m_type(type)
{
	setPos(pos);
	setCollisionRadius(15.0);

	// --- アイテムアイコンの登録 ---
	// 瓶（ポーション）: フラスコアイコン
	if (!TextureAsset::IsRegistered(U"ItemPotion"))
	{
		TextureAsset::Register(U"ItemPotion", 0xF0243_icon, 64);
	}
	// キノコ: キノコアイコン（なければ円で代用される）
	if (!TextureAsset::IsRegistered(U"ItemMushroom"))
	{
		// 0xF12F8 はMaterial Design Iconsのキノコ
		TextureAsset::Register(U"ItemMushroom", 0xF12F8_icon, 64);
	}
}

bool Item::isStockable() const
{
	// ポーションとキノコはストック可能
	return (m_type == ItemType::Potion) || (m_type == ItemType::Mushroom);
}

void Item::update()
{
	// 落下処理
	Vec2 nextPos = getPos();
	nextPos.y += m_fallSpeed * Scene::DeltaTime();
	setPos(nextPos);

	if (nextPos.y > Scene::Size().y + 50)
	{
		destroy();
	}

	// プレイヤーとの接触
	auto players = m_owner->getObjectsIsOverlapping(getCollision(), U"Player");
	for (auto* obj : players)
	{
		Player* player = dynamic_cast<Player*>(obj);
		if (!player) continue;

		if (isStockable())
		{
			// インベントリに追加
			if (player->addItem(m_type))
			{
				Print << U"Item Stocked!";
				destroy();
			}
		}
		else
		{
			// 即時アイテム
			if (m_type == ItemType::Score)
			{
				player->addScore(100);
				Print << U"Score Up! +100";
			}
			destroy();
		}
		break;
	}
}

void Item::draw() const
{
	if (m_type == ItemType::Score)
	{
		getCollision().draw(Palette::Yellow);
	}
	else if (m_type == ItemType::Potion)
	{
		// 瓶（ポーション）描画
		TextureAsset(U"ItemPotion").resized(30).drawAt(getPos(), Palette::Lime);
	}
	else if (m_type == ItemType::Mushroom)
	{
		// キノコ描画
		TextureAsset(U"ItemMushroom").resized(30).drawAt(getPos(), Palette::Red);
	}
}
