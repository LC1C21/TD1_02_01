#include <Novice.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Player.h"
#include "Boss.h"
#include "MinionManager.h"
#include "Minion.h"
#include "Lezer.h"

const char kWindowTitle[] = "1247_PPPPPPPP";

struct WindowsSize
{
	int x;   
	int y;  
};

WindowsSize windowsSize = { 1440, 900 };

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle,windowsSize.x,windowsSize.y);

	// 乱数を初期化する
	srand((unsigned int)time(NULL));

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	// プレイヤーの作成
	Player player;
	// ボスの作成
	Boss boss;

	// 雑魚敵管理クラスの作成
	MinionManager minionManager;
	minionManager.Initialize();

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0)
	{
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		player.Update(keys, preKeys);

		// Jキーを押した瞬間にボスへ10ダメージ(テスト用)
		if (keys[DIK_J] && !preKeys[DIK_J])
		{
			boss.TakeDamage(10);
		}

		// Pキーを押した瞬間にRush攻撃を開始
		if (keys[DIK_P] && !preKeys[DIK_P])
		{
			boss.StartAttack(ATTACK_RUSH);
		}

		// Oキーを押した瞬間に弾幕攻撃を開始する
		if (preKeys[DIK_O] == 0 && keys[DIK_O] != 0)
		{
			boss.StartAttack(ATTACK_BULLET);
		}

		// Iキーを押した瞬間に衝撃波攻撃を開始する
		if (preKeys[DIK_I] == 0 && keys[DIK_I] != 0)
		{
			boss.StartAttack(ATTACK_WAVE);
		}

		// Uキーを押した瞬間に雑魚敵召喚攻撃を開始
		if (preKeys[DIK_U] == 0 && keys[DIK_U] != 0)
		{
			minionManager.Start();
		}
		

		// Yキーを押した瞬間にレーザー攻撃を開始
		if (preKeys[DIK_Y] == 0 && keys[DIK_Y] != 0)
		{
			boss.StartAttack(ATTACK_LASER);
		}

		// ボスの更新
		// プレイヤーの座標をボスに渡す
		boss.Update(player.GetX(), player.GetY());

		// 雑魚敵の更新
		minionManager.Update(player);
		
		// Tキーを押した瞬間に幻影攻撃を開始
		if (preKeys[DIK_T] == 0 && keys[DIK_T] != 0)
		{
			boss.StartIllusionDebug();
		}

		// デバッグ表示
		Novice::ScreenPrintf(10, 10, "Boss State: %d", boss.GetState());
		Novice::ScreenPrintf(10, 30, "Boss X: %.2f", boss.GetX());
		Novice::ScreenPrintf(10, 50, "Boss Y: %.2f", boss.GetY());

		// 幻影攻撃の状態
		Novice::ScreenPrintf(10, 70,"Illusion Active: %d",boss.IsIllusionActive());

		// 4体の座標
		for (int i = 0; i < 4; i++)
		{
			Novice::ScreenPrintf(
				10,
				100 + i * 20,
				"Illusion %d: X %.1f Y %.1f",
				i,
				boss.GetIllusionX(i),
				boss.GetIllusionY(i)
			);
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 背景の描画
		Novice::DrawBox(0, 0, 1440, 900, 0.0f, BLACK, kFillModeSolid);

		// プレイヤーの描画
		player.Draw();

		// ボスの描画
		boss.Draw();

		// 雑魚敵と弾丸の描画
		minionManager.Draw();

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0)
		{
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
