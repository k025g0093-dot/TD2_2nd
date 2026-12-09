#pragma once
#include "PlayerCommand.h"

class ShizukuEngine;

class Player
{
public:

	void Initialize(int model, int animation, int weapon, const Vector3& position);

	void Update(const PlayerCommand& cmd, float yaw, float dt);

	void Draw(ShizukuEngine* engine);

	void SetAnimation(int animation);

	void SetAttackAnimation(int animation) { mAttackAnimation = animation; }
	void SetIdleAnimation(int animation) { mIdleAnimation = animation; }
	void SetDodgeAnimation(int animation) { mDodgeAnimation = animation; }
	void SetRunAnimation(int animation) { mRunAnimation = animation; }
	void SetHealAnimation(int animation) { mHealAnimation = animation; }
	void SetBuryAnimation(int animation) { mBuryAnimation = animation; }

	/*死体を埋めたときに呼ぶ（埋めるモーションを流す）*/
	void StartBury() { mBuryTimer = mBuryDuration; }

	bool IsAttaking() const { return mIsAttacking; }

	bool IsDodging() const { return mIsDodging; }

	const Vector3& GetPosition() const { return mPosition; }
	const Vector3& GetScale()const { return mScale; }
	const Vector3& GetRotation()const { return mRotation; }
	const Vector3& GetDodgeDirection() const { return mDodgeDirection; }
	float GetRotationY() const { return mRotationY; }
	int GetModel() const { return mModel; }
	bool IsShotThisFrame() const { return mShotThisFrame; }

	// 攻撃を開始したフレームか
	bool IsAttackThisFrame() const { return mAttackThisFrame; }
	// 攻撃範囲
	float GetAttackRange() const { return mAttackRange; }
	// 扇形の半角
	float GetAttackHalfAngle() const { return mAttackHalfAngle; }

	// 現在のHP
	int GetHP() const { return mHP; }
	// 最大HP
	int GetMaxHP() const { return mMaxHP; }
	// チュートリアルように使用するセッター
	void SetHP(int hp) { mHP = hp; }
	// 残り回復回数
	int GetHealCount() const { return mHealCount; }
	// 死亡判定
	bool IsDead() const { return mHP <= 0; }
	// ダメージを受ける
	bool TakeDamage(int damage);

	void SetRighitHandBoneIndex(int index) { mRighitHandBoneIndex = index; }
	void SetWeaponMatrix(Matrix4x4 mat) { mWeaponMatrix = mat; }

private:

	/*モデル本体と、アニメーションの初期化*/
	int mModel = -1;
	int mAnimation = -1;
	int mIdleAnimation = -1;
	int mAttackAnimation = -1;
	int mDodgeAnimation = -1;
	int mRunAnimation = -1;
	int mHealAnimation = -1;
	int mBuryAnimation = -1;

	/*ソケット式*/
	int mWaponModel = -1;
	int mRighitHandBoneIndex = -1;

	Vector3 mPosition{};
	Vector3 mScale{};
	Vector3 mRotation{};
	float mRotationY = 0.0f;

	float mSpeed = 10.0f;
	float mFireInterval = 0.1f;
	float mFireTimer = 0.0f;
	bool mShotThisFrame = false;

	// 回避
	bool mIsMove = false;
	bool mIsDodging = false;
	bool mPrevDodgeButton = false;

	Vector3 mDodgeDirection{};

	float mDodgeSpeed = 30.0f;
	float mDodgeDuration = 0.15f;
	float mDodgeTimer = 0.0f;

	float mDodgeCooldown = 0.5f;
	float mDodgeCooldownTimer = 0.0f;

	// 攻撃
	bool mPrevAttackButton = false;
	bool mAttackThisFrame = false;
	bool mIsAttacking = false;

	// 攻撃中の移動速度倍率
	float mAttackMoveRate = 0.3f;

	// 攻撃距離
	float mAttackRange = 5.0f;

	// 攻撃中の停止時間
	float mAttackDuration = 1.0f;
	float mAttackTimer = 0.0f;

	// 攻撃のクールタイム
	float mAttackCooldown = 0.8f;
	float mAttackCooldownTimer = 0.0f;

	// 攻撃アニメーション再生中か
	bool mAttackAnimationPlaying = false;

	// 正面から左右60度ずつ
	float mAttackHalfAngle = 3.14159265f / 3.0f;

	//回避中に点滅させるための速度関係
	float mAvoidanceFlashingSpeed = 0.032f;

	//攻撃を食らったときに点滅するように
	float mDamageEffects = 0.12f;

	//α値の設定
	float mAlpha = 1.0f;

	static constexpr float kFieldHalf = 30.0f; // 壁の内側が ±100、自機の半径ぶん内側

	Matrix4x4 mWeaponMatrix = {
		1,0,0,0,
		0,1,0,0,
		0,0,1,0,
		0,0,0,1
	};

	// プレイヤーのHP
	int mHP = 100;
	int mMaxHP = 100;
	// 回復できる回数
	int mHealCount = 3;
	// 1回の回復量
	int mHealAmount = 60;
	// 回復中かどうか
	bool mIsHealing = false;
	// 回復に必要な時間
	float mHealDuration = 0.8f;
	// 回復時間を管理するタイマー
	float mHealTimer = 0.0f;

	// ダメージ後の無敵時間
	float mInvincibleTimer = 0.0f;
	float mInvincibleTime = 1.0f;


	/*今再生しているアニメーション*/
	int mPlayingAnimation = -1;

	/*埋めるモーションを流す時間*/
	float mBuryDuration = 1.0f;
	float mBuryTimer = 0.0f;
};

