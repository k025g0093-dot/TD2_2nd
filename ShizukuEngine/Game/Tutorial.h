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

class Tutorial : public IScene
{

public:

	enum class PouseMode {

		kPlay,
		kRetry,
		kTitle,
	};

	enum class TutorialState {
		kMove,
		kCamereaMovement,
		kAvoidance,
		kRecovery,
		kAttackEnemy,
		kCorrosion,
		kAttackEliteEnemy,
		kCreatObres,
		kObresBomoer,
		kBossEat,
		kAttackBoss,
		kClear

	};

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

	bool IsTutorialEnd()const { return isTutorialEnd; }

	bool IsTitle()const { return isTitle; }

	/*ポーズでリトライを選んだか*/
	bool IsRetry()const { return isRetry; }

	~Tutorial();

private:
	void Run(float dt);

	// ザコ敵の出現
	void SpawnEnemy();

	// エリート敵の召喚
	void SpawnEliteEnemy();

	void AllCollision();

	void BossToPlayerCollision();

	void EnemyToEnemyCollision();

	// プレイヤーの横振り攻撃
	void PlayerAttackCollision();

	// LBで死体を玉に変える
	void CollectCorpses();
	// 玉のホーミング・当たり判定
	void UpdateOrbs(float dt);

	void UpdatePoseMode();

	/*武器の持ち方調整用GUI（Drawの中で呼ぶ）*/
	void DrawHoldGUI();

	void DrawAnimationLog();

	void DrawTutorialGaugeUI();

	/*チュートリアル中のUIの子更新と全体の更新*/
	void UpdateTutorial();

	void DrawTutorialUI();

	void UpdateBossCorpseBehavior(float dt);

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
		// 生成後、プレイヤーが一度玉から離れたか
		bool canLaunch = false;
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
	float mSpawnInterval = 3.0f;
	int mSpawnCount = 0;
	static constexpr int kMaxEnemies = 20;

	float mDt = 0.0f;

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

	int weapon = -1;
	int mRighitHandBoneIndex = -1;

	/*墓石のモデル*/
	int mGraveModel = -1;

	/*敵のアニメーションの番号（アニメーターは敵ごとに作る）*/
	int enemyModel = -1;
	int enemyIdle = -1;
	int enemyRun = -1;
	int enemyAttack = -1;
	int enemyCorpseModel = -1;
	int enemySkullModel = -1;
	int mBoneRighitIndex = -1;

	int mEnemyBulletModel = -1;

	int eliteModel = -1;
	int eliteIdle = -1;
	int eliteRun = -1;
	int eliteAttack = -1;
	int eliteCorpseModel = -1;

	int bossModel = -1;
	int bossAnimation = -1;
	int bossRun = -1;
	int bossEat = -1;


	/*ポーズ中の背景で使用するもの*/
	int poseUI = -1;
	int poseBackground = -1;
	int poseSelectUI = -1;

	/*チュートリアルで使用するゲージUI*/
	int tutorialGaugeUI = -1;

	/*チュートリアルUI*/

	std::array<int, 12> tutorialUI = { 0 };
	int tutorial1 = -1;
	int tutorial2 = -1;
	int tutorial3 = -1;
	int tutorial4 = -1;
	int tutorial5 = -1;
	int tutorial6 = -1;
	int tutorial7 = -1;
	int tutorial8 = -1;
	int tutorial9 = -1;
	int tutorial10 = -1;
	int tutorial11 = -1;
	int tutorial12 = -1;

	int uiIndex = 0;

	//ゲームの状態
	bool isFinished = false;
	bool isTutorialEnd = false;
	bool isTitle = false;
	bool isRetry = false;
	bool isPoseMode = false;

	/*ソケット式ワールドマトリックス*/

	Vector3 mIdolHoldPos = { -0.03f, -0.020f, 0.03f };
	Vector3 mIdolHoldRot = { -0.120f, -1.8f,  0.27f };
	Vector3 mIdolHoldScale = { 1.0f, 1.0f, 1.0f };

	Vector3 mAttackHoldPos = { 0, 0, 0 };
	Vector3 mAttackHoldRot = { 0, 0, 0 };
	Vector3 mAttackHoldScale = { 1.0f, 1.0f, 1.0f };

	Matrix4x4 mPlayerSocketMatrix{};

	/*敵のソケット式記述*/

	Vector3 mEnemtHoldPos = { -0.110, 0.10f, 0.03f };
	Vector3 mEnemylHoldRot = { -0.120f, -1.570f, -1.540 };
	Vector3 mEnemylHoldScale = { 1.0f, 1.0f, 1.0f };

	Matrix4x4 mEnemySocketMatrix{};

	Vector2 mPauseCursorPos = { 150,215 };
	Vector2 mPauseCursorScale = { 300,100 };
	PouseMode pouseMode = PouseMode::kPlay;
	int mSelectIndex = 0;
	int mMaxSelectIndex = 3;
	float mSelectAlpha = 0.7f;
	float mAlphaSpeed = 0.012f;


	/*チュートリアル中に表示されるゲージUI*/

	float mGaugeWidth = 0.0f;
	float mGaugeMax = 100.0f;
	float mGaugeDistance = 0.0f;
	TutorialState tutorialState = TutorialState::kMove;

	bool istutorialPheaseBossAttack = true;
	int mDodgingCount = 0;
	int mKillEnemyCount = 0;
	bool isCollectPressed = false;
	bool isActive = true;

	bool isBoomber = false;

	/*前のフレームで回避中だったか（回避を始めた瞬間だけ数えるため）*/
	bool mPrevDodging = false;

	/*死体を埋めて玉を作れたか*/
	bool isCreateOrb = false;

	bool isClear = false;
	/*チュートリアルをすべてクリアしたか*/
	bool isAllClear = false;

	Vector2 mGaugePos = { 200,135 };

};

