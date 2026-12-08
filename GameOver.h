#pragma once

class GameOver
{
public:
    GameOver();
    void Update(const char keys[256], const char preKeys[256]);
    void Draw();
    int GetSelectIndex() const;
    void Reset();

private:
    static const int kSelectCount_ = 3;
    int gameOver_[kSelectCount_];
    int selectIndex_;
};