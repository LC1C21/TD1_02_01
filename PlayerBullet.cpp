
#include <Novice.h>
#include "PlayerBullet.h"
#include <cmath>

// コンストラクタ
PlayerBullet::PlayerBullet()
{
    speed_ = 10.0f;
    energyCost_ = 5.0f;
    cooldown_ = 0;

    headSize_ = { 18.0f, 10.0f };
    bodySize_ = { 10.0f, 26.0f };

    spreadHeadSize_ = { 24.0f, 15.0f };
    spreadBodySize_ = { 10.0f, 120.0f };

    bulletType_ = SINGLE;
    spreadAngle_ = 0.3f;

    // ビームの初期化
    beamState_ = BEAM_NONE;
    beamPosition_ = {};
    beamDirection_ = {};

    beamMinRadius_ = 4.0f;
    beamMaxRadius_ = 15.0f;
    beamRadius_ = beamMinRadius_;

    beamLength_ = 2200.0f;
    beamWidth_ = 30.0f;
    beamOffset_ = 20.0f;

    beamTimer_ = 0;

    // 弾の初期化
    for (int i = 0; i < kMaxBullet_; i++)
    {
        bullets_[i] = {};
    }
}

// 攻撃タイプの切り替え
void PlayerBullet::ChangeType()
{
    if (bulletType_ == SINGLE)
    {
        bulletType_ = SPREAD;
        energyCost_ = 15.0f;
    } else if (bulletType_ == SPREAD)
    {
        bulletType_ = BEAM;
        energyCost_ = 30.0f;
    } else
    {
        bulletType_ = SINGLE;
        energyCost_ = 5.0f;
    }
}

// 弾の発射
bool PlayerBullet::Fire(Vector2 position, Vector2 direction)
{
    // クールタイム中は発射しない
    if (cooldown_ > 0)
    {
        return false;
    }

    // ビーム攻撃
    if (bulletType_ == BEAM)
    {
        return FireBeam(position, direction);
    }

    // 使用可能な弾の数を確認
    int freeCount = 0;

    for (int i = 0; i < kMaxBullet_; i++)
    {
        if (!bullets_[i].isActive)
        {
            freeCount++;
        }
    }

    // 単発ショット
    if (bulletType_ == SINGLE && freeCount >= 1)
    {
        SpawnBullet(position, direction, 1);
    }
    // 拡散ショット
    else if (bulletType_ == SPREAD && freeCount >= 3)
    {
        SpawnBullet(position, direction, 2);

        SpawnBullet(
            position,
            RotateDirection(direction, -spreadAngle_),
            1
        );

        SpawnBullet(
            position,
            RotateDirection(direction, spreadAngle_),
            1
        );
    } else
    {
        return false;
    }

    cooldown_ = kCooldownMax_;

    return true;
}

// 弾の更新処理
void PlayerBullet::PlayerBulletUpdate()
{
    // クールタイムの減少
    if (cooldown_ > 0)
    {
        cooldown_--;
    }

    for (int i = 0; i < kMaxBullet_; i++)
    {
        if (bullets_[i].isActive)
        {
            // 弾の移動
            bullets_[i].position.x += bullets_[i].velocity.x;
            bullets_[i].position.y += bullets_[i].velocity.y;

            // 画面外判定
            if (
                bullets_[i].position.x < 0.0f ||
                bullets_[i].position.x > 1920.0f ||
                bullets_[i].position.y < 0.0f ||
                bullets_[i].position.y > 1080.0f
                )
            {
                bullets_[i].isActive = false;
            }
        }
    }

    // ビームの更新処理
    UpdateBeam();
}

// 弾の描画処理
void PlayerBullet::PlayerBulletDraw()
{
    for (int i = 0; i < kMaxBullet_; i++)
    {
        if (bullets_[i].isActive)
        {
            Vector2 headSize = bullets_[i].headSize;
            Vector2 bodySize = bullets_[i].bodySize;

            // 弾の先端の頂点
            Vector2 p1 = GetVertex(
                i,
                0.0f,
                bodySize.y / 2.0f + headSize.y
            );

            Vector2 p2 = GetVertex(
                i,
                -headSize.x / 2.0f,
                bodySize.y / 2.0f
            );

            Vector2 p3 = GetVertex(
                i,
                headSize.x / 2.0f,
                bodySize.y / 2.0f
            );

            // 弾の本体の左上座標
            Vector2 bodyPosition = GetVertex(
                i,
                -bodySize.x / 2.0f,
                bodySize.y / 2.0f
            );

            // 弾の先端
            Novice::DrawTriangle
            (
                static_cast<int>(p1.x),
                static_cast<int>(p1.y),
                static_cast<int>(p2.x),
                static_cast<int>(p2.y),
                static_cast<int>(p3.x),
                static_cast<int>(p3.y),
                0x00FFFFFF,
                kFillModeSolid
            );

            // 弾の本体
            Novice::DrawBox
            (
                static_cast<int>(bodyPosition.x),
                static_cast<int>(bodyPosition.y),
                static_cast<int>(bodySize.x),
                static_cast<int>(bodySize.y),
                bullets_[i].angle,
                0x00FFFFFF,
                kFillModeSolid
            );
        }
    }

    // ビームの描画
    DrawBeam();
}

