#pragma once

#include "../../ShizukuEngine/ShizukuEngine.h"
#include <random>

class Boss
{
public:

    enum class State {
        kMove,
        // 突進
        kWait,
        kCharge,
        // 薙ぎ払い
        kSweepWait,
        kSweep,
        // 波動
        kSlamWait,
        kShockwave,
        // ジャンプ攻撃
        kJumpWait,
        kJump,
        // エリート召喚
        kSummonWait,
        // 硬直
        kRecovery,
        // 死体へ移動
        kMoveToCorpse,
        // 死体を食べる
        kEatCorpse,
        // シールド破壊後のスタン
        kStun
    };

public:

    void Initialize(int model, int animation, const Vector3& position);
    void Update(const Vector3& playerPosition, float dt);
    void Draw(ShizukuEngine* engine);

    // GameSceneに召喚要求を渡す
    bool ConsumeSummonRequest();

    // 死体を探せるか
    bool CanSeekCorpse() const;
    // 死体を狙っているか
    bool HasCorpseTarget() const;
    // 狙っている死体の位置を取得
    const Vector3& GetCorpseTargetPosition() const;
    // 死体を狙い始める
    void SetCorpseTarget(const Vector3& position);
    // 死体が消えた場合に中断
    void CancelCorpseTarget();
    // 食事完了の通知
    bool ConsumeEatFinished();
    // HP回復
    void Heal(int amount);

    // シールドの現在値
    int GetShieldHP() const {
        return mShieldHP;
    }
    // シールドの最大値
    int GetShieldMaxHP() const {
        return mShieldMaxHP;
    }
    // スタン中かどうか
    bool IsStunned() const {
        return mState == State::kStun;
    }
    // スタンの残り時間
    float GetStunTimeRemaining() const {
        return mStunTimer;
    }

    const Vector3& GetPosition() const { return mPosition; }

    const Vector3& GetScale() const { return mScale; }

    // 現在の状態
    State GetState() const {
        return mState;
    }

    // ボスの向き
    float GetRotationY() const {
        return mRotationY;
    }

    // 波動の位置
    const Vector3& GetShockwavePosition() const {
        return mShockwavePosition;
    }

    // 波動の半径
    float GetShockwaveRadius() const {
        return mShockwaveRadius;
    }

    // ジャンプの着地点
    const Vector3& GetJumpTargetPosition() const {
        return mJumpTargetPosition;
    }

    // 今のフレームで着地したか
    bool IsJumpLandedThisFrame() const {
        return mJumpLandedThisFrame;
    }

    // 現在のHP
    int GetHP() const {
        return mHP;
    }

    // 最大HP
    int GetMaxHP() const {
        return mMaxHP;
    }

    // ダメージを受ける
    // trueの場合は無敵時間を無視し、新たな無敵時間も発生させない
    void TakeDamage(int damage, bool ignoreInvincible = false);

    // HPが0か確認
    bool IsDead() const {
        return mHP <= 0;
    }

    bool IsTutorialEnd()const {
        return mTutorialHp < 0;
    }

    void SetPosition(Vector3 pos) { mPosition = pos; }

    void CutinRot(const Vector3& playerPosition);

    /*各アニメーションのセッター*/

    void SetFlagIsTutorial(bool flag) {
        isTutorial = flag;
    }

    void SetIdolAnimation(int animation) {
        mIdolAnimaion = animation;
    }
    
    void SetJanpingAttackAnimation(int animation) {
        mJanpingAttackAnimation = animation;
    }

    void SetSweepingAttackAnimation(int animation) {
        mSweepingAttack = animation;
    }

    void SetDashAttackAnimation(int animation) {
        mDashAttack = animation;
    }

    void SetBossShockwaveAttackAnimation(int animation) {
        mBossShockwaveAttack = animation;
    }

    void SetRunAnimation(int animation) {
        mBossRun = animation;
    }

    void SetEatAnimation(int animation) {
        mBossEat = animation;
    }

    void SetBarriaModel(int model) {
        bossBarria = model;
    }

private:

    // 通常移動
    void Move(const Vector3& playerPosition, float dt);

    // 突進
    void Wait(float dt);
    void Charge(float dt);

    // 薙ぎ払い
    void SweepWait(float dt);
    void Sweep(float dt);

    // 波動
    void SlamWait(float dt);
    void Shockwave(float dt);

    // ジャンプ
    void JumpWait(float dt);
    void Jump(float dt);

    // エリート召喚
    void SummonWait(float dt);

    // 硬直
    void Recovery(float dt);

    // シールド破壊時の処理
    void BreakShield();

    // 死体へ移動する
    void MoveToCorpse(float dt);

    // 死体を食べる
    void EatCorpse(float dt);

    // プレイヤーとの距離
    float GetDistance(const Vector3& playerPosition) const;

