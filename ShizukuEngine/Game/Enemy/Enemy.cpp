#include "Enemy.h"

#include <cmath>
#include <algorithm>
#include <Windows.h>

// 初期化
void Enemy::Initialize(
	int model,
	int animation,
	const Vector3& position,
	Type type) {

	mModel = model;
	mAnimation = animation;
	mPosition = position;
	mType = type;

	mRotationY = 0.0f;

	mShotTimer = 0.0f;
	mBullets.clear();

	// 近距離攻撃の初期化
	mMeleeAttackTimer = 0.0f;
	mMeleeAttackThisFrame = false;

	// 敵の種類で移動速度を変更
	if (mType == Type::kChase) {

		mSpeed = 4.0f;
		mMaxHP = 1;
	}
	else if (mType == Type::kRanged) {

		mSpeed = 2.5f;
		mMaxHP = 1;
	}
	else if (mType == Type::kElite) {

		mSpeed = 4.0f;
		mMaxHP = 2;
	}

	// 現在のHPを最大HPに設定
	mHP = mMaxHP;

	// 死体の状態を初期化
	mCorpseAge = 0.0f;
	mCorpseState = CorpseState::kFresh;
}

// 更新
void Enemy::Update(const Vector3& playerPosition, float dt) {

	// 毎フレーム攻撃判定をリセット
	mMeleeAttackThisFrame = false;

	if (InvincibilityTimer > 0.0f) {
		InvincibilityTimer -= dt;
	}

	switch (mType) {

		// 近距離型
	case Type::kChase:

		UpdateChase(playerPosition, dt);
		break;

		// 遠距離型
	case Type::kRanged:

		UpdateRanged(playerPosition, dt);
		break;

		// エリート型
	case Type::kElite:

		UpdateChase(playerPosition, dt);
		break;
	}

	UpdateBullets(dt);
}

// 近距離型・エリート型の移動
void Enemy::UpdateChase(
	const Vector3& playerPosition,
	float dt) {

	float dx = playerPosition.x - mPosition.x;
	float dz = playerPosition.z - mPosition.z;

	float distance = std::sqrt(
		dx * dx + dz * dz
	);

	// 攻撃タイマー
	if (mMeleeAttackTimer > 0.0f) {
		mMeleeAttackTimer -= dt;
	}

	// プレイヤーの方向を向く
	if (distance > 0.001f) {

		float dirX = dx / distance;
		float dirZ = dz / distance;

		mRotationY = std::atan2(dirX, dirZ);

		// プレイヤーとの距離が1.0より遠ければ近づく
		const float stopDistance = 1.0f;

		if (distance > stopDistance) {

			float moveDistance = mSpeed * dt;

			moveDistance = std::min(
				moveDistance,
				distance - stopDistance
			);

			mPosition.x += dirX * moveDistance;
			mPosition.z += dirZ * moveDistance;
		}
	}

	// 攻撃範囲内なら攻撃
	if (distance <= mMeleeAttackRange &&
		mMeleeAttackTimer <= 0.0f) {

		mMeleeAttackThisFrame = true;

		mMeleeAttackTimer = mMeleeAttackInterval;
	}

	// フィールド外に出ないようにする
	mPosition.x = std::clamp(
		mPosition.x, -95.0f, 95.0f
	);

	mPosition.z = std::clamp(
		mPosition.z, -95.0f, 95.0f
	);
}

// 遠距離型の移動
void Enemy::UpdateRanged(
	const Vector3& playerPosition,
	float dt) {

	float dx = playerPosition.x - mPosition.x;
	float dz = playerPosition.z - mPosition.z;

	float distance = std::sqrt(dx * dx + dz * dz);

	if (distance > 0.001f) {

		float dirX = dx / distance;
		float dirZ = dz / distance;

		// プレイヤーの方向を向く
		mRotationY = std::atan2(dirX, dirZ);

		// 遠い場合は近づく
		if (distance > mKeepDistance + 3.0f) {

			mPosition.x += dirX * mSpeed * dt;
			mPosition.z += dirZ * mSpeed * dt;
		}

		// 近い場合は後退する
		else if (distance < mKeepDistance - 3.0f) {

			mPosition.x -= dirX * mSpeed * dt;
			mPosition.z -= dirZ * mSpeed * dt;
		}
	}

	// フィールド外に出ないようにする
	mPosition.x = std::clamp(mPosition.x, -95.0f, 95.0f);
	mPosition.z = std::clamp(mPosition.z, -95.0f, 95.0f);

	// 攻撃タイマー
	mShotTimer += dt;

	if (mShotTimer >= mShotInterval) {

		mShotTimer = 0.0f;

		Shot(playerPosition);
	}
}

// 弾の発射
void Enemy::Shot(const Vector3& playerPosition) {

	float dx = playerPosition.x - mPosition.x;
	float dz = playerPosition.z - mPosition.z;

	float distance = std::sqrt(dx * dx + dz * dz);

	if (distance <= 0.001f) {
		return;
	}

	Bullet bullet;

	bullet.position = mPosition;
	bullet.position.y = 1.0f;

	bullet.direction.x = dx / distance;
	bullet.direction.y = 0.0f;
	bullet.direction.z = dz / distance;

	bullet.speed = 15.0f;
	bullet.lifeTime = 5.0f;

	mBullets.push_back(bullet);
}

