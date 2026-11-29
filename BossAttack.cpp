#include <Novice.h>
#include "BossAttack.h"


// -------------------------
// コンストラクタ・デストラクタ
// -------------------------

// BossAttackクラスのオブジェクトが作られたときに呼ばれる
BossAttack::BossAttack()
{
	// 攻撃に必要な変数を初期化する
	Initialize();
}

// BossAttackクラスのオブジェクトが破棄されるときに呼ばれる
BossAttack::~BossAttack()
{}


// -------------------------
// 初期化処理
// -------------------------

void BossAttack::Initialize()
{
	// 現在の攻撃種類を「攻撃なし」にする
	attackType = ATTACK_NONE;

	// 攻撃経過時間を0にする
	attackTimer = 0;

	// 攻撃中ではない状態にする
	isAttacking = false;


	// 突進攻撃クラスの変数も初期化する
	rush.Initialize();
}


// -------------------------
// 攻撃開始処理
// -------------------------

void BossAttack::Start(AttackType type)
{
	// 引数で受け取った攻撃種類を保存する
	attackType = type;

	// 攻撃経過時間をリセットする
	attackTimer = 0;

	// 攻撃中の状態にする
	isAttacking = true;


	// 攻撃種類に応じて、それぞれの攻撃を開始する
	switch (attackType)
	{
	case ATTACK_RUSH:

		// 突進攻撃を開始する
		rush.Start();

		break;


	case ATTACK_BEAM:

		// ビーム攻撃の開始処理
		// 今後、Beamクラスを作成したら追加する
		break;


	case ATTACK_BALL:

		// 球攻撃の開始処理
		// 今後、Ballクラスを作成したら追加する
		break;


	case ATTACK_WAVE:

		// 衝撃波攻撃の開始処理
		// 今後、Waveクラスを作成したら追加する
		break;


	default:

		// 対応していない攻撃種類の場合は攻撃を終了する
		isAttacking = false;

		break;
	}
}


// -------------------------
// 攻撃更新処理
// -------------------------

void BossAttack::Update(
	float& bossX,
	float& bossY,
	float playerX,
	float playerY
)
{
	// 攻撃中ではない場合、ここで処理を終了する
	if (!isAttacking)
	{
		return;
	}


	// 攻撃経過時間を1フレーム分進める
	attackTimer++;


	// 現在の攻撃種類に応じて処理を切り替える
	switch (attackType)
	{

	case ATTACK_RUSH:

		// 突進攻撃の更新処理を呼び出す
		// ボスの座標とプレイヤーの座標を渡す
		rush.Update(bossX, bossY, playerX, playerY);


		// 突進攻撃が終了したか確認する
		if (rush.IsFinished())
		{
			// 突進攻撃が終了したため、攻撃中フラグをfalseにする
			isAttacking = false;
		}

		break;


	case ATTACK_BEAM:

		// ビーム攻撃の更新処理
		// 今後、Beamクラスを作成したら追加する
		break;


	case ATTACK_BALL:

		// 球攻撃の更新処理
		// 今後、Ballクラスを作成したら追加する
		break;


	case ATTACK_WAVE:

		// 衝撃波攻撃の更新処理
		// 今後、Waveクラスを作成したら追加する
		break;


	default:

		break;
	}
}


// -------------------------
// 攻撃描画処理
// -------------------------

void BossAttack::Draw()
{
	// 攻撃中ではない場合、描画処理を行わない
	if (!isAttacking)
	{
		return;
	}


	// 現在の攻撃種類に応じて描画処理を切り替える
	switch (attackType)
	{

	case ATTACK_RUSH:

		// 突進攻撃の描画処理を呼び出す
		rush.Draw();

		break;


	case ATTACK_BEAM:

		// ビーム攻撃の描画処理
		// 今後、Beamクラスを作成したら追加する
		break;


	case ATTACK_BALL:

		// 球攻撃の描画処理
		// 今後、Ballクラスを作成したら追加する
		break;


	case ATTACK_WAVE:

		// 衝撃波攻撃の描画処理
		// 今後、Waveクラスを作成したら追加する
		break;


	default:

		break;
	}
}


// -------------------------
// 攻撃状態取得
// -------------------------

bool BossAttack::IsAttacking() const
{
	// 現在攻撃中かどうかを返す
	return isAttacking;
}
