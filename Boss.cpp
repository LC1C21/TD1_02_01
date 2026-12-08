#include <Novice.h>
#include <math.h>
#include <stdlib.h>
#include "Boss.h"

// Main.cppで定義されている画面サイズの構造体
struct WindowsSize
{
    int y;
    int x;
};

// Main.cppで定義されている画面サイズを参照する
extern WindowsSize windowsSize;


// コンストラクタ
Boss::Boss()
{
    Initialize();
}

// デストラクタ
Boss::~Boss()
{}

// ボスの初期化処理
void Boss::Initialize()
{
    // ボス本体の位置
    x = 640.0f;
    bossY = -250.0f;

    // 眼球の位置
    eyeX = 640.0f;
    eyeY = bossY;

    // 眼球の追尾速度
    eyeSpeed = 0.5f;

    // HP
    maxHp = 500;
    hp = maxHp;

    // ダメージ演出
    damageTimer = 0;
    damageDuration = 20;
    amplitude = 15;

    shakeX = 0.0f;
    shakeY = 0.0f;

    isBlink = false;

    // 攻撃の初期化
    attack.Initialize();

    // 行動開始管理
    isStarted = false;

    // 最初は画面外で待機
    state = WAIT;

    // 行動時間
    stateTimer = 0;
    idleDuration = 60 * 15;

    // イージング用
    easingTimer = 0.0f;
    startY = 0.0f;
    endY = 0.0f;

    // 画面内移動用
    moveTime = 0.0f;
    moveSpeed = 1.0f;
    moveRange = 100.0f;

    // キー入力
    preLKey = 0;

    // 幻影の初期化
    illusion.Initialize();
}

// 攻撃開始
void Boss::StartAttack(AttackType type)
{
    // すでに攻撃中なら開始しない
    if (attack.IsAttacking())
    {
        return;
    }

    // レーザー攻撃の場合
    if (type == ATTACK_LASER)
    {
        // ボスを画面上部に配置
        x = 720.0f;
        bossY = -250.0f;

        // 眼球もボスの中心に配置
        eyeX = x;
        eyeY = bossY;

        // ボスを表示する
        isStarted = true;

        // 通常の行動状態による移動を止める
        state = ATTACK;

        // 時間をリセット
        stateTimer = 0;
        moveTime = 0.0f;
    }

    // 弾丸攻撃の場合
    if (type == ATTACK_BULLET)
    {
        // ボスの半径
        const int kRadius = 190;

        // 画面の左端・右端から半径分の余白を取る
        const int minX = kRadius;
        const int maxX = windowsSize.x - kRadius;

        // 画面の上端・下端から半径分の余白を取る
        const int minY = kRadius;
        const int maxY = windowsSize.y - kRadius;

        // ランダムな座標を設定
        x = (float)(rand() % (maxX - minX + 1) + minX);
        bossY = (float)(rand() % (maxY - minY + 1) + minY);

        // 眼球をボスの中心に戻す
        eyeX = x;
        eyeY = bossY;

        // ボスを表示する
        isStarted = true;

        // 通常状態にする
        state = IDLE;

        // 時間をリセット
        stateTimer = 0;
        moveTime = 0.0f;
    }

    // 雑魚召喚攻撃の場合
    if (type == ATTACK_MINION)
    {
        // 画面上端の外側を開始位置にする
        minionStartX = 640.0f;
        minionStartY = -300.0f;

        // 画面中央を終了位置にする
        minionEndX = 640.0f;
        minionEndY = 360.0f;

        // ボスを開始位置に配置
        x = minionStartX;
        bossY = minionStartY;

        // 眼球もボスの中心に配置
        eyeX = x;
        eyeY = bossY;

        // イージングをリセット
        easingTimer = 0.0f;

        // 雑魚召喚専用の登場状態にする
        state = MINION_ENTER;

        // ボスを表示する
        isStarted = true;

        // 状態時間をリセット
        stateTimer = 0;

        // ここではまだ攻撃を開始しない
        return;
    }

    // 座標を決めてから攻撃を開始
    attack.Start(type, x, bossY);
}

