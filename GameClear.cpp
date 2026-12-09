#include <Novice.h>
#include "GameClear.h"

GameClear::GameClear()
{
    gameClear_[0] = Novice::LoadTexture("./Resources/images/gameClear1.png");
    gameClear_[1] = Novice::LoadTexture("./Resources/images/gameClear2.png");
    gameClear_[2] = Novice::LoadTexture("./Resources/images/gameClear3.png");
    selectIndex_ = 0;
}

void GameClear::Update(const char keys[256], const char preKeys[256])
{
    // Wキーで上に移動
    if (keys[DIK_W] && !preKeys[DIK_W])
    {
        selectIndex_--;

        if (selectIndex_ < 0)
        {
            selectIndex_ = kSelectCount_ - 1;
        }
    }

    // Sキーで下に移動
    if (keys[DIK_S] && !preKeys[DIK_S])
    {
        selectIndex_++;

        if (selectIndex_ >= kSelectCount_)
        {
            selectIndex_ = 0;
        }
    }
}

void GameClear::Draw()
{
    Novice::DrawSprite(0, 0, gameClear_[selectIndex_], 1.0f, 1.0f, 0.0f, WHITE);
}

int GameClear::GetSelectIndex() const
{
    return selectIndex_;
}

void GameClear::Reset()
{
    selectIndex_ = 0;
}