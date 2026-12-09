#pragma once

class GameClear
{
public:
    GameClear();
    void Update(const char keys[256], const char preKeys[256]);
    void Draw();
    int GetSelectIndex() const;
    void Reset();
private:
    static const int kSelectCount_ = 3;
    int gameClear_[kSelectCount_];
    int selectIndex_;
};