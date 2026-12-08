#include <Novice.h>
#include "PlayerHp.h"

PlayerHp::PlayerHp() 
{
	position_.x = 40.0f;
	position_.y = 980.0f;
	size_.x = 500.0f;
	size_.y = 45.0f;
	hpRate_ = 1.0f;
	gaugeColor_ = 0x8CE63CFF;
	gaugeBackGroundColor_ = 0x404040FF;
}

void PlayerHp::Update(const char keys[256], const char preKeys[256])
{
	if (keys[DIK_F] && !preKeys[DIK_F])
	{
		hpRate_ -= 0.1f;
	}

	if (hpRate_ < 0)
	{
		hpRate_ = 0.0f;
	}
}

void PlayerHp::Draw()
{
	Novice::DrawBox
	(
		static_cast<int>(position_.x),
		static_cast<int>(position_.y),
		static_cast<int>(size_.x),
		static_cast<int>(size_.y),
		0.0f,
		gaugeBackGroundColor_,
		kFillModeSolid
	);

	// ゲージの残り時間を描画
	Novice::DrawBox
	(
		static_cast<int>(position_.x),
		static_cast<int>(position_.y),
		static_cast<int>(size_.x * hpRate_),
		static_cast<int>(size_.y),
		0.0f,
		gaugeColor_,
		kFillModeSolid
	);

	// HPバーの白い外枠
	Novice::DrawBox
	(
		static_cast<int>(position_.x),
		static_cast<int>(position_.y),
		static_cast<int>(size_.x),
		static_cast<int>(size_.y),
		0.0f,
		WHITE,
		kFillModeWireFrame
	);
}

bool PlayerHp::IsDead() const
{
	return hpRate_ <= 0.0f;
}