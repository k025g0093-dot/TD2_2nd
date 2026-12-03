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

	// HPの初期化
	mHP = mMaxHP;
	mInvincibleTimer = 0.0f;

}

void Player::Update(const PlayerCommand& cmd, float yaw, float dt) {

	// 無敵時間を更新
	if (mInvincibleTimer > 0.0f) {

		mInvincibleTimer -= dt;

		if (mInvincibleTimer < 0.0f) {
			mInvincibleTimer = 0.0f;
		}
	}

	// HPが0なら操作しない
	if (IsDead()) {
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

	mPrevAttackButton = cmd.isAttack;

	// 毎フレーム初期化
	mAttackThisFrame = false;

	// 回避中でなければ攻撃
	if (attackPressed && !mIsDodging) {

		// このフレームに攻撃判定を発生
		mAttackThisFrame = true;
	}

	// Bボタンを押した瞬間
	bool dodgePressed = cmd.isDodge && !mPrevDodgeButton;
	mPrevDodgeButton = cmd.isDodge;

	// 回避開始
	if (dodgePressed && !mIsDodging && mDodgeCooldownTimer <= 0.0f) {

		mIsDodging = true;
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

		if (mDodgeTimer <= 0.0f) {
			mIsDodging = false;
			mDodgeTimer = 0.0f;
		}
	}
	else {
		// 通常移動
		Vector3 worldMove{};
		worldMove.x = (std::sin(yaw)) * cmd.move.z + (std::cos(yaw)) * cmd.move.x;
		worldMove.y = mPosition.y;
		worldMove.z = (std::cos(yaw)) * cmd.move.z - (std::sin(yaw)) * cmd.move.x;

		mPosition += worldMove * (mSpeed * dt);
	}

	mPosition.x = std::clamp(mPosition.x, -kFieldHalf, kFieldHalf);
	mPosition.z = std::clamp(mPosition.z, -kFieldHalf, kFieldHalf);

}

void Player::Draw(ShizukuEngine* engine) {


	if (mPrevAttackButton) {
		engine->ChangeAnimation(mAnimation, mAttackAnimation, false);
	}
	
	if (engine->IsAnimationFinished(mAnimation)) {
		engine->ChangeAnimation(mAnimation, mIdleAnimation, true);
		mPrevAttackButton = false;
	}

	engine->DrawSkinnedModel(
		mModel,
		mAnimation,
		mPosition,
		{ 0.0f, mRotationY, 0.0f },
		mScale,
		{ 1.0f, 1.0f, 1.0f, 1.0f }
	);

	engine->DrawSocketModel(
		mWaponModel,
		mWeaponMatrix,
		{ 1.0f, 1.0f, 1.0f, 1.0f },-1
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

	// HPを減らす
	mHP -= damage;

	if (mHP < 0) {
		mHP = 0;
	}

	// 1秒間無敵
	mInvincibleTimer = mInvincibleTime;

	return true;
}