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
	if (!TextureAsset::IsRegistered(U"ItemPotion")) TextureAsset::Register(U"ItemPotion", 0xF0243_icon, 64);
	if (!TextureAsset::IsRegistered(U"ItemMushroom")) TextureAsset::Register(U"ItemMushroom", 0xF12F8_icon, 64);

}

void Player::addScore(int val)
{
	m_score += val;
}

void Player::damage(int val)
{

	// リトライ待ち状態ならダメージを受けない
	if (m_state == State::RetryWait) return;

	// 無敵時間中はダメージを受けない (1.0秒間)
	if (m_invincibleTimer.isRunning() && m_invincibleTimer.sF() < 1.0)
	{
		return;
	}

	m_hp -= val;
	m_invincibleTimer.restart(); // 無敵タイマースタート

	Print << U"Ouch! HP:" << m_hp; // デバッグ表示

	if (m_hp <= 0)
	{
		m_hp = 0;
		// ★追加: スコアが5000以上ならリトライ選択へ★
		if (m_score >= 5000)
		{
			m_state = State::RetryWait;
			Print << U"Retry Chance!";
		}
		else
		{
			Print << U"Game Over";
			destroy();
		}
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
	if (m_state == State::RetryWait)
	{
		// Yキーでリトライ
		if (KeyY.down())
		{
			m_score -= 5000;	// 5000ポイント消費
			m_hp = m_maxHp;		// HP全快
			m_state = State::Normal;
			Print << U"Retried!";
		}
		// Nキーで諦める
		else if (KeyN.down())
		{
			Print << U"Game Over";
			destroy();
		}
		return; // リトライ待ち中は他の操作を受け付けない
	}


	// --- 巨大化管理 ---
	if (m_giantTimer.isRunning())
	{
		// 巨大化中は当たり判定を大きくする (通常20 -> 巨大40)
		setCollisionRadius(40.0);

		// 10秒経過したら巨大化終了
		if (m_giantTimer.sF() >= 10.0)
		{
			m_giantTimer.reset();
			setCollisionRadius(20.0); // サイズを戻す
			Print << U"Return to Normal size";
		}
	}
	else
	{
		setCollisionRadius(20.0);
	}

	// --- 移動処理 ---
	Vec2 dir{ 0, 0 };
	if (KeyW.pressed()) dir.y -= 1;
	if (KeyA.pressed()) dir.x -= 1;
	if (KeyS.pressed()) dir.y += 1;
	if (KeyD.pressed()) dir.x += 1;

	if (!dir.isZero() && m_state == State::Normal)
	{
		// 巨大化しても移動速度はそのまま（変えたければここで倍率をかける）
		const Vec2 move = dir.normalized() * MOVE_SPEED * Scene::DeltaTime();
		setPos(getPos() + move);
	}

	if (m_giantTimer.isRunning())
	{
		const Vec2 move = dir.normalized() * MOVE_SPEED *1.25* Scene::DeltaTime();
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

	double offsetX = isGiant() ? 100.0 : 50.0;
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
	if (slot.type == ItemType::None || slot.count <= 0) return;

	// --- アイテム効果の発動 ---
	if (slot.type == ItemType::Potion)
	{
		// 瓶（回復）
		heal(30);
	}
	else if (slot.type == ItemType::Mushroom)
	{
		// キノコ（巨大化）
		m_giantTimer.restart(); // タイマースタート
		Print << U"Giant Mode!";
	}

	slot.count--;
	if (slot.count <= 0)
	{
		slot.type = ItemType::None;
	}
}

void Player::draw() const
{
	// ★追加: スコア表示 (画面右上)★
	FontAsset(U"DefaultFont")(U"Score: ", m_score)
		.draw(Arg::topRight = Scene::Rect().tr().movedBy(-20, 20), Palette::White);

	// ★追加: リトライメニュー表示★
	if (m_state == State::RetryWait)
	{
		drawRetryMenu();
		// リトライ待ち中もプレイヤーは描画したいので続行
	}

	// 巨大化中は表示倍率を2倍にする
	double scale = isGiant() ? 2.0 : 1.0;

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
	RectF{ getPos().x - 20 * scale, getPos().y - 40 * scale, 40 * scale * hpRatio, 6 * scale }
	.draw(Palette::Green);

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
		slotRect.draw(Palette::Gray).drawFrame(2, Palette::Black);

		if (i == m_selectedSlotIndex) slotRect.drawFrame(4, Palette::Orange);

		const auto& slot = m_inventory[i];
		if (slot.type != ItemType::None && slot.count > 0)
		{
			// アイテムごとのアイコン描画
			if (slot.type == ItemType::Potion)
			{
				TextureAsset(U"ItemPotion").resized(slotSize - 8).drawAt(slotRect.center(), Palette::Lime);
			}
			else if (slot.type == ItemType::Mushroom)
			{
				TextureAsset(U"ItemMushroom").resized(slotSize - 8).drawAt(slotRect.center(), Palette::Red);
			}

			FontAsset(U"DefaultFont")(slot.count).drawAt(slotRect.br() - Vec2{ 10, 10 }, Palette::White);
		}
	}
}

void Player::drawRetryMenu() const
{
	// 画面全体を少し暗くする
	Scene::Rect().draw(ColorF(0, 0, 0, 0.5));

	// 中央にメッセージウィンドウ
	RectF window{ Arg::center = Scene::Center(), 600, 300 };
	window.draw(Palette::Black).drawFrame(4, Palette::White);

	FontAsset(U"DefaultFont")(U"YOU DIED").drawAt(40, window.center().movedBy(0, -80), Palette::Red);

	FontAsset(U"DefaultFont")(U"Retry? (Cost 5000 Score)")
		.drawAt(24, window.center(), Palette::White);

	FontAsset(U"DefaultFont")(U"[Y] Yes  /  [N] No")
		.drawAt(24, window.center().movedBy(0, 60), Palette::Yellow);

	FontAsset(U"DefaultFont")(U"Current Score: ", m_score)
		.drawAt(20, window.center().movedBy(0, 100), Palette::Lightgray);
}
