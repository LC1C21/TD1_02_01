
#include <Novice.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "Player.h"
#include "Boss.h"
#include "MinionManager.h"
#include "Minion.h"
#include "Lezer.h"

#include "PlayerHp.h"
#include "Energy.h"
#include "Barrier.h"
#include "PlayerBullet.h"

#include "GameTitle.h"
#include "GameClear.h"
#include "GameOver.h"

const char kWindowTitle[] = "1247_残力の反攻プロトコル";

// ゲームシーン
enum GameScene
{
    SCENE_TITLE,
    SCENE_GAME_PLAY,
    SCENE_GAME_CLEAR,
    SCENE_GAME_OVER
};

// ウィンドウサイズ
struct WindowsSize
{
    int x;
    int y;
};

WindowsSize windowsSize = { 1920, 1080 };

// Windowsアプリでのエントリーポイント
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
    // ライブラリの初期化
    Novice::Initialize(kWindowTitle, windowsSize.x, windowsSize.y);

    // 乱数を初期化
    srand(static_cast<unsigned int>(time(NULL)));

    // キー入力結果を受け取る箱
    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    // 現在のシーン
    int currentScene = SCENE_TITLE;

    // ゲーム終了フラグ
    bool isGameEnd = false;

    // プレイヤーの作成
    Player player;

    // プレイヤーHPの作成
    PlayerHp playerHp;

    // ボスの作成
    Boss boss;

    // 雑魚敵管理クラスの作成
    MinionManager minionManager;
    minionManager.Initialize();

    // エネルギーの作成
    Energy energy;

    // バリアの作成
    Barrier barrier;

    // プレイヤー弾の作成
    PlayerBullet bullet;

    // ゲームタイトルの作成
    GameTitle gameTitle;

    // ゲームクリアの作成
    GameClear gameClear;

    // ゲームオーバーの作成
    GameOver gameOver;

    // メインループ
    while (Novice::ProcessMessage() == 0 && !isGameEnd)
    {
        // フレームの開始
        Novice::BeginFrame();

        // キー入力を受け取る
        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        //==============================
        // 更新処理
        //==============================

        switch (currentScene)
        {
        case SCENE_TITLE:

            // SPACEキーで点滅開始
            if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
            {
                gameTitle.StartBlink();
            }

            // タイトルの更新
            gameTitle.Update();

            // 点滅終了後にゲーム開始
            if (gameTitle.IsFinished())
            {
                currentScene = SCENE_GAME_PLAY;
            }

            break;

        case SCENE_GAME_PLAY:

            // プレイヤーの更新
            player.Update(keys, preKeys);

            // バリアの更新
            barrier.Update(player.GetCenterPosition());

            // エネルギーの更新
            energy.Update();

            // 右クリックで攻撃タイプ変更
            if (Novice::IsTriggerMouse(1))
            {
                bullet.ChangeType();
            }

            // 左クリック長押しで連続攻撃
            if (Novice::IsPressMouse(0) &&
                energy.CanUse(bullet.GetEnergyCost()))
            {
                if (bullet.Fire(
                    barrier.GetPosition(),
                    barrier.GetDirection()))
                {
                    energy.Consume(bullet.GetEnergyCost());
                }
            }

            // プレイヤー弾の更新
            bullet.PlayerBulletUpdate();

            // Jキー：ボスに10ダメージ（テスト用）
            if (keys[DIK_J] && !preKeys[DIK_J])
            {
                boss.TakeDamage(10);
            }

            // Pキー：Rush攻撃
            if (keys[DIK_P] && !preKeys[DIK_P])
            {
                boss.StartAttack(ATTACK_RUSH);
            }

            // Oキー：弾幕攻撃
            if (keys[DIK_O] && !preKeys[DIK_O])
            {
                boss.StartAttack(ATTACK_BULLET);
            }

            // Iキー：衝撃波攻撃
            if (keys[DIK_I] && !preKeys[DIK_I])
            {
                boss.StartAttack(ATTACK_WAVE);
            }

            // Uキー：雑魚敵召喚
            if (keys[DIK_U] && !preKeys[DIK_U])
            {
                minionManager.Start();
            }

            // Yキー：レーザー攻撃
            if (keys[DIK_Y] && !preKeys[DIK_Y])
            {
                boss.StartAttack(ATTACK_LASER);
            }

            // Tキー：幻影攻撃
            if (keys[DIK_T] && !preKeys[DIK_T])
            {
                boss.StartIllusionDebug();
            }

            // ボスの更新
            boss.Update(player.GetX(), player.GetY());

            // 雑魚敵の更新
            minionManager.Update(player);

            // プレイヤーHPの更新
            playerHp.Update(keys, preKeys);

            // ゲームオーバー判定
            if (playerHp.IsDead())
            {
                gameOver.Reset();
                currentScene = SCENE_GAME_OVER;
            }

            // ゲームクリア判定
            /*
            else if (boss.IsDead())
            {
                gameClear.Reset();
                currentScene = SCENE_GAME_CLEAR;
            }
            */

            //==============================
            // デバッグ表示
            //==============================

            Novice::ScreenPrintf(
                10, 10,
                "Boss State: %d",
                boss.GetState()
            );

            Novice::ScreenPrintf(
                10, 30,
                "Boss X: %.2f",
                boss.GetX()
            );

            Novice::ScreenPrintf(
                10, 50,
                "Boss Y: %.2f",
                boss.GetY()
            );

            Novice::ScreenPrintf(
                10, 70,
                "Illusion Active: %d",
                boss.IsIllusionActive()
            );

            // 4体の幻影の座標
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

            break;

        case SCENE_GAME_CLEAR:

            // ゲームクリア画面の更新
            gameClear.Update(keys, preKeys);

            // SPACEキーで選択肢を決定
            if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
            {
                switch (gameClear.GetSelectIndex())
                {
                case 0:

                    // タイトルに戻る
                    gameTitle.Reset();
                    gameClear.Reset();

                    currentScene = SCENE_TITLE;
                    break;

                case 1:

                    // もう一度プレイ
                    gameClear.Reset();

                    currentScene = SCENE_GAME_PLAY;
                    break;

                case 2:

                    // ゲーム終了
                    isGameEnd = true;
                    break;
                }
            }

            break;

        case SCENE_GAME_OVER:

            // ゲームオーバー画面の更新
            gameOver.Update(keys, preKeys);

            // SPACEキーで選択肢を決定
            if (keys[DIK_SPACE] && !preKeys[DIK_SPACE])
            {
                switch (gameOver.GetSelectIndex())
                {
                case 0:

                    // もう一度プレイ
                    gameOver.Reset();

                    currentScene = SCENE_GAME_PLAY;
                    break;

                case 1:

                    // タイトルに戻る
                    gameTitle.Reset();
                    gameOver.Reset();

                    currentScene = SCENE_TITLE;
                    break;

                case 2:

                    // ゲーム終了
                    isGameEnd = true;
                    break;
                }
            }

            break;
        }

        //==============================
        // 描画処理
        //==============================

        switch (currentScene)
        {
        case SCENE_TITLE:

            // タイトル画面
            gameTitle.Draw();

            break;

        case SCENE_GAME_PLAY:

            // 背景
            Novice::DrawBox(
                0, 0,
                windowsSize.x,
                windowsSize.y,
                0.0f,
                BLACK,
                kFillModeSolid
            );

            // エネルギーゲージ
            energy.Draw();

            // プレイヤー
            player.Draw();

            // バリア
            barrier.Draw();

            // プレイヤー弾
            bullet.PlayerBulletDraw();

            // ボス
            boss.Draw();

            // 雑魚敵と弾丸
            minionManager.Draw();

            // プレイヤーHP
            playerHp.Draw();

            break;

        case SCENE_GAME_CLEAR:

            // ゲームクリア画面
            gameClear.Draw();

            break;

        case SCENE_GAME_OVER:

            // ゲームオーバー画面
            gameOver.Draw();

            break;
        }

        // フレームの終了
        Novice::EndFrame();

        // ESCキーで終了
        if (preKeys[DIK_ESCAPE] == 0 &&
            keys[DIK_ESCAPE] != 0)
        {
            break;
        }
    }

    // ライブラリの終了
    Novice::Finalize();

    return 0;
}
