/*
#include "stdafx.h"
#include "Player.h"
#include "GameWorld.h"
#include "Attack.h" // 後で作る

Player::Player(GameWorld* owner, const Vec2& pos)
	: GameObject(owner, U"Player")
{
	setPos(pos);
	setCollisionRadius(20.0);

	// アセット登録 (本来はMain等で一括ロード推奨)
	if (!TextureAsset::IsRegistered(U"PlayerNormal"))
	{
		TextureAsset::Register(U"PlayerNormal", 0xF064B_icon, 128);
		TextureAsset::Register(U"PlayerAttack", 0xF17C4_icon, 128);
	}
}

void Player::damage(int val)
{
	m_hp -= val;
	if (m_hp <= 0)
	{
		// プレイヤー死亡時の処理 (今回はログを出すだけ)
		Print << U"Game Over";
		destroy();
	}
}

void Player::update()
{
	// --- 移動処理 ---
	Vec2 dir{ 0, 0 };
	if (KeyW.pressed()) dir.y -= 1;
	if (KeyA.pressed()) dir.x -= 1;
	if (KeyS.pressed()) dir.y += 1;
	if (KeyD.pressed()) dir.x += 1;

	// 移動入力があり、攻撃硬直中でなければ移動可能
	if (!dir.isZero() && m_state == State::Normal)
	{
		// 斜め移動でも速度を一定にする (normalized)
		// Scene::DeltaTime() を掛けてPC性能によらず一定速度にする
		const Vec2 move = dir.normalized() * MOVE_SPEED * Scene::DeltaTime();
		setPos(getPos() + move);
	}

	// --- 攻撃処理 ---
	if (KeySpace.down() && m_state == State::Normal)
	{
		performAttack();
	}

	// --- 状態復帰 ---
	if (m_state == State::Attack && m_attackDelay.sF() >= 0.3)
	{
		m_state = State::Normal;
	}
}

void Player::draw() const
{
	// 状態に応じて画像を変える
	if (m_state == State::Normal)
	{
		TextureAsset(U"PlayerNormal").drawAt(getPos());
	}
	else
	{
		TextureAsset(U"PlayerAttack").drawAt(getPos());
	}

	// HPバー簡易表示
	const double hpRatio = Max(0.0, (double)m_hp / 100.0);
	RectF{ getPos().x - 20, getPos().y - 40, 40 * hpRatio, 6 }.draw(Palette::Green);
}

void Player::performAttack()
{
	m_state = State::Attack;
	m_attackDelay.restart();

	// 攻撃オブジェクトを生成 (自分自身の位置に)
	m_owner->registerObject(new Attack(m_owner, getPos()));
}
*/
#include "stdafx.h"
#include "Player.h"
#include "GameWorld.h"
#include "Attack.h"
#include <Siv3D.hpp>

Player::Player(GameWorld* owner, const Vec2& pos)
	: GameObject(owner, U"Player")
{
	setPos(pos);
	setCollisionRadius(20.0);

	// アセット登録
	if (!TextureAsset::IsRegistered(U"PlayerNormal"))
	{
		TextureAsset::Register(U"PlayerNormal", 0xF064B_icon, 128);
		TextureAsset::Register(U"PlayerAttack", 0xF17C4_icon, 128);
	}
	// アイテムアイコン（Item.cppでも登録しているが念のため）
	if (!TextureAsset::IsRegistered(U"ItemHeal"))
	{
		TextureAsset::Register(U"ItemHeal", 0xF0243_icon, 64);
	}
}

void Player::damage(int val)
{
	m_hp -= val;
	if (m_hp <= 0)
	{
		m_hp = 0;
		Print << U"Game Over";
		destroy();
	}
}

void Player::heal(int val)
{
	m_hp += val;
	if (m_hp > m_maxHp) m_hp = m_maxHp;
	Print << U"Healed! HP:" << m_hp;
}

void Player::update()
{
	// --- 移動処理 ---
	Vec2 dir{ 0, 0 };
	if (KeyW.pressed()) dir.y -= 1;
	if (KeyA.pressed()) dir.x -= 1;
	if (KeyS.pressed()) dir.y += 1;
	if (KeyD.pressed()) dir.x += 1;

	if (!dir.isZero() && m_state == State::Normal)
	{
		const Vec2 move = dir.normalized() * MOVE_SPEED * Scene::DeltaTime();
		setPos(getPos() + move);
	}

	// --- 攻撃処理 ---
	if (KeySpace.down() && m_state == State::Normal)
	{
		performAttack();
	}

	// --- 状態復帰 ---
	if (m_state == State::Attack && m_attackDelay.sF() >= 0.3)
	{
		m_state = State::Normal;
	}

	// --- インベントリ操作 ---
	updateInventoryInput();
}

