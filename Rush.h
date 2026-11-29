#pragma once

// 突進攻撃を管理するクラス
class Rush
{
public:

	// コンストラクタ
	// Rushクラスのオブジェクトが作られたときに呼ばれる
	Rush();

	// デストラクタ
	// Rushクラスのオブジェクトが破棄されるときに呼ばれる
	~Rush();

	// 突進攻撃に必要な変数を初期化する
	void Initialize();

	// 突進攻撃を開始する
	// 攻撃の状態やタイマーを最初の状態に戻す
	void Start();

	// 突進攻撃を更新する
	// bossX、bossYはボスの座標
	// float& にすることで、この関数内で変更した座標を呼び出し元にも反映できる
	// playerX、playerYはプレイヤーの座標
	void Update(float& bossX,float& bossY,float playerX,float playerY);

	// 突進攻撃に関する描画処理
	void Draw();

	// 突進攻撃が終了したかどうかを取得する
	// 終了していればtrue、まだ終了していなければfalseを返す
	bool IsFinished() const;


private:

	enum RushState
	{
		RUSH_WAIT,        // 攻撃開始前の待機
		RUSH_WARNING,     // 突進することをプレイヤーに知らせる予告
		RUSH_DASH,        // ボスがプレイヤーに向かって突進する
		RUSH_INTERVAL,    // 突進終了後の待機時間
		RUSH_START_DELAY, // 予告線が消えてから突進するまでの待機状態
		RUSH_FINISH        // 突進攻撃の終了
	};

	// 現在の突進攻撃の状態を保存する
	RushState state;

	// -------------------------
	// タイマー関連
	// -------------------------

	// 現在の状態が始まってから何フレーム経過したか
	int timer;

	// 各状態を何フレーム続けるか
	int waitDuration;       // 待機時間
	int warningDuration;    // 予告時間
	int dashDuration;       // 突進時間
	int intervalDuration;   // 攻撃後の待機時間

	// -------------------------
	// 突進方向関連
	// -------------------------

	// 突進する方向を保存する
	// directionX：横方向
	// directionY：縦方向
	float directionX;
	float directionY;

	// -------------------------
	// 狙う位置関連
	// -------------------------

	// 突進予告中に取得したプレイヤーの座標
	// この座標を使って突進する方向を計算する
	float targetX;
	float targetY;

	// -------------------------
	// 突進速度関連
	// -------------------------

	// 1フレームごとにボスが移動する距離
	float rushSpeed;

	// 画面内に一度入ったか
	bool hasEnteredScreen;

	// -------------------------
	// 突進回数関連
	// -------------------------

	// 現在何回目の突進なのかを保存する
	int rushCount;

	// Rush攻撃を何回繰り返すか
	int maxRushCount;

	// 直前に使用した出現方向
	// 0：上、1：右、2：下、3：左
	// -1：まだ方向を使用していない
	int previousSpawnSide;

	// -------------------------
	// 予告線関連
	// -------------------------
	float warningStartX;
	float warningStartY;
	float warningEndX;
	float warningEndY;

	bool isWarningVisible; // 予告線を表示するか
	int warningBlinkTimer; // 点滅用タイマー

	int rushStartDelay;    // 予告線が消えてから突進するまでの時間

};
