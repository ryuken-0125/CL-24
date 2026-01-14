/*
#pragma once
#include "GameObject.h"

enum class ItemType
{
	Score,
	Heal
};

class Item : public GameObject
{
private:
	ItemType m_type;
	double m_fallSpeed = 150.0;

public:
	Item(GameWorld* owner, const Vec2& pos, ItemType type);

	void update() override;
	void draw() const override;
};

//////////////////////////////////////////////////////////////////////////////

#pragma once
#include "GameObject.h"

// アイテムの種類
enum class ItemType
{
	None,	// アイテムなし
	Score,	// スコア（即時取得）
	Heal	// 回復薬（ストック可能）
};

class Item : public GameObject
{
private:
	ItemType m_type;
	double m_fallSpeed = 150.0;

public:
	Item(GameWorld* owner, const Vec2& pos, ItemType type);

	void update() override;
	void draw() const override;

	// アイテムの種類を取得するゲッター
	ItemType getType() const { return m_type; }

	// ストック可能なアイテムかどうかを判定
	bool isStockable() const;
};	
*/

#pragma once
#include "GameObject.h"

// アイテムの種類
enum class ItemType
{
	None,		// なし
	Score,		// スコア（即時）
	Potion,		// 回復薬（瓶状・ストック可） ※旧Heal
	Mushroom	// キノコ（巨大化・ストック可）
};

class Item : public GameObject
{
private:
	ItemType m_type;
	double m_fallSpeed = 50.0;

public:
	Item(GameWorld* owner, const Vec2& pos, ItemType type);

	void update() override;
	void draw() const override;

	ItemType getType() const { return m_type; }

	// ストック可能なアイテムかどうか
	bool isStockable() const;
};
