#pragma once
#include "IScene.h"
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"
#include "Player/Player.h"
#include "Player/PlayerInputMapper.h"
#include "Enemy/Enemy.h"
#include "Enemy/Boss.h"
#include "FollowCamera.h"

#include <vector>

class GameScene : public IScene
{

public:

	enum class PouseMode { 

		kPlay,
		kRetry,
		kTitle,
	};

	enum BossIntoro {
		kStart,
		kUpdate,
		kEnd,
	};

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

	bool IsClear()const { return isClear; }

	bool IsTitle()const { return isTitle; }

	bool IsPoseMode()const { return isPoseMode; }

	~GameScene();

private:
	void Run(float dt);

	// ザコ敵の出現
	void SpawnEnemy();

	// エリート敵の召喚
	void SpawnEliteEnemy();

	void AllCollision();

	void BossToPlayerCollision();

	void EnemyToEnemyCollision();

	void EnemyToPlayer();

	// プレイヤーの横振り攻撃
	void PlayerAttackCollision();

	// LBで死体を玉に変える
	void CollectCorpses();
	// 玉のホーミング・当たり判定
	void UpdateOrbs(float dt);

	// ボスの死体探知・食事の更新
	void UpdateBossCorpseBehavior(float dt);

	void UpdatePoseMode();

	/*武器の持ち方調整用GUI（Drawの中で呼ぶ）*/
	void DrawHoldGUI();

	void DrawAnimationLog();
	
	void IntorEvrent();

	void UpdateCamera();
	void UpdateBossIntro();
	void DrawEffect();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	Player mPlayer;
	PlayerInputMapper mInputMapper;

	FollowCamera mFollowCamera;

	Boss mBoss;
	std::vector<Enemy> mEnemies;

	// 死体から作る玉
	struct SoulOrb {
		Vector3 position{};
		// 回収した死体の数
		int corpseCount = 0;
		// 死体の状態と種類から計算した威力
		int power = 0;
		// 玉の半径
		float radius = 0.5f;
		// ボスを追尾しているか
		bool homing = false;
		// 地面から上昇しているか
		bool rising = true;
		// 玉が到達する高さ
		float targetHeight = 1.5f;
		// 玉の上昇速度
		float riseSpeed = 2.0f;
		// 爆発までの残り時間
		float lifeTimer = 10.0f;
		// 爆発中かどうか
		bool exploding = false;
		// 爆発の表示時間
		float explosionTimer = 0.0f;
		// 爆発範囲
		float explosionRadius = 3.0f;
		// この玉に対応する墓の位置
		Vector3 gravePosition{};
	};

	std::vector<SoulOrb> mOrbs;

	// LBの前フレームの状態
	bool mPrevCollectButton = false;

	// 敵の移動前の位置
	std::vector<Vector3> mEnemyOldPositions;

	float mSpawnTimer = 0.0f;
	float mSpawnInterval = 2.0f;
	int mSpawnCount = 0;
	static constexpr int kMaxEnemies = 20;

	// 遠距離敵の同時出現上限
	static constexpr int kMaxRangedEnemies = 3;

	//素材（モデルど）int型で指定(初期値は-1に設定することで変なのを読まなくなります)

	int mSkyDomeDarkModel = -1;

	int field = -1;
	
	/*プレイヤーのモデル、アニメーションの変数*/
	int player = -1;
	int playerIdol = -1;
	int playerAttack = -1;
	int playerDoged = -1;
	int playerRun = -1;
	int playerHealing = -1;
	int playerFill = -1;
	
	int mGraveModel = -1;

	int weapon = -1;
	int mRighitHandBoneIndex = -1;

	/*敵のアニメーションの番号（アニメーターは敵ごとに作る）*/
	int enemy = -1;
	int enemyIdle = -1;
	int enemyRun = -1;
	int enemyAttack = -1;
	int enemyCorpseModel = -1;

	int rangedModel = -1;
	int rangedIdle = -1;
	int rangedRun = -1;
	int rangedAttack = -1;
	int rangedCorpseModel = -1;

	int mEnemyBulletModel = -1;

	int eliteModel = -1;
	int eliteIdle = -1;
	int eliteRun = -1;
	int eliteAttack = -1;
	int eliteCorpseModel = -1;

	int bossModel = -1;
	int bossAnimation = -1;
	/*ボスの待機モーション（アニメーションの番号。bossAnimationはアニメーターの番号）*/
	int bossIdleAnimation = -1;
	/*ボスの攻撃モーション*/
	int bossJanpingAttck = -1;
	int bossSweepAttack = -1;
	int bossDashAttack = -1;
	int bossShockWaveAttack = -1;
	int bossRun = -1;
	int bossEat = -1;
	/*ボス周辺のモデル*/
	int bossBarria = -1;


	/*ポーズ中の背景で使用するもの*/
	int poseUI = -1;
	int poseBackground = -1;
	int poseSelectUI = -1;

	// 近距離敵の死体モデル
	int zakoCorpseModel = -1;
	// エリート敵の死体モデル
	int eliteCorpseModel = -1;
	// 遠距離敵の死体モデル
	int rangedCorpseModel = -1;

	//ゲームの状態
	bool isFinished = false;
	bool isClear = false;
	bool isTitle = false;
	bool isPoseMode = false;

	/*ソケット式ワールドマトリックス*/
	
	Vector3 mIdolHoldPos = { -0.03f, -0.020f, 0.03f };
	Vector3 mIdolHoldRot = { -0.120f, -1.8f,  0.27f };
	Vector3 mIdolHoldScale = { 1.0f, 1.0f, 1.0f };

	Vector3 mAttackHoldPos = { 0, 0, 0 };
	Vector3 mAttackHoldRot = { 0, 0, 0 };
	Vector3 mAttackHoldScale = { 1.0f, 1.0f, 1.0f };

	Matrix4x4 mPlayerSocketMatrix{};

	Vector2 mPauseCursorPos = { 150,215 };
	Vector2 mPauseCursorScale = { 300,100 };
	
	PouseMode pouseMode = PouseMode::kPlay;
	BossIntoro mBossIntor = BossIntoro::kStart;

	int mSelectIndex = 0;
	int mMaxSelectIndex = 3;
	float mSelectAlpha = 0.7f;
	float mAlphaSpeed = 0.012f;

	float mCinemaBarHeight = 0.0f;
	float mMaxCinemaBarHeight = 100.0f;
	bool isIntorEnd = false;
	bool isRiseStarted = false;

	float horizontalDistance = 3;
	float cutInDistance = 10;

	float cutinTimer = 0;
	float returnTimer = 1;
	float mDecayValue = 0.02f;
	float minRand = 0.0f;
	float maxRand = 2.0f;
};

