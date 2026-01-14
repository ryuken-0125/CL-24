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

	// --- アイテム配置テスト ---
		// キノコ（巨大化）
	world.registerObject(new Item(&world, Vec2(200, 200), ItemType::Mushroom));
	world.registerObject(new Item(&world, Vec2(250, 100), ItemType::Mushroom));

	// 瓶（回復）
	world.registerObject(new Item(&world, Vec2(400, 200), ItemType::Potion));
	world.registerObject(new Item(&world, Vec2(450, 100), ItemType::Potion));

	// スコア
	world.registerObject(new Item(&world, Vec2(600, 200), ItemType::Score));	while (System::Update())


	while (System::Update())
	{
		world.update();
		world.draw();
	}
}
