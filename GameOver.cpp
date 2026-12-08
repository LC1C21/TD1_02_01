#include <Novice.h>
#include "GameOver.h"

GameOver::GameOver()
{
    gameOver_[0] = Novice::LoadTexture("./Resources/images/gameOver1.png");
    gameOver_[1] = Novice::LoadTexture("./Resources/images/gameOver2.png");
    gameOver_[2] = Novice::LoadTexture("./Resources/images/gameOver3.png");

    selectIndex_ = 0;
}

void GameOver::Update(const char keys[256], const char preKeys[256])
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

void GameOver::Draw()
{
    Novice::DrawSprite(0, 0, gameOver_[selectIndex_], 1.0f, 1.0f, 0.0f, WHITE);
}

int GameOver::GetSelectIndex() const
{
    return selectIndex_;
}

void GameOver::Reset()
{
    selectIndex_ = 0;
}