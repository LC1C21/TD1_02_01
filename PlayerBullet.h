
#pragma once
#include "Vector2.h"

enum BulletType
{
    SINGLE,
    SPREAD,
    BEAM
};

enum BeamState
{
    BEAM_NONE,
    BEAM_CHARGE,
    BEAM_FIRE
};

struct BulletData
{
    Vector2 position;
    Vector2 velocity;
    Vector2 direction;
    Vector2 headSize;
    Vector2 bodySize;
    float angle;
    float radius;
    int damage;
    bool isActive;
};

class PlayerBullet
{
public:
    // コンストラクタ
    PlayerBullet();

    void ChangeType();
    bool Fire(Vector2 position, Vector2 direction);

    void PlayerBulletUpdate();
    void PlayerBulletDraw();

    bool FireBeam(Vector2 position, Vector2 direction);
    void UpdateBeam();
    void DrawBeam();

    float GetEnergyCost() const;

private:
    BulletType bulletType_;

    static const int kMaxBullet_ = 100;
    BulletData bullets_[kMaxBullet_];

    float speed_;
    float energyCost_;
    int cooldown_;
    const int kCooldownMax_ = 10;

    Vector2 headSize_;
    Vector2 bodySize_;
    Vector2 spreadHeadSize_;
    Vector2 spreadBodySize_;

    float spreadAngle_;

    BeamState beamState_;

    Vector2 beamPosition_;
    Vector2 beamDirection_;

    float beamRadius_;
    float beamMinRadius_;
    float beamMaxRadius_;

    float beamLength_;
    float beamWidth_;
    float beamOffset_;

    int beamTimer_;

    const int kBeamChargeTime_ = 30;
    const int kBeamFireTime_ = 60;

    Vector2 GetVertex(int index, float x, float y) const;

    bool SpawnBullet(Vector2 position, Vector2 direction, int damage);

    Vector2 RotateDirection(Vector2 direction, float angle) const;
};
