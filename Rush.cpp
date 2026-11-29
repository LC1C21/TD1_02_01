
#include <Novice.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "Rush.h"


// -------------------------
// コンストラクタ・デストラクタ
// -------------------------

Rush::Rush()
{
	// 変数を初期状態にする
	Initialize();
}

Rush::~Rush()
{}


// -------------------------
// 初期化処理
// -------------------------

void Rush::Initialize()
{
	// 突進攻撃の状態を待機状態にする
	state = RUSH_WAIT;

	// タイマーを0にする
	timer = 0;

	// 各状態の継続時間を設定する
	waitDuration = 30;       // 待機時間：約0.5秒
	warningDuration = 120;   // 予告時間：約2秒
	dashDuration = 30;       // ※現在は突進終了判定に使用しない
	intervalDuration = 30;   // 攻撃後の待機時間：約0.5秒

	// 突進方向を初期化する
	directionX = 0.0f;
	directionY = 0.0f;

	// 画面内に一度入ったか
	hasEnteredScreen = false;

	// 狙うプレイヤーの座標を初期化する
	targetX = 0.0f;
	targetY = 0.0f;

	// 突進速度を設定する
	rushSpeed = 80.0f;

	// 突進回数を初期化する
	rushCount = 0;

	// 突進する回数を3回に設定する
	maxRushCount = 3;

	// 最初はまだ出現方向を使用していない
	previousSpawnSide = -1;


	// -------------------------
	// 予告線関連
	// -------------------------

	// 予告線の始点（ボスの座標）
	warningStartX = 0.0f;
	warningStartY = 0.0f;

	// 予告線の終点（プレイヤーの座標）
	warningEndX = 0.0f;
	warningEndY = 0.0f;


	// -------------------------
	// 予告線の点滅関連
	// -------------------------

	isWarningVisible = true; // 予告線を表示するかどうか
	warningBlinkTimer = 0;   // 予告線の点滅を管理するタイマー


	// -------------------------
	// 突進開始までの待機時間
	// -------------------------

	rushStartDelay = 15; // 予告線が消えてから突進するまでの時間（15フレーム＝約0.25秒）
}


// -------------------------
// 攻撃開始処理
// -------------------------

void Rush::Start()
{
	// 攻撃開始時は待機状態から始める
	state = RUSH_WAIT;

	// タイマーをリセットする
	timer = 0;

	// 突進回数をリセットする
	rushCount = 0;

	// 前回の出現方向をリセットする
	previousSpawnSide = -1;

	// 画面内に一度入ったか
	hasEnteredScreen = false;

	// 予告線を非表示にする
	isWarningVisible = false;

	// 点滅タイマーをリセットする
	warningBlinkTimer = 0;
}


// -------------------------
// 攻撃更新処理
// -------------------------

