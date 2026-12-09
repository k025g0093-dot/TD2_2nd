#include "Player.h"
#include "../../ShizukuEngine/ShizukuEngine.h"
#include <algorithm>
#include <cmath>

void Player::Initialize(int model, int animation, int weapon, const Vector3& position) {

	mModel = model;
	mAnimation = animation;
	mPosition = position;
	mWaponModel = weapon;
	mScale = { 1,1,1 };

	// 回避の初期化
	mIsDodging = false;
	mPrevDodgeButton = false;

	mDodgeDirection = Vector3{};
	mDodgeTimer = 0.0f;
	mDodgeCooldownTimer = 0.0f;

	// 攻撃の初期化
	mPrevAttackButton = false;
	mAttackThisFrame = false;
	mIsAttacking = false;
	mAttackTimer = 0.0f;
	mAttackCooldownTimer = 0.0f;
	mAttackAnimationPlaying = false;

	// HPの初期化
	mHP = mMaxHP;
	mInvincibleTimer = 0.0f;

	// 回復回数を初期化
	mHealCount = 3;
	// 回復状態を初期化
	mIsHealing = false;
	mHealTimer = 0.0f;

}

void Player::Update(const PlayerCommand& cmd, float yaw, float dt) {

	// 無敵時間を更新
	if (mInvincibleTimer > 0.0f) {

		mInvincibleTimer -= dt;
		mAlpha -= mDamageEffects;
		if (mAlpha < 0.6f || mAlpha>1.0f) {
			mDamageEffects *= -1;
		}

		if (mInvincibleTimer < 0.0f) {
			mAlpha = 1.0f;
			mInvincibleTimer = 0.0f;
		}
	}

	// 埋めるモーションの時間を減らす
	if (mBuryTimer > 0.0f) {
		mBuryTimer -= dt;
	}

	// HPが0なら操作しない
	if (IsDead()) {
		mAttackThisFrame = false;
		return;
	}

	// 回復処理
	if (mIsHealing) {

		// 回復時間を減らす
		mHealTimer -= dt;

		// 回復時間が終了したら
		if (mHealTimer <= 0.0f) {

			mHealTimer = 0.0f;
			mIsHealing = false;

			// HPを5回復する
			mHP = std::min(
				mHP + mHealAmount,
				mMaxHP
			);

			// 回復回数を1減らす
			mHealCount--;
		}

		// 回復中は攻撃判定を発生させない
		mAttackThisFrame = false;

		return;
	}

	if (cmd.isHeal &&
		mHealCount > 0 &&
		mHP < mMaxHP &&
		!mIsAttacking &&
		!mIsDodging) {

		// 回復開始
		mIsHealing = true;

		// 回復タイマーをセット
		mHealTimer = mHealDuration;

		// 攻撃判定を発生させない
		mAttackThisFrame = false;

		return;
	}

	// プレイヤーの向き
	mRotationY = yaw;

	// クールタイム更新
	if (mDodgeCooldownTimer > 0.0f) {
		mDodgeCooldownTimer -= dt;
	}

	// Aボタンを押した瞬間を取得
	bool attackPressed = cmd.isAttack && !mPrevAttackButton;
	if (attackPressed) {
		mIsAttacking = true;
	}
	mPrevAttackButton = cmd.isAttack;

	// 毎フレーム初期化
	mAttackThisFrame = false;

	// Bボタンを押した瞬間
	bool dodgePressed = cmd.isDodge && !mPrevDodgeButton;
	mPrevDodgeButton = cmd.isDodge;

	// 攻撃クールタイム更新
	if (mAttackCooldownTimer > 0.0f) {

		mAttackCooldownTimer -= dt;

		if (mAttackCooldownTimer < 0.0f) {
			mAttackCooldownTimer = 0.0f;
		}
	}

	// 攻撃中
	if (mIsAttacking) {

		mAttackTimer -= dt;

		if (mAttackTimer <= 0.0f) {

			mAttackTimer = 0.0f;
			mIsAttacking = false;
		}
	}

	// 攻撃開始
	if (attackPressed &&
		!mIsDodging &&
		mAttackCooldownTimer <= 0.0f) {

		// 攻撃中にする
		mIsAttacking = true;
		// 攻撃時間
		mAttackTimer = mAttackDuration;
		// クールタイム開始
		mAttackCooldownTimer = mAttackCooldown;
		// 攻撃した瞬間だけ当たり判定
		mAttackThisFrame = true;
	}

	// 回避開始
	if (dodgePressed && !mIsDodging && !mIsAttacking && mDodgeCooldownTimer <= 0.0f) {

		mIsDodging = true;
		mAlpha = 0.5f;
		mDodgeTimer = mDodgeDuration;
		mDodgeCooldownTimer = mDodgeCooldown;

		// 左スティック入力
		Vector3 dodgeMove = cmd.move;
		// 入力がない場合は後ろに回避
		if (dodgeMove.Length() < 0.2f) {
			dodgeMove = Vector3{ 0.0f, 0.0f, -1.0f };
		}

		// 方向を正規化
		dodgeMove = dodgeMove.Normalized();

		// カメラの向きを反映
		mDodgeDirection.x =
			std::sin(yaw) * dodgeMove.z +
			std::cos(yaw) * dodgeMove.x;

		mDodgeDirection.y = 0.0f;

		mDodgeDirection.z =
			std::cos(yaw) * dodgeMove.z -
			std::sin(yaw) * dodgeMove.x;
	}

	// 回避中
	if (mIsDodging) {
		mPosition += mDodgeDirection * (mDodgeSpeed * dt);

		mDodgeTimer -= dt;

		mAlpha += mAvoidanceFlashingSpeed;

		if (mDodgeTimer <= 0.0f) {
			mIsDodging = false;
			mAlpha = 1.0f;
			mDodgeTimer = 0.0f;
		}
	}
	else {


		// 通常移動
		Vector3 worldMove{};
		worldMove.x = (std::sin(yaw)) * cmd.move.z + (std::cos(yaw)) * cmd.move.x;
		worldMove.y = mPosition.y;
		worldMove.z = (std::cos(yaw)) * cmd.move.z - (std::sin(yaw)) * cmd.move.x;

		// 通常時は100%
		float moveRate = 1.0f;

		// 攻撃中だけ移動速度を下げる
		if (mIsAttacking) {
			moveRate = mAttackMoveRate;
		}

		// 倍率をかけて移動
		mPosition += worldMove * (mSpeed * moveRate * dt);
	}

	if (!mIsDodging && !mIsAttacking && !mIsHealing&&
		cmd.move.Length()>0.0f
		) {
		mIsMove = true;
	}
	else {
		mIsMove = false;
	}

	mPosition.x = std::clamp(mPosition.x, -kFieldHalf, kFieldHalf);
	mPosition.z = std::clamp(mPosition.z, -kFieldHalf, kFieldHalf);

}

