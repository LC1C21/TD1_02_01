#include <Novice.h>
#include <math.h>
#include <cmath>
#include "Energy.h"

Energy::Energy()
{
    position_.x = 1720.0f;
    position_.y = 150.0f;
    size_.x = 40.0f;
    size_.y = 800.0f;
    InitialValueEnergy_ = 0.0f;
    CurrentValueEnergy_ = InitialValueEnergy_;
    MaximumValueEnergy_ = 100.0f;
    BaseAdditiveValue_ = 0.1f;
    energyRate_ = 0.0f;
    gaugeColor_ = 0x00FFFFFF;
    gaugeBackGroundColor_ = 0x404040FF;
}

// エネルギーの自然回復
void Energy::Update()
{
    CurrentValueEnergy_ += BaseAdditiveValue_;

    if (CurrentValueEnergy_ > MaximumValueEnergy_)
    {
        CurrentValueEnergy_ = MaximumValueEnergy_;
    }

    // エネルギーの割合
    energyRate_ = CurrentValueEnergy_ / MaximumValueEnergy_;
}

// エネルギーが足りているか確認
bool Energy::CanUse(float amount) const
{
    return CurrentValueEnergy_ >= amount;
}

// エネルギーの消費
void Energy::Consume(float amount)
{
    CurrentValueEnergy_ -= amount;

    if (CurrentValueEnergy_ < 0.0f)
    {
        CurrentValueEnergy_ = 0.0f;
    }

    energyRate_ = CurrentValueEnergy_ / MaximumValueEnergy_;
}

// エネルギーバーの描画
void Energy::Draw()
{
    // ゲージの背景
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

    // ゲージの残量
    Novice::DrawBox
    (
        static_cast<int>(position_.x),
        static_cast<int>(position_.y + size_.y * (1.0f - energyRate_)),
        static_cast<int>(size_.x),
        static_cast<int>(size_.y * energyRate_),
        0.0f,
        gaugeColor_,
        kFillModeSolid
    );

    // ゲージの枠線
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