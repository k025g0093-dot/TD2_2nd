#pragma once

#include "../../ShizukuEngine/ShizukuEngine.h"
#include <vector>

class Enemy
{
public:

	// 敵の種類
	enum class Type {
		kChase,   // 近距離型
		kRanged,  // 遠距離型
		kElite    // エリート型
	};

	// 死体の腐敗状態
	enum class CorpseState {
		kFresh,       // 腐っていない
		kDecaying,    // 腐りかけ
		kRotten       // 腐っている
	};

	// 弾
	struct Bullet {
		Vector3 position{};
		Vector3 direction{};
		float speed = 15.0f;
		float lifeTime = 5.0f;
	};

public:

	void Initialize(
		int model,
		int animation,
		const Vector3& position,
		Type type = Type::kChase
	);

	void Update(const Vector3& playerPosition, float dt);

	void Draw(ShizukuEngine* engine);

	float GetCollisionRadius() const { return 1.2f; }
	const Vector3& GetPosition() const { return mPosition; }

	// 現在のHP
	int GetHP() const {
		return mHP;
	}

	// 最大HP
	int GetMaxHP() const {
		return mMaxHP;
	}

	// ダメージを受ける
	void TakeDamage(int damage);

	// HPが0か確認
	bool IsDead() const {
		return mHP <= 0;
	}

	// 死体の腐敗状態を取得
	CorpseState GetCorpseState() const {
		return mCorpseState;
	}

	// 死後の経過時間を取得
	float GetCorpseAge() const {
		return mCorpseAge;
	}

	// 死体の時間と腐敗状態を更新
	void UpdateCorpse(float dt);

	// 玉に変換するときの威力
	int GetCorpsePower() const;

	// 死体の臭いの探知範囲
	float GetCorpseSmellRange() const;

	// 敵の位置を変更
	void SetPosition(const Vector3& position) {
		mPosition = position;
	}

	float GetRotY()const { return mRotationY; }

	// 敵の種類を取得
	Type GetType() const {
		return mType;
	}

	// このフレームに近距離攻撃をしたか
	bool IsMeleeAttackThisFrame() const {
		return mMeleeAttackThisFrame;
	}

	// 近距離攻撃の範囲
	float GetMeleeAttackRange() const {
		return mMeleeAttackRange;
	}

	// 遠距離の弾の当たり判定
	bool CheckBulletHit(
		const Vector3& playerPosition,
		float playerRadius
	);


	void SetWaeponModel(int model) { mWeaponModel = model; }
	void SetSocktMatrix(Matrix4x4 mat) { mWeaponMatrix = mat; }
	void SetBulletModel(int model) { mBulletModel = model; }

	/*アニメーションの種類に応じたセッター*/
	void SetIdleAnimation(int animation) { mIdleAnimation = animation; }
	void SetRunAnimation(int animation) { mRunAnimation = animation; }
	void SetAttackAnimation(int animation) { mAttackAnimation = animation; }

	/*倒されたときに表示する死体のモデル*/
	void SetCorpseModel(int model) { mCorpseModel = model; }

	/*この敵が使っているアニメーター（削除するときに解放する）*/
	int GetAnimator() const { return mAnimation; }

	bool GetCorrosoin()const { return corrosion; }

	// 死体モデルを設定
	void SetCorpseModel(int model) {
		mCorpseModel = model;
	}

private:

	// 近距離型・エリート型
	void UpdateChase(
		const Vector3& playerPosition,
		float dt
	);

	// 遠距離型
	void UpdateRanged(
		const Vector3& playerPosition,
		float dt
	);

  // 遠距離攻撃の予測線
  void DrawShotWarning(ShizukuEngine* engine);

  // 弾の発射
  void Shot(const Vector3& playerPosition);

	// 弾の更新
	void UpdateBullets(float dt);

private:

	int mModel = -1;
	int mAnimation = -1;
	int mWeaponModel = -1;

	int mBulletModel = -1;

	Vector3 mPosition{};

	float mRotationY = 0.0f;

	Type mType = Type::kChase;

	// 移動速度
	float mSpeed = 4.0f;

	// 遠距離型の設定
	float mKeepDistance = 10.0f;

	float mShotInterval = 4.0f;
	float mShotTimer = 0.0f;

	// 射撃前の予測線表示時間
	float mShotWarningTime = 0.8f;
	// 射撃予測中かどうか
	bool mIsShotWarning = false;
	// 射撃する方向の目標位置
	Vector3 mShotTargetPosition{};

	// 近距離攻撃
	float mMeleeAttackRange = 2.5f;

	// 攻撃間隔
	float mMeleeAttackInterval = 1.5f;
	float mMeleeAttackTimer = 0.0f;

	// 攻撃するまでの準備時間
	float mMeleeWaitTime = 0.5f;

	// 攻撃準備のタイマー
	float mMeleeWaitTimer = 0.0f;

	// 攻撃準備中かどうか
	bool mIsPreparingMelee = false;

	// 今のフレームで攻撃したか
	bool mMeleeAttackThisFrame = false;

	//無敵時間
	float InvincibilityTimer = 0.0f;

	// 弾の管理
	std::vector<Bullet> mBullets;

	// HP
	int mHP = 0;
	int mMaxHP = 0;

	// 死体の状態
	CorpseState mCorpseState = CorpseState::kFresh;

	// 死亡してからの経過時間
	float mCorpseAge = 0.0f;

	// 腐り始める時間
	float mDecayingTime = 5.0f;

	// 完全に腐る時間
	float mRottenTime = 10.0f;

	/*ソケット式行列*/
	Matrix4x4 mWeaponMatrix = {
		1,0,0,0,
		0,1,0,0,
		0,0,1,0,
		0,0,0,1
	};

	bool corrosion = false;

	// 死体専用モデル
	int mCorpseModel = -1;
	/*アニメーションの番号*/
	int mIdleAnimation = -1;
	int mRunAnimation = -1;
	int mAttackAnimation = -1;

	/*死体のモデル*/
	int mCorpseModel = -1;

	/*今再生しているアニメーション*/
	int mPlayingAnimation = -1;

	/*このフレームで移動したか*/
	bool mIsMoving = false;

	/*攻撃した後に攻撃モーションを見せる時間*/
	float mAttackMotionTime = 0.6f;
	float mAttackMotionTimer = 0.0f;

};