// 弾の更新
void Enemy::UpdateBullets(float dt) {

	for (Bullet& bullet : mBullets) {

		bullet.position.x +=
			bullet.direction.x * bullet.speed * dt;

		bullet.position.z +=
			bullet.direction.z * bullet.speed * dt;

		bullet.lifeTime -= dt;
	}

	// 寿命が切れた弾を削除
	mBullets.erase(
		std::remove_if(
			mBullets.begin(),
			mBullets.end(),
			[](const Bullet& bullet) {

				return bullet.lifeTime <= 0.0f;
			}
		),
		mBullets.end()
	);
}

// 描画
void Enemy::Draw(ShizukuEngine* engine) {

	// 敵の色
	Vector4 color = { 1.0f, 1.0f, 1.0f, 1.0f };

	if (mType == Type::kRanged) {
		color = { 0.4f, 0.4f, 1.0f, 1.0f };
	}
	else if (mType == Type::kElite) {
		color = { 0.8f, 0.25f, 1.0f, 1.0f };
	}

	// 敵の位置
	Vector3 drawPosition = mPosition;

	// 敵の回転
	Vector3 drawRotation = {
		0.0f,
		mRotationY,
		0.0f
	};

	// 死亡した場合
	if (IsDead()) {

		// X軸を90度回転させて横に倒す
		drawRotation.x = 3.14159265f / 2.0f;

		// 地面に近づける
		drawPosition.y = 0.3f;

		// 腐敗状態によって色を変更
		switch (mCorpseState) {
		case CorpseState::kFresh:
			break;

		case CorpseState::kDecaying:
			// 腐りかけ：黄土色
			color = { 0.65f, 0.55f, 0.25f, 1.0f };
			break;

		case CorpseState::kRotten:
			// 腐っている：暗い緑色
			color = { 0.25f, 0.40f, 0.20f, 1.0f };
			break;

		default:
			break;
		}
	}

	// 敵のモデルを描画
	engine->DrawSkinnedModel(
		mModel,
		mAnimation,
		drawPosition,
		drawRotation,
		{ 1.0f, 1.0f, 1.0f },
		color
	);

	if (!IsDead()) {
		engine->DrawSocketModel(
			mWeaponModel,
			mWeaponMatrix,
			{ 1,1,1,1 }, -1
		);
	}

	// 死亡した敵は弾を描画しない
	if (IsDead()) {
		return;
	}

	// 遠距離型の弾を描画
	for (const Bullet& bullet : mBullets) {

		engine->DrawSkinnedModel(
			mModel,
			mAnimation,
			bullet.position,
			{ 0.0f, 0.0f, 0.0f },
			{ 0.2f, 0.2f, 0.2f },
			{ 1.0f, 0.3f, 0.3f, 1.0f }
		);
	}
}

// ダメージを受ける
void Enemy::TakeDamage(int damage) {

	if (InvincibilityTimer <= 0.0f) {

		// HPが0なら何もしない
		if (IsDead()) {
			return;
		}

		// 0以下のダメージは受け付けない
		if (damage <= 0) {
			return;
		}

		// HPを減らす
		mHP -= damage;
		InvincibilityTimer = 0.5f;

		if (mHP <= 0) {

			mHP = 0;
			// 死亡した瞬間から腐敗時間を計測
			mCorpseAge = 0.0f;
			mCorpseState = CorpseState::kFresh;
			// 攻撃を停止
			mMeleeAttackThisFrame = false;
			// 残っている弾を削除
			mBullets.clear();
		}
	}
}
// プレイヤーの弾に当たったか判定
bool Enemy::CheckBulletHit(
	const Vector3& playerPosition,
	float playerRadius) {

	bool hit = false;

	mBullets.erase(
		std::remove_if(
			mBullets.begin(),
			mBullets.end(),
			[&](const Bullet& bullet) {

				float dx = bullet.position.x - playerPosition.x;

				float dz = bullet.position.z - playerPosition.z;

				float distance = std::sqrt(
					dx * dx + dz * dz
				);

				const float bulletRadius = 0.5f;

				if (distance <= playerRadius + bulletRadius) {

					hit = true;
					return true;
				}

				return false;
			}
		),
		mBullets.end()
	);

	return hit;
}

void Enemy::UpdateCorpse(float dt) {

	// 生きている敵は更新しない
	if (!IsDead()) {
		return;
	}

	// 死亡してからの経過時間を増やす
	mCorpseAge += dt;

	// 10秒以上
	if (mCorpseAge >= mRottenTime) {

		mCorpseState = CorpseState::kRotten;
	}
	// 5秒以上
	else if (mCorpseAge >= mDecayingTime) {

		mCorpseState = CorpseState::kDecaying;
	}
	// 5秒未満
	else {

		mCorpseState = CorpseState::kFresh;
	}
}

int Enemy::GetCorpsePower() const {

	// 生きている敵は威力0
	if (!IsDead()) {
		return 0;
	}

	int power = 0;

	// 腐敗状態で威力を変更
	switch (mCorpseState) {

	case CorpseState::kFresh:

		// 腐っていない
		power = 3;
		break;

	case CorpseState::kDecaying:

		// 腐りかけ
		power = 2;
		break;

	case CorpseState::kRotten:

		// 腐っている
		power = 1;
		break;

	default:
		break;
	}

	// エリートは威力2倍
	if (mType == Type::kElite) {

		power *= 2;
	}

	return power;
}

float Enemy::GetCorpseSmellRange() const {

	if (!IsDead()) {
		return 0.0f;
	}

	switch (mCorpseState) {

	case CorpseState::kFresh:
		return 5.0f;

	case CorpseState::kDecaying:
		return 12.0f;

	case CorpseState::kRotten:
		return 20.0f;
	}

	return 0.0f;
}