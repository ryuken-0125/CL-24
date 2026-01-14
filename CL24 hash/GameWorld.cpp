/*
#include "stdafx.h"
#include "GameWorld.h"
#include "GameObject.h"

GameWorld::~GameWorld()
{
	// 残っているオブジェクトを全て削除
	for (auto* obj : m_objects)
	{
		delete obj;
	}
	m_objects.clear();
}

void GameWorld::registerObject(GameObject* object)
{
	m_objects << object; // push_back と同じ
}

void GameWorld::update()
{
	// 1. 各オブジェクトの更新
	for (auto* obj : m_objects)
	{
		obj->update();
	}

	// 2. 死亡したオブジェクトの削除とメモリ解放
	m_objects.remove_if([](GameObject* obj) {
		if (obj->isDead())
		{
			delete obj;
			return true;
		}
		return false;
	});
}

void GameWorld::draw() const
{
	for (const auto* obj : m_objects)
	{
		obj->draw();
	}
}

Array<GameObject*> GameWorld::getObjectsByTag(const String& tag) const
{
	Array<GameObject*> results;
	for (auto* obj : m_objects)
	{
		if (obj->getTag() == tag)
		{
			results << obj;
		}
	}
	return results;
}

Array<GameObject*> GameWorld::getObjectsIsOverlapping(const Circle& area, const String& targetTag) const
{
	Array<GameObject*> results;
	for (auto* obj : m_objects)
	{
		// タグ指定があればチェック
		if (targetTag && obj->getTag() != targetTag)
		{
			continue;
		}

		// 自身の当たり判定と交差しているか
		if (obj->getCollision().intersects(area))
		{
			results << obj;
		}
	}
	return results;
}
*/
#include "stdafx.h"
#include "GameWorld.h"
#include "GameObject.h"

GameWorld::~GameWorld()
{
	// 残っているオブジェクトを全て削除
	for (auto* obj : m_objects)
	{
		delete obj;
	}
	m_objects.clear();

	// 待機中のものもあれば削除
	for (auto* obj : m_pendingObjects)
	{
		delete obj;
	}
	m_pendingObjects.clear();
}

void GameWorld::registerObject(GameObject* object)
{
	// 直接 m_objects に入れず、一旦待機リストに入れる
	// これにより、updateループ中の追加によるクラッシュを防ぐ
	m_pendingObjects << object;
}

void GameWorld::update()
{
	// 1. 待機リストにある新しいオブジェクトをメインリストへ移動
	if (not m_pendingObjects.isEmpty())
	{
		m_objects.append(m_pendingObjects);
		m_pendingObjects.clear();
	}

	// 2. 各オブジェクトの更新
	for (auto* obj : m_objects)
	{
		obj->update();
	}

	// 3. 死亡したオブジェクトの削除とメモリ解放
	m_objects.remove_if([](GameObject* obj) {
		if (obj->isDead())
		{
			delete obj;
			return true;
		}
		return false;
	});
}

void GameWorld::draw() const
{
	for (const auto* obj : m_objects)
	{
		obj->draw();
	}
}

Array<GameObject*> GameWorld::getObjectsByTag(const String& tag) const
{
	Array<GameObject*> results;
	for (auto* obj : m_objects)
	{
		if (obj->getTag() == tag)
		{
			results << obj;
		}
	}
	return results;
}

Array<GameObject*> GameWorld::getObjectsIsOverlapping(const Circle& area, const String& targetTag) const
{
	Array<GameObject*> results;
	for (auto* obj : m_objects)
	{
		// タグ指定があればチェック
		if (targetTag && obj->getTag() != targetTag)
		{
			continue;
		}

		// 自身の当たり判定と交差しているか
		if (obj->getCollision().intersects(area))
		{
			results << obj;
		}
	}
	return results;
}
