#pragma once
#include "stdafx.h"

class GameObject;

class GameWorld
{
private:
	// オブジェクトのリスト (Siv3DのArrayを使用)
	Array<GameObject*> m_objects;
	// 追加待ちのオブジェクトリスト（バッファ）
	Array<GameObject*> m_pendingObjects;
public:
	GameWorld() = default;
	~GameWorld();

	// オブジェクトの登録
	void registerObject(GameObject* object);

	// 更新と描画
	void update();
	void draw() const;

	// 特定のタグを持つオブジェクトを取得
	Array<GameObject*> getObjectsByTag(const String& tag) const;

	// 指定した円と接触しているオブジェクトを取得
	Array<GameObject*> getObjectsIsOverlapping(const Circle& area, const String& targetTag = U"") const;
};
