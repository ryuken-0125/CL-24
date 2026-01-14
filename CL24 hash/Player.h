/*
#pragma once
#include "GameObject.h"

class Player : public GameObject
{
private:
	static constexpr double MOVE_SPEED = 300.0;
	int m_hp = 100;

	enum class State { Normal, Attack };
	State m_state = State::Normal;

	Stopwatch m_attackDelay; // 攻撃後の硬直時間

public:
	Player(GameWorld* owner, const Vec2& pos);

	void update() override;
	void draw() const override;
	void damage(int val) override;

private:
	void performAttack();
};
*/

#pragma once
#include "GameObject.h"
#include "Item.h" // ItemTypeを使うため
#include <array>

// インベントリの1スロットを表す構造体
struct InventorySlot
{
	ItemType type = ItemType::None;
	int count = 0;
}; 

class Player : public GameObject
{
private:
	static constexpr double MOVE_SPEED = 300.0;
	int m_hp = 100;
	int m_maxHp = 100;

	int m_score = 0;

	enum class State { Normal, Attack, RetryWait };
	State m_state = State::Normal;

	Stopwatch m_attackDelay;

	// --- 巨大化関連 ---
	Stopwatch m_giantTimer; // 巨大化の持続時間管理

	// --- ダメージ無敵時間関連  ---
	Stopwatch m_invincibleTimer;

	// --- インベントリ関連 ---
	static constexpr int INVENTORY_SIZE = 9;
	std::array<InventorySlot, INVENTORY_SIZE> m_inventory;
	int m_selectedSlotIndex = 0; // 現在選択されているスロット(0-8)

public:
	Player(GameWorld* owner, const Vec2& pos);

	void update() override;
	void draw() const override;
	void damage(int val) override;
	void heal(int val);

	void addScore(int val);

	bool addItem(ItemType type);

private:
	void performAttack();

	// インベントリ関連の入力処理
	void updateInventoryInput();
	// 選択中のアイテムを使用する
	void useSelectedItem();
	// インベントリUIの描画
	void drawInventoryUI() const;

	void drawRetryMenu() const;

	// 巨大化状態かどうか
	bool isGiant() const { return m_giantTimer.isRunning(); }
};
