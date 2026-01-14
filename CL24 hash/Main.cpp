#include "stdafx.h"
#include "GameWorld.h"
#include "Player.h"
#include "EnemySpawner.h"
#include "Item.h"

void Main()
{
	// ウィンドウ設定
	Window::Resize(1600, 900);
	Window::SetTitle(U"Action Game Prototype");

	// 背景色
	Scene::SetBackground(ColorF(0.2, 0.2, 0.7));

	// UI用のフォントを登録
	FontAsset::Register(U"DefaultFont", 16, Typeface::Bold);

	// ゲームワールドの生成
	GameWorld world;

	// 初期オブジェクト配置
	world.registerObject(new Player(&world, Scene::Center()));

	world.registerObject(new EnemySpawner(&world, Scene::Size() * Vec2 { 0.8f, 0.2f }));
	world.registerObject(new EnemySpawner(&world, Scene::Size() * Vec2 { 0.6f, 0.2f }));
	world.registerObject(new EnemySpawner(&world, Scene::Size() * Vec2 { 0.4f, 0.2f }));
	world.registerObject(new EnemySpawner(&world, Scene::Size() * Vec2 { 0.2f, 0.2f }));
	// テスト用アイテム
	world.registerObject(new Item(&world, Vec2(200, 100), ItemType::Heal));
	world.registerObject(new Item(&world, Vec2(300, 150), ItemType::Heal));
	// スコアアイテム
	world.registerObject(new Item(&world, Vec2(400, 200), ItemType::Score));
	while (System::Update())
	{
		world.update();
		world.draw();
	}
}
