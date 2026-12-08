#pragma once
#include "BossAttack.h"
#include "Illusion.h"

// ボスの行動状態
enum BossState
{
    WAIT,
    ATTACK,
    ENTER,
    IDLE,
    RETURN_EYE,
    EXIT_PREPARE,
    EXIT,
    // 雑魚召喚攻撃専用の登場演出
    MINION_ENTER
};

class Boss
{
public:
    Boss();
    ~Boss();

    void Initialize();
    void Update(float playerX, float playerY);
    void Draw();
    // 攻撃開始
    void StartAttack(AttackType type);

    void TakeDamage(int damage);

    // デバッグ用：ボスの状態と座標を取得
    int GetState() const { return state; }
    float GetX() const { return x; }
    float GetY() const { return bossY; }

    // 幻影攻撃を抽選して開始
    bool TryStartIllusion();

    // 幻影攻撃中か取得
    bool IsIllusionActive() const;

    // 幻影の座標取得
    float GetIllusionX(int index) const;
    float GetIllusionY(int index) const;

    // 幻影への攻撃
    void TakeDamageToIllusion(int index, int damage);

    void StartIllusionDebug();

	bool IsDead() const;

private:
    // ボス本体の座標
    float x;
    float bossY;

    // 眼球の座標と追尾速度
    float eyeX;
    float eyeY;
    float eyeSpeed;

    // HP
    int hp;
    int maxHp;

    // ダメージ演出
    int damageTimer;
    int damageDuration;
    int amplitude;

    float shakeX;
    float shakeY;
    bool isBlink;

    // ボスの行動状態
    BossState state;

    int stateTimer;
    int idleDuration;

    // イージング用
    float easingTimer;
    float startY;
    float endY;

    // 雑魚召喚攻撃の登場演出用
    float minionStartX;
    float minionStartY;
    float minionEndX;
    float minionEndY;

    // 画面内移動用
    float moveTime;
    float moveSpeed;
    float moveRange;

    // 行動開始管理
    bool isStarted;
    int preLKey;

    // 行動状態の更新
    void UpdateState();

    // 攻撃管理クラス
    BossAttack attack;

    // 幻影管理クラス
    Illusion illusion;

    // ダメージ処理
    void ApplyDamage(int damage);
};