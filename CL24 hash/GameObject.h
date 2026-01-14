#pragma once
#include "stdafx.h"

// 前方宣言 (相互参照を避けるため)
class GameWorld;

class GameObject
{
protected:
	GameWorld* m_owner = nullptr;
	Vec2 m_pos = { 0, 0 };
	String m_tag;
	bool m_isDead = false;
	double m_collisionRadius = 0.0; // 当たり判定の半径

public:
	// コンストラクタ
	GameObject(GameWorld* owner, const String& tag);

	// 仮想デストラクタ (継承先で正しくメモリ解放するために必須)
	virtual ~GameObject() = default;

	// 基本機能
	virtual void update() = 0;
	virtual void draw() const = 0;

	// ダメージ処理 (必要なクラスだけオーバーライドする)
	virtual void damage(int val) {}

	// ゲッター・セッター
	const String& getTag() const;
	const Vec2& getPos() const;
	void setPos(const Vec2& pos);

	// 削除フラグ関連
	void destroy();
	bool isDead() const;

	// 当たり判定 (Siv3DのCircleクラスを返す)
	Circle getCollision() const;
	void setCollisionRadius(double r);
};
