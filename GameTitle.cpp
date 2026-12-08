#include <Novice.h>
#include "GameTitle.h"

// コンストラクタ
GameTitle::GameTitle()
{
    gameTitle1_ = Novice::LoadTexture("./Resources/images/gameTitle1.png");
    gameTitle2_ = Novice::LoadTexture("./Resources/images/gameTitle2.png");

    isBlinking_ = false;
    timer_ = 0;
}

// 更新処理
void GameTitle::Update()
{
    if (isBlinking_ && timer_ < kBlinkEndTime_)
    {
        timer_++;
    }
}

// 描画処理
void GameTitle::Draw()
{
    // タイトル画面
    Novice::DrawSprite(0, 0, gameTitle1_, 1.0f, 1.0f, 0.0f, WHITE);

    // スタート文字の点滅
    if (isBlinking_ && timer_ / kBlinkTime_ % 2 == 1)
    {
        Novice::DrawSprite(0, 0, gameTitle2_, 1.0f, 1.0f, 0.0f, WHITE);
    }
}

// 点滅開始
void GameTitle::StartBlink()
{
    if (!isBlinking_)
    {
        isBlinking_ = true;
        timer_ = 0;
    }
}

// 点滅終了判定
bool GameTitle::IsFinished() const
{
    return timer_ >= kBlinkEndTime_;
}

void GameTitle::Reset()
{
    isBlinking_ = false;
    timer_ = 0;
}