// ビームの生成
bool PlayerBullet::FireBeam(Vector2 position, Vector2 direction)
{
    // ビーム攻撃中は生成しない
    if (beamState_ != BEAM_NONE)
    {
        return false;
    }

    // ビームの生成位置
    beamPosition_.x = position.x + direction.x * beamOffset_;
    beamPosition_.y = position.y + direction.y * beamOffset_;

    // 発射方向を保存
    beamDirection_ = direction;

    // チャージ開始
    beamRadius_ = beamMinRadius_;
    beamTimer_ = 0;
    beamState_ = BEAM_CHARGE;

    return true;
}

// ビームの更新処理
void PlayerBullet::UpdateBeam()
{
    if (beamState_ == BEAM_CHARGE)
    {
        beamTimer_++;

        // チャージの進行割合
        float rate =
            static_cast<float>(beamTimer_) / kBeamChargeTime_;

        // 光の球を拡大
        beamRadius_ =
            beamMinRadius_ +
            (beamMaxRadius_ - beamMinRadius_) * rate;

        // ビーム発射
        if (beamTimer_ >= kBeamChargeTime_)
        {
            beamState_ = BEAM_FIRE;
            beamTimer_ = 0;
        }
    } else if (beamState_ == BEAM_FIRE)
    {
        beamTimer_++;

        // ビーム終了
        if (beamTimer_ >= kBeamFireTime_)
        {
            beamState_ = BEAM_NONE;
            beamTimer_ = 0;
            cooldown_ = kCooldownMax_;
        }
    }
}

// ビームの描画
void PlayerBullet::DrawBeam()
{
    if (beamState_ == BEAM_NONE)
    {
        return;
    }

    // ビーム本体
    if (beamState_ == BEAM_FIRE)
    {
        // ビームの回転角度
        float angle = acosf(beamDirection_.x);

        if (beamDirection_.y < 0.0f)
        {
            angle *= -1.0f;
        }

        // ビームの左上座標
        Vector2 position = {};

        position.x =
            beamPosition_.x +
            beamDirection_.y * beamWidth_ / 2.0f;

        position.y =
            beamPosition_.y -
            beamDirection_.x * beamWidth_ / 2.0f;

        Novice::DrawBox
        (
            static_cast<int>(position.x),
            static_cast<int>(position.y),
            static_cast<int>(beamLength_),
            static_cast<int>(beamWidth_),
            angle,
            0x00FFFFFF,
            kFillModeSolid
        );
    }

    // 光の球
    Novice::DrawEllipse
    (
        static_cast<int>(beamPosition_.x),
        static_cast<int>(beamPosition_.y),
        static_cast<int>(beamRadius_),
        static_cast<int>(beamRadius_),
        0.0f,
        0x00FFFFFF,
        kFillModeSolid
    );
}

// 弾の生成
bool PlayerBullet::SpawnBullet(
    Vector2 position,
    Vector2 direction,
    int damage
)
{
    for (int i = 0; i < kMaxBullet_; i++)
    {
        if (!bullets_[i].isActive)
        {
            bullets_[i].isActive = true;
            bullets_[i].position = position;
            bullets_[i].direction = direction;

            // 弾の回転角度
            bullets_[i].angle = acosf(-direction.y);

            if (direction.x < 0.0f)
            {
                bullets_[i].angle *= -1.0f;
            }

            bullets_[i].velocity.x = direction.x * speed_;
            bullets_[i].velocity.y = direction.y * speed_;

            bullets_[i].radius = 10.0f;
            bullets_[i].damage = damage;

            // 攻撃の種類に合わせてサイズを設定
            if (bulletType_ == SPREAD)
            {
                bullets_[i].headSize = spreadHeadSize_;
                bullets_[i].bodySize = spreadBodySize_;
            } else
            {
                bullets_[i].headSize = headSize_;
                bullets_[i].bodySize = bodySize_;
            }

            // 弾の発射位置を補正
            bullets_[i].position.x +=
                direction.x * bullets_[i].bodySize.y / 2.0f;

            bullets_[i].position.y +=
                direction.y * bullets_[i].bodySize.y / 2.0f;

            return true;
        }
    }

    return false;
}

// 方向ベクトルの回転
Vector2 PlayerBullet::RotateDirection(
    Vector2 direction,
    float angle
) const
{
    Vector2 result = {};

    result.x =
        direction.x * cosf(angle) -
        direction.y * sinf(angle);

    result.y =
        direction.x * sinf(angle) +
        direction.y * cosf(angle);

    return result;
}

// エネルギー消費量を取得
float PlayerBullet::GetEnergyCost() const
{
    return energyCost_;
}

// 弾の頂点座標を取得
Vector2 PlayerBullet::GetVertex(
    int index,
    float x,
    float y
) const
{
    Vector2 point = {};

    Vector2 direction = bullets_[index].direction;

    point.x =
        bullets_[index].position.x +
        direction.x * y -
        direction.y * x;

    point.y =
        bullets_[index].position.y +
        direction.y * y +
        direction.x * x;

    return point;
}
