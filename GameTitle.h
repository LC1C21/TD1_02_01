#pragma once

class GameTitle
{
public:
    GameTitle();
    void Update();
    void Draw();
    void StartBlink();
    bool IsFinished() const;
    void Reset();
private:
    int gameTitle1_;
    int gameTitle2_;
    bool isBlinking_;
    int timer_;
    const int kBlinkTime_ = 20;
    const int kBlinkEndTime_ = 180;
};