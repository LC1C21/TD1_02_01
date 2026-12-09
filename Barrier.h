#pragma once
#include "Vector2.h"

class Barrier
{
public:
    Barrier();
    void Update(Vector2 playerPosition);
    void Draw();
    Vector2 GetPosition() const;
    Vector2 GetDirection() const;
    Vector2 GetArcPosition(int index, float radius) const;
private:
    Vector2 playerPosition_;
    Vector2 position_;
    Vector2 direction_;
    float radius_;
    const int division_ = 30;
    const float halfAngle_ = 0.6f;
    const float angleStep_ = halfAngle_ * 2.0f / division_;
    int thickness_;
};