void Rush::Update(float& bossX, float& bossY, float playerX, float playerY)
{
	// 現在の状態が始まってからの経過時間を増やす
	timer++;

	// 現在の状態に応じて処理を切り替える
	switch (state)
	{

		// -------------------------
		// 待機状態
		// -------------------------
	case RUSH_WAIT:

		// 設定した待機時間が経過したら
		// 次の突進の準備をする
		if (timer >= waitDuration)
		{
			// ランダムな出現方向を決める
			int spawnSide = 0;

			// 直前と同じ方向にならないようにする
			do
			{
				spawnSide = rand() % 4;
			} while (spawnSide == previousSpawnSide);

			// 今回使用する方向を保存する
			previousSpawnSide = spawnSide;


			// -------------------------
			// ボスの出現位置を設定
			// -------------------------

			// 画面サイズは横1440、縦900
			// 画面の少し外側から出現させる

			switch (spawnSide)
			{
			case 0:
				// 上側から出現
				bossX = (float)(rand() % 1441);
				bossY = -200.0f;
				break;

			case 1:
				// 右側から出現
				bossX = 1640.0f;
				bossY = (float)(rand() % 901);
				break;

			case 2:
				// 下側から出現
				bossX = (float)(rand() % 1441);
				bossY = 1100.0f;
				break;

			case 3:
				// 左側から出現
				bossX = -200.0f;
				bossY = (float)(rand() % 901);
				break;
			}


			// -------------------------
			// 狙う位置と予告線の座標を確定
			// -------------------------

			// プレイヤーの現在位置を取得する
			// この座標は予告中に変更しない
			targetX = playerX;
			targetY = playerY;

			// ボスの出現位置を予告線の始点にする
			warningStartX = bossX;
			warningStartY = bossY;

			// 固定したプレイヤーの位置を予告線の終点にする
			warningEndX = targetX;
			warningEndY = targetY;

			// 予告線の点滅を初期化する
			warningBlinkTimer = 0;
			isWarningVisible = true;


			// 画面内に入ったかどうかをリセットする
			hasEnteredScreen = false;

			// タイマーをリセットする
			timer = 0;

			// 突進予告状態に変更する
			state = RUSH_WARNING;
		}
		break;


		// -------------------------
		// 突進予告状態
		// -------------------------
	case RUSH_WARNING:

		// -------------------------
		// 予告線の座標を更新
		// -------------------------

		// 予告線の始点はボスの現在位置にする
		warningStartX = bossX;
		warningStartY = bossY;

		// 予告線の終点は最初に確定した位置のままにする
		warningEndX = targetX;
		warningEndY = targetY;


		// -------------------------
		// 予告線の点滅処理
		// -------------------------

		// 点滅用タイマーを増やす
		warningBlinkTimer++;

		// 15フレームごとに表示・非表示を切り替える
		if (warningBlinkTimer >= 15)
		{
			warningBlinkTimer = 0;

			// 予告線の表示状態を反転させる
			isWarningVisible = !isWarningVisible;
		}


		// -------------------------
		// 予告時間終了
		// -------------------------

		// 2秒経過したら予告を終了する
		if (timer >= warningDuration)
		{
			// 予告線を消す
			isWarningVisible = false;

			// ボスから狙う位置までの横方向の距離
			float dx = targetX - bossX;

			// ボスから狙う位置までの縦方向の距離
			float dy = targetY - bossY;

			// 三平方の定理を使って距離を求める
			float length = sqrtf(dx * dx + dy * dy);

			// 距離が0より大きい場合だけ方向を計算する
			if (length > 0.0f)
			{
				// 横方向の移動割合
				directionX = dx / length;

				// 縦方向の移動割合
				directionY = dy / length;
			}

			// タイマーをリセットする
			timer = 0;

			// 予告線が消えた後の待機状態に変更する
			state = RUSH_START_DELAY;
		}

		break;


		// -------------------------
		// 突進開始までの待機状態
		// -------------------------
	case RUSH_START_DELAY:

		// 予告線が消えてから0.25秒待つ
		if (timer >= rushStartDelay)
		{
			// タイマーをリセットする
			timer = 0;

			// 突進状態に変更する
			state = RUSH_DASH;
		}

		break;


		// -------------------------
		// 突進状態
		// -------------------------
	case RUSH_DASH:

		// 決定した方向へボスを移動させる
		bossX += directionX * rushSpeed;
		bossY += directionY * rushSpeed;


		// -------------------------
		// 画面内に入ったか確認
		// -------------------------

		// ボスの座標が画面内にあるか判定する
		if (bossX >= 0.0f && bossX <= 1440.0f &&
			bossY >= 0.0f && bossY <= 900.0f)
		{
			// 一度でも画面内に入ったらtrueにする
			hasEnteredScreen = true;
		}


		// -------------------------
		// 画面外に出たか確認
		// -------------------------

		// 一度画面内に入った後、
		// 画面のかなり外側まで移動したら突進終了
		if (hasEnteredScreen &&
			(bossX < -300.0f || bossX > 1740.0f ||
				bossY < -300.0f || bossY > 1200.0f))
		{
			// タイマーをリセットする
			timer = 0;

			// 突進終了後のインターバル状態へ移行する
			state = RUSH_INTERVAL;
		}
		break;


		// -------------------------
		// 攻撃後の待機状態
		// -------------------------
	case RUSH_INTERVAL:

		// 設定した待機時間が経過したら
		if (timer >= intervalDuration)
		{
			// 今回の突進が1回終了したので回数を増やす
			rushCount++;

			// 3回の突進が終了したか確認する
			if (rushCount >= maxRushCount)
			{
				// タイマーをリセットする
				timer = 0;

				// 3回終了したので攻撃終了状態にする
				state = RUSH_FINISH;
			} else
			{
				// まだ突進回数が残っている場合
				// 次の突進の待機状態に戻す
				timer = 0;
				state = RUSH_WAIT;
			}
		}
		break;


		// -------------------------
		// 攻撃終了状態
		// -------------------------
	case RUSH_FINISH:

		// 攻撃が終了しているため何もしない
		break;
	}
}


// -------------------------
// 描画処理
// -------------------------

void Rush::Draw()
{
	// 突進予告中かつ表示タイミングのときだけ描画する
	if (state == RUSH_WARNING && isWarningVisible)
	{
		// ボスからプレイヤーに向かって予告線を表示
		Novice::DrawLine(
			(int)warningStartX,
			(int)warningStartY,
			(int)warningEndX,
			(int)warningEndY,
			0xFF2040FF
		);
	}
}


// -------------------------
// 攻撃終了判定
// -------------------------

bool Rush::IsFinished() const
{
	// 現在の状態がRUSH_FINISHならtrueを返す
	return state == RUSH_FINISH;
}
