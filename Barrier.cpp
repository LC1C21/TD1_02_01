#include <Novice.h>
#include <cmath>
#include "Barrier.h"

// コンストラクタ
Barrier::Barrier()
{
    playerPosition_ = {};
    position_ = {};
    direction_ = { 1.0f, 0.0f };
    radius_ = 50.0f;
    thickness_ = 5;
}

// バリアの更新処理
void Barrier::Update(Vector2 playerPosition)
{
    playerPosition_ = playerPosition;

    // マウス座標の取得
    int mouseX = 0;
    int mouseY = 0;
    Novice::GetMousePosition(&mouseX, &mouseY);

    // マウスへの方向ベクトル
    float directionX = static_cast<float>(mouseX) - playerPosition_.x;
    float directionY = static_cast<float>(mouseY) - playerPosition_.y;
    float length = sqrtf(directionX * directionX + directionY * directionY);

    // 方向ベクトルの正規化
    if (length > 0.0f)
    {
        direction_ = { directionX / length, directionY / length };
    }

    // バリアの座標と角度
    position_.x = playerPosition_.x + direction_.x * radius_;
    position_.y = playerPosition_.y + direction_.y * radius_;
}

void Barrier::Draw()
{
    for (int i = 0; i < thickness_; i++)
    {
        float radius = radius_ + i - (thickness_ - 1) / 2.0f;

        for (int j = 0; j < division_; j++)
        {
            Vector2 start = GetArcPosition(j, radius);
            Vector2 end = GetArcPosition(j + 1, radius);

            Novice::DrawLine
            (
                static_cast<int>(start.x),
                static_cast<int>(start.y),
                static_cast<int>(end.x),
                static_cast<int>(end.y),
                0x00FFFFFF
            );
        }
    }
}

// バリアの中心座標を返す
Vector2 Barrier::GetPosition() const
{
    return position_;
}

// バリアの方向ベクトルを返す
Vector2 Barrier::GetDirection() const
{
    return direction_;
}

Vector2 Barrier::GetArcPosition(int index, float radius) const
{
    float angle = -halfAngle_ + angleStep_ * index;

    Vector2 point = {};

    point.x = direction_.x * cosf(angle) - direction_.y * sinf(angle);
    point.y = direction_.x * sinf(angle) + direction_.y * cosf(angle);

    point.x = playerPosition_.x + point.x * radius;
    point.y = playerPosition_.y + point.y * radius;

    return point;
}