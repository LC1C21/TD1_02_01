
#pragma once
#include "Vector2.h"
#include "PlayerMoveEffect.h"

class Player
{
public:
	Player();

	// 更新
	void Update(const char keys[256], const char preKeys[256]);

	// 描画
	void Draw();

	// プレイヤーの中心座標を取得
	Vector2 GetCenterPosition() const;

	// プレイヤーのX・Y座標を取得
	float GetX() const;
	float GetY() const;

private:
	// 座標関連
	Vector2 position_;
	Vector2 dashDirection_;  // ダッシュ方向

	// ゲージ関連
	Vector2 gaugePosition_;  // ゲージの位置
	Vector2 gaugeSize_;      // ゲージのサイズ

	// 移動関連
	float size_;             // プレイヤーのサイズ
	float speed_;            // プレイヤーの移動速度

	// ダッシュ関連
	int dashFrame_;          // ダッシュの残り時間
	float dashSpeed_;        // ダッシュ速度
	int dashCooldown_;       // ダッシュのクールタイム
	int kDashCooldownMax_;   // ダッシュのクールタイムの最大値
	float dashCooldownRate_; // クールタイムの回復割合

	// 移動エフェクト
	MoveEffect moveEffect_;

	// HP関連
	int hp_;                 // 現在のHP
	int maxHp_;              // 最大HP
	int damege_;             // ダメージ量
	bool isAlive_;           // 生存しているか
};