void Player::Draw(ShizukuEngine* engine) {

	int nextAnimation = mIdleAnimation;
	bool isLoop = true;

	if (mIsMove&&!mIsAttacking &&!mIsDodging) {
		nextAnimation = mRunAnimation;
		isLoop = true;
	}

	if (mIsAttacking &&!mIsDodging) {
		nextAnimation = mAttackAnimation;
		isLoop = false;
		mPrevAttackButton = true;
	}

	if (mIsDodging &&!mIsAttacking) {
		nextAnimation = mDodgeAnimation;
		isLoop = false;
	}

	if (mIsHealing ) {
		nextAnimation = mHealAnimation;
		isLoop = false;
	}

	/*死体を埋めている間*/
	if (mBuryTimer > 0.0f) {
		nextAnimation = mBuryAnimation;
		isLoop = false;
	}


	/*流したいものが今と違うときだけ切り替える*/
	if (nextAnimation >= 0 && nextAnimation != mPlayingAnimation) {
		engine->ChangeAnimation(
			mAnimation,
			nextAnimation,
			isLoop
		);
		mPlayingAnimation = nextAnimation;
	}

	engine->DrawSkinnedModel(
		mModel,
		mAnimation,
		mPosition,
		{ 0.0f, mRotationY, 0.0f },
		mScale,
		{ 1.0f, 1.0f, 1.0f, mAlpha }
	);

	engine->DrawSocketModel(
		mWaponModel,
		mWeaponMatrix,
		{ 1.0f, 1.0f, 1.0f, 1.0f }, -1
	);
}

bool Player::TakeDamage(int damage) {

	if (IsDead()) {
		return false;
	}

	if (damage <= 0) {
		return false;
	}

	// 回避中は無敵
	if (mIsDodging) {
		return false;
	}

	// ダメージ後の無敵時間中
	if (mInvincibleTimer > 0.0f) {
		return false;
	}

	// 回復中はダメージを受けると回復が中断される
	if (mIsHealing) {

		// 回復を中断
		mIsHealing = false;

		// 回復タイマーをリセット
		mHealTimer = 0.0f;
	}

	// HPを減らす
	mHP -= damage;

	if (mHP < 0) {
		mHP = 0;
	}

	// 1秒間無敵
	mInvincibleTimer = mInvincibleTime;

	return true;
}