    // プレイヤーの方向を向く
    void LookAtPlayer(const Vector3& playerPosition);

    // 突進の予測線
    void DrawChargeWarning(ShizukuEngine* engine);

    // 薙ぎ払い予告
    void DrawSweepWarning(ShizukuEngine* engine);

    // 波動描画
    void DrawShockwave(ShizukuEngine* engine);

    // ジャンプ予告
    void DrawJumpWarning(ShizukuEngine* engine);

    /*チュートリアル中の動き*/
    void TutorialMove(const Vector3& playerPosition, float dt);

private:

    /*モデル変数*/
    int mModel = -1;
    int mAnimation = -1;
    int mIdolAnimaion = -1;
    int mJanpingAttackAnimation = -1;
    int mSweepingAttack = -1;
    int mDashAttack = -1;
    int mBossShockwaveAttack = -1;
    int mBossRun = -1;
    int mBossEat = -1;

    /*ボス周辺のモデル*/
    int bossBarria = -1;

    Vector3 mPosition{};
    Vector3 mChargeDirection{};
    Vector3 mScale{};

    float mRotationY = 0.0f;

    State mState = State::kMove;

    // 通常移動
    float mMoveSpeed = 3.0f;
    float mKeepDistance = 12.0f;

    // 攻撃間隔
    float mAttackInterval = 3.0f;
    float mAttackTimer = 0.0f;

    // 距離による攻撃切り替え
    float mAttackDistance = 10.0f;

    // 遠距離攻撃の順番
    // 0:突進 1:波動 2:ジャンプ
    int mFarAttackCount = 0;

    // 突進準備
    float mWaitTime = 0.8f;
    float mWaitTimer = 0.0f;

    // 突進
    float mChargeSpeed = 25.0f;
    float mChargeTime = 1.0f;
    float mChargeTimer = 0.0f;

    // 薙ぎ払い準備
    float mSweepWaitTime = 0.8f;
    float mSweepWaitTimer = 0.0f;

    // 薙ぎ払い
    float mSweepTime = 0.35f;
    float mSweepTimer = 0.0f;
    float mSweepRange = 10.0f;

    // 波動攻撃の溜め
    float mSlamWaitTime = 2.0f;
    float mSlamWaitTimer = 0.0f;

    // 波動
    Vector3 mShockwavePosition{};

    float mShockwaveRadius = 0.0f;
    float mShockwaveMaxRadius = 50.0f;

    float mShockwaveTime = 2.0f;
    float mShockwaveTimer = 0.0f;

    // ジャンプ
    Vector3 mJumpStartPosition{};
    Vector3 mJumpTargetPosition{};

    float mJumpWaitTime = 0.8f;
    float mJumpWaitTimer = 0.0f;

    float mJumpTime = 0.9f;
    float mJumpTimer = 0.0f;

    float mJumpHeight = 12.0f;
    float mJumpWarningRadius = 5.0f;

    bool mJumpLandedThisFrame = false;

    // エリート召喚
    std::mt19937 mRandom{ std::random_device{}() };

    bool mSummonRequested = false;
    float mInvincibilityTimer = 0.0f;

    float mSummonWaitTime = 1.0f;
    float mSummonWaitTimer = 0.0f;

    // 硬直
    float mRecoveryTime = 1.0f;
    float mRecoveryTimer = 0.0f;

    static constexpr float kFieldHalf = 30.0f;

    // HP
    int mHP = 0;
    int mMaxHP = 300;

    // 死体を狙っているか
    bool mHasCorpseTarget = false;
    // 狙っている死体の位置
    Vector3 mCorpseTargetPosition{};
    // 死体へ向かう速度
    float mCorpseMoveSpeed = 5.0f;
    // 食事を始める距離
    float mCorpseEatRange = 2.0f;
    // 食事時間
    float mCorpseEatDuration = 3.0f;
    // 食事タイマー
    float mCorpseEatTimer = 0.0f;
    // 食事完了通知
    bool mCorpseEatFinished = false;
    // 食事後のクールタイム
    float mCorpseHuntCooldown = 5.0f;
    float mCorpseHuntCooldownTimer = 0.0f;

    // シールドの最大耐久値
    int mShieldMaxHP = 60;
    // シールドの現在耐久値
    int mShieldHP = 60;
    // スタン時間
    float mStunDuration = 8.0f;
    // スタンの残り時間
    float mStunTimer = 0.0f;
    // 食事前のシールド値を保存
    int mShieldBeforeEating = 0;

    /*チュートリアル中のボスのステータス*/

    bool isTutorial = false;

    int mTutorialMaxHp = 1;
    int mTutorialHp =0;

    /*今再生しているアニメーション*/
    int mPlayingAnimation = -1;

};