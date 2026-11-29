#pragma once

// 突進攻撃クラスを使用するために読み込む
#include "Rush.h"


// ボスの攻撃種類
enum AttackType
{
	ATTACK_RUSH,  // 突進攻撃
	ATTACK_NONE,  // 攻撃なし
	ATTACK_BEAM,  // ビーム攻撃
	ATTACK_BALL,  // 球攻撃
	ATTACK_WAVE   // 衝撃波攻撃
};


class BossAttack
{
public:

	// コンストラクタ
	BossAttack();

	// デストラクタ
	~BossAttack();


	// -------------------------
	// 初期化・開始処理
	// -------------------------

	// 攻撃に必要な変数を初期化する
	void Initialize();

	// 指定された種類の攻撃を開始する
	void Start(AttackType type);


	// -------------------------
	// 更新・描画処理
	// -------------------------

	// 攻撃の状態や動きを更新する
	// bossX、bossYは参照渡しにする
	// これによってRushクラスが変更したボスの座標を
	// Bossクラス側にも反映できる
	void Update(
		float& bossX,
		float& bossY,
		float playerX,
		float playerY
	);

	// 攻撃の描画処理
	void Draw();


	// -------------------------
	// 状態取得
	// -------------------------

	// 現在攻撃中かどうかを取得する
	bool IsAttacking() const;


private:

	// 現在実行している攻撃の種類
	AttackType attackType;

	// 攻撃全体の経過時間
	int attackTimer;

	// 攻撃中かどうかを管理するフラグ
	bool isAttacking;


	// -------------------------
	// 各攻撃クラス
	// -------------------------

	// 突進攻撃を管理するオブジェクト
	Rush rush;

	// 今後、攻撃を増やすときはここに追加する
	// Beam beam;
	// Ball ball;
	// Wave wave;
};
