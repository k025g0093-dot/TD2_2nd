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

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

	bool IsClear()const { return isClear; }

	bool IsTitle()const { return isTitle; }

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

	void UpdatePoseMode();

	/*武器の持ち方調整用GUI（Drawの中で呼ぶ）*/
	void DrawHoldGUI();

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

	//素材（モデルど）int型で指定(初期値は-1に設定することで変なのを読まなくなります)

	int field = 0;
	int player = 0;
	int dancce = 0;
	int playerAttack = 0;
	int weapon = 0;
	int mRighitHandBoneIndex = 0;

	int enemy = 0;
	int enemyAnimation = 0;

	int eliteModel = 0;
	int eliteAnimation = 0;

	int bossModel = 0;
	int bossAnimation = 0;

	/*ポーズ中の背景で使用するもの*/
	int poseUI = 0;
	int poseBackground = 0;
	int poseSelectUI = 0;


	//ゲームの状態
	bool isFinished = false;
	bool isClear = false;
	bool isTitle = false;
	bool isPoseMode = false;

	/*ソケット式ワールドマトリックス*/
	
	Vector3 mIdolHoldPos = { 0, 0.18f, 0.21f };
	Vector3 mIdolHoldRot = { -1.6f, 0, 0 };
	Vector3 mIdolHoldScale = { 1.0f, 1.0f, 1.0f };

	Vector3 mAttackHoldPos = { 0, 0, 0 };
	Vector3 mAttackHoldRot = { 0, 0, 0 };
	Vector3 mAttackHoldScale = { 1.0f, 1.0f, 1.0f };

	Matrix4x4 mPlayerSocketMatrix{};

	Vector2 mPauseCursorPos = { 150,215 };
	Vector2 mPauseCursorScale = { 300,100 };
	PouseMode pouseMode = PouseMode::kPlay;
	int mSelectIndex = 0;
	int mMaxSelectIndex = 3;
	float mSelectAlpha = 0.7f;
	float mAlphaSpeed = 0.012f;
};