// ボスの更新処理
void Boss::Update(float playerX, float playerY)
{
    // Lキーの入力状態を取得
    int currentLKey = Novice::CheckHitKey(DIK_L);

    // Lキーを押した瞬間
    if (currentLKey && !preLKey && !isStarted)
    {
        // 行動開始
        isStarted = true;

        // 待機状態から開始
        state = WAIT;
        stateTimer = 0;

        // ボスを画面外に配置
        x = 640.0f;
        bossY = -250.0f;

        // 眼球も画面外に配置
        eyeX = x;
        eyeY = bossY;
    }

    // キーの状態を保存
    preLKey = currentLKey;

    // 行動開始後だけ状態を更新
    if (isStarted)
    {
        UpdateState();
    }

    // IDLE中だけプレイヤーを追いかける
    if (state == IDLE)
    {
        eyeX += (playerX - eyeX) * eyeSpeed;
        eyeY += (playerY - eyeY) * eyeSpeed;
    }

    // ボスの中心から眼球までの距離
    float dx = eyeX - x;
    float dy = eyeY - bossY;

    float distance = sqrtf(dx * dx + dy * dy);

    // 眼球が移動できる最大距離
    float maxDistance = 190.0f - 78.0f;

    // 移動範囲を超えた場合
    if (distance > maxDistance)
    {
        float rate = maxDistance / distance;

        eyeX = x + dx * rate;
        eyeY = bossY + dy * rate;
    }

    // ダメージ演出
    if (damageTimer > 0 && damageDuration > 0)
    {
        float currentTime =
            (float)damageTimer / damageDuration;

        shakeX =
            (float)(rand() % (amplitude * 2 + 1) - amplitude)
            * currentTime;

        shakeY =
            (float)(rand() % (amplitude * 2 + 1) - amplitude)
            * currentTime;

        // 3フレームごとに点滅
        isBlink = (damageTimer / 3) % 2 == 0;

        damageTimer--;
    } 
    else
    {
        shakeX = 0.0f;
        shakeY = 0.0f;
        isBlink = false;
    }

    // 攻撃の更新
    // RushからBoss本体の座標が変更される
        attack.Update(x, bossY, playerX, playerY);

        // 幻影の更新
        illusion.Update();
    
}

