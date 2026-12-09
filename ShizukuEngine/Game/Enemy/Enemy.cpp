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
	mIsShotWarning = false;
	mShotTargetPosition = position;
	mBullets.clear();

	// 近距離攻撃の初期化
	mMeleeAttackTimer = 0.0f;
	mMeleeAttackThisFrame = false;

	// 攻撃準備の初期化
	mMeleeWaitTimer = 0.0f;
	mIsPreparingMelee = false;

	// アニメーションの状態を初期化
	mPlayingAnimation = -1;
	mIsMoving = false;
	mAttackMotionTimer = 0.0f;

	// 敵の種類で移動速度を変更
	if (mType == Type::kChase) {

		mSpeed = 4.0f;
		mMaxHP = 8;
	}
	else if (mType == Type::kRanged) {

		mSpeed = 2.5f;
		mMaxHP = 8;
	}
	else if (mType == Type::kElite) {

		mSpeed = 4.0f;
		mMaxHP = 16;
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

	// 攻撃モーションの表示時間を減らす
	if (mAttackMotionTimer > 0.0f) {
		mAttackMotionTimer -= dt;
	}

	// 移動したかを調べるために更新前の位置を保存
	Vector3 prevPosition = mPosition;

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

	// 位置が変わっていれば移動中
	float movedX = mPosition.x - prevPosition.x;
	float movedZ = mPosition.z - prevPosition.z;
	mIsMoving = (movedX * movedX + movedZ * movedZ) > 0.000001f;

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

	// 攻撃クールタイム更新
	if (mMeleeAttackTimer > 0.0f) {
		mMeleeAttackTimer -= dt;

		if (mMeleeAttackTimer < 0.0f) {
			mMeleeAttackTimer = 0.0f;
		}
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

	// 移動後の距離を計算
	dx = playerPosition.x - mPosition.x;
	dz = playerPosition.z - mPosition.z;

	distance = std::sqrt(
		dx * dx + dz * dz
	);

	// 攻撃範囲から出たら準備を中断
	if (distance > mMeleeAttackRange) {

		mIsPreparingMelee = false;
		mMeleeWaitTimer = 0.0f;
	}
	else {

		// 攻撃準備中
		if (mIsPreparingMelee) {

			// 準備時間を減らす
			mMeleeWaitTimer -= dt;

			// 0.5秒経過したら攻撃
			if (mMeleeWaitTimer <= 0.0f) {

				// 攻撃判定を発生
				mMeleeAttackThisFrame = true;

				// 準備状態を終了
				mIsPreparingMelee = false;
				mMeleeWaitTimer = 0.0f;

				// 次の攻撃までのクールタイム
				mMeleeAttackTimer = mMeleeAttackInterval;

				// 攻撃後もしばらく攻撃モーションを見せる
				mAttackMotionTimer = mAttackMotionTime;
			}
		}
		// 攻撃準備を開始
		else if (mMeleeAttackTimer <= 0.0f) {

			mIsPreparingMelee = true;

			// 0.5秒の準備時間を設定
			mMeleeWaitTimer = mMeleeWaitTime;
		}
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

	// 攻撃タイマー更新
	mShotTimer += dt;

	// 予測線を表示する開始時間
	float warningStartTime = mShotInterval - mShotWarningTime;

	warningStartTime = std::max(
		0.0f,
		warningStartTime
	);

	// 射撃準備開始
	if (!mIsShotWarning &&
		mShotTimer >= warningStartTime) {

		// プレイヤーの現在位置を固定
		mShotTargetPosition = playerPosition;

		// 予測線表示開始
		mIsShotWarning = true;
	}

	// 射撃する
	if (mShotTimer >= mShotInterval) {

		mShotTimer = 0.0f;

		// 固定した目標位置へ発射
		Shot(mShotTargetPosition);

		// 撃った後もしばらく攻撃モーションを見せる
		mAttackMotionTimer = mAttackMotionTime;

		// 予測線を消す
		mIsShotWarning = false;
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

void Enemy::DrawShotWarning(ShizukuEngine* engine) {

	// 遠距離型以外は表示しない
	if (mType != Type::kRanged) {
		return;
	}

	// 予測線表示中でなければ何もしない
	if (!mIsShotWarning || IsDead()) {
		return;
	}

	// 敵の位置
	Vector3 start = mPosition;
	start.y = 0.2f;

	// 固定した目標への方向
	float dx = mShotTargetPosition.x - mPosition.x;
	float dz = mShotTargetPosition.z - mPosition.z;

	float distance = std::sqrt(
		dx * dx + dz * dz
	);

	if (distance <= 0.001f) {
		return;
	}

	float dirX = dx / distance;
	float dirZ = dz / distance;

	// 弾の進行方向を30の長さで表示
	const float lineLength = 60.0f;

	Vector3 end = {
		start.x + dirX * lineLength,
		start.y,
		start.z + dirZ * lineLength
	};

	// 赤い予測線
	Vector4 color = {
		1.0f, 0.2f, 0.1f, 1.0f
	};

	engine->DrawLine(start, end, color);
}

// 描画
void Enemy::Draw(ShizukuEngine* engine) {

	// 遠距離攻撃の予測線
	DrawShotWarning(engine);

	// 敵の色
	Vector4 color = { 1.0f, 1.0f, 1.0f, 1.0f };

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

		// 死体の高さを調整
		drawPosition.y = 0.0f;

		switch (mCorpseState) {

			// 腐敗していない：モデル本来の色
		case CorpseState::kFresh:
			color = { 1.0f, 1.0f, 1.0f, 1.0f };
			break;

			// 腐りかけ：紫色
		case CorpseState::kDecaying:
			color = { 0.5f, 0.2f, 0.7f, 1.0f };
			break;

			// 完全に腐った：黒色
		case CorpseState::kRotten:
			color = { 0.1f, 0.1f, 0.1f, 1.0f };
			break;

		default:
			break;
		}

		// 死体モデルが設定されていれば描画
		if (mCorpseModel >= 0) {

			engine->DrawModel(
				mCorpseModel,
				drawPosition,
				drawRotation,
				{ 1.0f, 1.0f, 1.0f },
				color
			);

			return;
		}
	}

	int nextAnimation = mIdleAnimation;
	bool isLoop = true;

	if (!IsDead()) {

		/*移動中*/
		if (mIsMoving) {
			nextAnimation = mRunAnimation;
			isLoop = true;
		}

		/*攻撃準備中（遠距離は予測線表示中）と攻撃した直後*/
		if ((mIsPreparingMelee || mIsShotWarning || mAttackMotionTimer > 0.0f) && mAttackAnimation >= 0) {
			nextAnimation = mAttackAnimation;
			isLoop = false;
		}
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

	/*死体のモデルがある場合は倒されたら死体のモデルに切り替える*/
	if (IsDead() && mCorpseModel >= 0) {

		// 死体のモデルは最初から倒れているので、横に倒さず地面に置く
		engine->DrawModel(
			mCorpseModel,
			mPosition,
			{ 0.0f, mRotationY, 0.0f },
			{ 1.0f, 1.0f, 1.0f },
			color
		);
	}
	else {

		// 敵のモデルを描画
		engine->DrawSkinnedModel(
			mModel,
			mAnimation,
			drawPosition,
			drawRotation,
			{ 1.0f, 1.0f, 1.0f },
			color
		);
	}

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
	if (mType == Type::kRanged && mBulletModel >= 0) {

		for (const Bullet& bullet : mBullets) {

			// 弾の回転
			Vector3 bulletRotation = {
				0.0f,
				std::atan2(
					bullet.direction.x,
					bullet.direction.z
				),
				0.0f
			};

			// 弾の大きさ
			Vector3 bulletScale = {
				1.5f,
				1.5f,
				1.5f
			};

			// 弾の3Dモデルを描画
			engine->DrawModel(
				mBulletModel,
				bullet.position,
				bulletRotation,
				bulletScale,
				{ 1.0f, 1.0f, 1.0f, 1.0f }
			);
		}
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
		InvincibilityTimer = 1.0f;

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

				const float bulletRadius = 0.2f;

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

		corrosion = true;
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
		power = 10;
		break;

	case CorpseState::kDecaying:

		// 腐りかけ
		power = 5;
		break;

	case CorpseState::kRotten:

		// 腐っている
		power = 3;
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