void Player::performAttack()
{
	m_state = State::Attack;
	m_attackDelay.restart();

	// ★攻撃位置の調整★
	// ここでオフセット（ずらし量）を設定します。
	// 例えば {50, 0} なら右に50ピクセルずれた位置に出ます。
	// 向きに合わせて変えたい場合は、Playerに向き変数を持たせて分岐させます。
	Vec2 attackOffset = { -50, -50 }; 
	// 攻撃オブジェクトを生成
	m_owner->registerObject(new Attack(m_owner, getPos() + attackOffset));
}

// --- インベントリ関連の実装 ---

bool Player::addItem(ItemType type)
{
	// 1. すでに同じアイテムを持っているスロットを探す（スタックする）
	for (auto& slot : m_inventory)
	{
		if (slot.type == type && slot.count < 64) // 最大スタック数64と仮定
		{
			slot.count++;
			return true;
		}
	}

	// 2. 空いているスロットを探す
	for (auto& slot : m_inventory)
	{
		if (slot.type == ItemType::None)
		{
			slot.type = type;
			slot.count = 1;
			return true;
		}
	}

	// 空きがない
	return false;
}

void Player::updateInventoryInput()
{
	// 数字キー1〜9でスロット選択
	for (int i = 0; i < INVENTORY_SIZE; ++i)
	{
		// Input クラスを使用します
		// 0x31 はキーボードの '1' のキーコードです
		if (Input(InputDeviceType::Keyboard, 0x31 + i).down())
		{
			m_selectedSlotIndex = i;
			break;
		}
	}

	// 'E'キーでアイテム使用
	if (KeyE.down())
	{
		useSelectedItem();
	}
}

void Player::useSelectedItem()
{
	auto& slot = m_inventory[m_selectedSlotIndex];

	// 空のスロットなら何もしない
	if (slot.type == ItemType::None || slot.count <= 0) return;

	// アイテムの効果を発動
	if (slot.type == ItemType::Heal)
	{
		heal(30); // 30回復
	}

	// 所持数を減らす
	slot.count--;
	if (slot.count <= 0)
	{
		// なくなったらアイテムタイプをNoneに戻す
		slot.type = ItemType::None;
	}
}

void Player::draw() const
{
	// キャラクタ描画
	if (m_state == State::Normal)
	{
		TextureAsset(U"PlayerNormal").drawAt(getPos());
	}
	else
	{
		TextureAsset(U"PlayerAttack").drawAt(getPos());
	}

	// HPバー簡易表示
	const double hpRatio = Max(0.0, (double)m_hp / m_maxHp);
	RectF{ getPos().x - 20, getPos().y - 40, 40 * hpRatio, 6 }.draw(Palette::Green);

	// インベントリUI描画
	drawInventoryUI();
}

void Player::drawInventoryUI() const
{
	// UIの定数
	const int slotSize = 40;
	const int padding = 4;
	const int totalWidth = (slotSize + padding) * INVENTORY_SIZE - padding;
	const Vec2 startPos = { (Scene::Width() - totalWidth) / 2, Scene::Height() - slotSize - 20 };

	for (int i = 0; i < INVENTORY_SIZE; ++i)
	{
		const RectF slotRect{ startPos.x + i * (slotSize + padding), startPos.y, slotSize, slotSize };

		// スロットの背景
		slotRect.draw(Palette::Gray);
		slotRect.drawFrame(2, Palette::Black);

		// 選択中のスロットを強調表示
		if (i == m_selectedSlotIndex)
		{
			slotRect.drawFrame(4, Palette::Orange);
		}

		const auto& slot = m_inventory[i];
		if (slot.type != ItemType::None && slot.count > 0)
		{
			// アイテムアイコン描画
			if (slot.type == ItemType::Heal)
			{
				TextureAsset(U"ItemHeal").resized(slotSize - 8).drawAt(slotRect.center());
			}

			// .br() を使用します
			FontAsset(U"DefaultFont")(slot.count).drawAt(slotRect.br() - Vec2{ 10, 10 }, Palette::White);
		}
	}
}