// ボスの行動状態を更新
void Boss::UpdateState()
{
    switch (state)
    {
    case WAIT:

        // 待機時間を計測
        stateTimer++;

        // 2秒経過したら登場
        if (stateTimer >= 60 * 2)
        {
            stateTimer = 0;

            easingTimer = 0.0f;

            startY = -250.0f;
            endY = 360.0f;

            state = ENTER;
        }
        break;

    // 雑魚召喚攻撃専用の登場演出
    case MINION_ENTER:
    {
        // 登場演出の時間を進める
        easingTimer += 0.025f;

        if (easingTimer >= 1.0f)
        {
            easingTimer = 1.0f;

            // 最終位置に固定
            x = minionEndX;
            bossY = minionEndY;

            // 眼球もボスの中心に合わせる
            eyeX = x;
            eyeY = bossY;

            // 登場演出終了
            stateTimer = 0;
            state = IDLE;
            // ボスが到着したので雑魚召喚攻撃を開始
            attack.Start(ATTACK_MINION, x, bossY);
        } 
        else
        {
            // EaseOutCubic
            float t = 1.0f - powf(1.0f - easingTimer, 3.0f);

            // 開始位置から終了位置へ移動
            x = minionStartX + (minionEndX - minionStartX) * t;
            bossY = minionStartY + (minionEndY - minionStartY) * t;
        }

        break;
    }

    case ENTER:

        // 画面内に登場
        easingTimer += 0.02f;

        if (easingTimer >= 1.0f)
        {
            easingTimer = 1.0f;

            bossY = endY;

            stateTimer = 0;
            moveTime = 0.0f;

            //// 登場後に突進攻撃を開始
            //attack.Start(ATTACK_RUSH);

            //state = ATTACK;

            // 登場後は待機状態へ
            state = IDLE;

        } 
        else
        {
            // EaseOutCubic
            float t = 1.0f -
                powf(1.0f - easingTimer, 3.0f);

            bossY = startY + (endY - startY) * t;
        }
        break;

    case ATTACK:

        // 攻撃が終了したら待機状態へ
        if (!attack.IsAttacking())
        {
            stateTimer = 0;
            moveTime = 0.0f;

            state = IDLE;
        }
        break;

    case IDLE:

        // Rush攻撃中ではない場合だけ通常移動する
        if (!attack.IsAttacking())
        {
            // 画面内をゆっくり漂う
            stateTimer++;
            moveTime += 0.01f;

            // 左右の移動
            x = 640.0f +
                sinf(moveTime * 0.7f) * 250.0f;

            // 上下の移動
            bossY = 360.0f +
                cosf(moveTime) * 120.0f;

            // 一定時間経過したら眼球を中央に戻す
            if (stateTimer >= idleDuration)
            {
                stateTimer = 0;
                state = RETURN_EYE;
            }
        }

        break;

    case RETURN_EYE:

        // 眼球をボスの中心に戻す
        eyeX += (x - eyeX) * 0.08f;
        eyeY += (bossY - eyeY) * 0.08f;

        // 十分中央に近づいたら退場準備
        if (fabsf(eyeX - x) < 1.0f &&
            fabsf(eyeY - bossY) < 1.0f)
        {
            eyeX = x;
            eyeY = bossY;

            stateTimer = 0;
            easingTimer = 0.0f;

            startY = bossY;
            endY = bossY + 50.0f;

            state = EXIT_PREPARE;
        }
        break;

    case EXIT_PREPARE:

        // 少し下に下がる
        easingTimer += 0.05f;

        if (easingTimer >= 1.0f)
        {
            easingTimer = 1.0f;
            bossY = endY;

            easingTimer = 0.0f;

            startY = bossY;
            endY = -300.0f;

            state = EXIT;
        } 
        else
        {
            float t = easingTimer * easingTimer;

            bossY = startY + (endY - startY) * t;
        }
        break;

    case EXIT:

        // 上方向へ加速しながら退場
        easingTimer += 0.025f;

        if (easingTimer >= 1.0f)
        {
            bossY = endY;

            stateTimer = 0;
            state = WAIT;

            // 行動終了
            isStarted = false;
        }
        else
        {
            float t =
                easingTimer * easingTimer * easingTimer;

            bossY = startY + (endY - startY) * t;
        }
        break;
    }
}

// ボスにダメージを与える
void Boss::TakeDamage(int damage)
{
    // 幻影攻撃中は番号指定のダメージ処理を使う
    if (illusion.IsActive())
    {
        return;
    }

    ApplyDamage(damage);
}

// 実際のダメージ処理
void Boss::ApplyDamage(int damage)
{
    hp -= damage;

    if (hp < 0)
    {
        hp = 0;
    }

    // ダメージ演出
    damageTimer = damageDuration;
}

// 幻影へのダメージ
void Boss::TakeDamageToIllusion(int index, int damage)
{
    // 本物に当たった場合だけtrueになる
    if (illusion.TakeDamage(index, damage))
    {
        // ボス本体のHPを減らす
        ApplyDamage(damage);
    }
}

// 幻影攻撃中か取得
bool Boss::IsIllusionActive() const
{
    return illusion.IsActive();
}

// 幻影のX座標
float Boss::GetIllusionX(int index) const
{
    return illusion.GetX(index);
}

// 幻影のY座標
float Boss::GetIllusionY(int index) const
{
    return illusion.GetY(index);
}


// ボスの描画
void Boss::Draw()
{
    // 行動開始前かつ攻撃中でなく、幻影攻撃中でもない場合は描画しない
    if (!isStarted && !attack.IsAttacking() && !illusion.IsActive())
    {
        return;
    }

    // 通常のボスを描画
    int bossDrawX = (int)x + (int)shakeX;
    int bossDrawY = (int)bossY + (int)shakeY;


    if (!isBlink)
    {
        // 外側の円
        Novice::DrawEllipse(
            bossDrawX,
            bossDrawY,
            190,
            190,
            0.0f,
            0xFF2040FF,
            kFillModeWireFrame
        );

        // 白い眼球
        Novice::DrawEllipse(
            (int)(eyeX + shakeX),
            (int)(eyeY + shakeY),
            78,
            78,
            0.0f,
            WHITE,
            kFillModeSolid
        );

        // 赤い瞳
        Novice::DrawEllipse(
            (int)(eyeX + shakeX),
            (int)(eyeY + shakeY),
            50,
            50,
            0.0f,
            0xFF2040FF,
            kFillModeSolid
        );

        // 目の上下の輪郭
        for (int i = -180; i < 180; i++)
        {
            float x1 = (float)i;
            float x2 = (float)(i + 1);

            float y1 =
                90.0f * (1.0f -
                    (x1 * x1) / (180.0f * 180.0f));

            float y2 =
                90.0f * (1.0f -
                    (x2 * x2) / (180.0f * 180.0f));

            // 上側の曲線
            Novice::DrawLine(
                (int)(bossDrawX + x1),
                (int)(bossDrawY - y1),
                (int)(bossDrawX + x2),
                (int)(bossDrawY - y2),
                0xFF2040FF
            );

            // 下側の曲線
            Novice::DrawLine(
                (int)(bossDrawX + x1),
                (int)(bossDrawY + y1),
                (int)(bossDrawX + x2),
                (int)(bossDrawY + y2),
                0xFF2040FF
            );
        }
    }

    // 幻影3体を描画
    illusion.Draw();

    // 攻撃描画
    // ボス本体が点滅していても攻撃は描画する
    attack.Draw();

    // ------------------------------
    // ボスのHPバー
    // ------------------------------

    // Rush攻撃中ではない場合だけHPバーを描画する
    if (!attack.IsAttacking())
    {
        int hpBarX = 120;
        int hpBarY = 40;

        int hpBarWidth = 1200;
        int hpBarHeight = 30;

        // HPの割合
        float hpRate = (float)hp / maxHp;

        // HPに合わせてバーの幅を計算
        int currentHpWidth = (int)(hpBarWidth * hpRate);

        // HPバーの背景
        Novice::DrawBox(
            hpBarX,
            hpBarY,
            hpBarWidth,
            hpBarHeight,
            0.0f,
            BLACK,
            kFillModeSolid
        );

        // HPの残量
        Novice::DrawBox(
            hpBarX,
            hpBarY,
            currentHpWidth,
            hpBarHeight,
            0.0f,
            0xFF2040FF,
            kFillModeSolid
        );

        // HPバーの枠線
        Novice::DrawBox(
            hpBarX,
            hpBarY,
            hpBarWidth,
            hpBarHeight,
            0.0f,
            WHITE,
            kFillModeWireFrame
        );
    }
}


}

bool Boss::IsDead() const
{
	return hp <= 0;
// 幻影攻撃を抽選して開始
bool Boss::TryStartIllusion()
{
    // すでに幻影攻撃中なら開始しない
    if (illusion.IsActive())
    {
        return false;
    }

    // ボスが行動開始していなければ開始しない
    if (!isStarted)
    {
        return false;
    }

    // 通常攻撃中なら開始しない
    if (attack.IsAttacking())
    {
        return false;
    }

    // 30%の確率で発生
    if (rand() % 100 >= 30)
    {
        return false;
    }

    // 幻影攻撃開始
    illusion.Start(x, bossY);

    return true;
}

//デバック用
// 幻影攻撃開始
void Boss::StartIllusionDebug()
{
    // すでに幻影攻撃中なら何もしない
    if (illusion.IsActive())
    {
        return;
    }

    // ボスを画面上部に配置
    x = 640.0f;
    bossY = -250.0f;

    // 眼球もボスの中心に配置
    eyeX = x;
    eyeY = bossY;

    // 登場演出を初期化
    easingTimer = 0.0f;
    startY = -250.0f;
    endY = 360.0f;

    // 登場状態にする
    isStarted = true;
    state = ENTER;

    // 幻影3体を開始
    illusion.Start(x, 360.0f);
}