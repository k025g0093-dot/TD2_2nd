#include "Tutorial.h"
#include "../ShizukuEngine/Engine/Sound/AudioManager.h"

#include <cmath>
#include <cstdio>
#include <Windows.h>
#include <algorithm>
#ifdef USE_IMGUI
#include <imgui.h>
#endif

void Tutorial::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	AudioManager::GetInstance().Initialize();

	AudioManager::GetInstance().PlayBGM(
		AudioManager::BGM::kTutorial
	);

	//モデル読み込み
	field = mEngine->LoadModel("resources/Jimen/Jimen.fbx");
	mSkyDomeDarkModel = mEngine->LoadModel("resources/SkyDomeDark/SkyDomeDark.fbx");

	player = mEngine->LoadSkinnedModel("resources/PlayerKuro/PlayerIdle.fbx");
	playerIdol = mEngine->LoadAnimation("resources/PlayerKuro/PlayerIdle.fbx", player);
	playerIdol = mEngine->CreateAnimator(playerIdol);
	/*攻撃モーション*/
	playerAttack = mEngine->LoadAnimation("resources/PlayerKuro/PlayerAttack.fbx", player);
	playerDoged = mEngine->LoadAnimation("resources/PlayerKuro/PlayerDoged.fbx", player);
	playerRun = mEngine->LoadAnimation("resources/PlayerKuro/PlayerRun.fbx", player);
	playerHealing = mEngine->LoadAnimation("resources/PlayerKuro/PlayerHeal.fbx", player);
	playerFill = mEngine->LoadAnimation("resources/PlayerKuro/PlayerFill.fbx", player);


	weapon = mEngine->LoadModel("resources/Shovel/Shovel.fbx");

	mGraveModel = mEngine->LoadModel("resources/Gravestone/Gravestone.fbx");

	mEnemyBulletModel = mEngine->LoadModel("resources/Skull/Skull.fbx");

	mPlayer.Initialize(player, playerIdol, weapon, Vector3{ 0.0f,0.0f,0.0f });

	/*アニメーションの種類に応じてセッターでアニメーションを取得*/
	mPlayer.SetIdleAnimation(player);
	mPlayer.SetAttackAnimation(playerAttack);
	mPlayer.SetDodgeAnimation(playerDoged);
	mPlayer.SetRunAnimation(playerRun);
	mPlayer.SetHealAnimation(playerHealing);
	mPlayer.SetBuryAnimation(playerFill);


	/*武器などを持たせる時に使うもの*/
	mRighitHandBoneIndex = mEngine->GetBoneIndex(player, "rightHand");
	mPlayer.SetRighitHandBoneIndex(mRighitHandBoneIndex);

	mPlayerSocketMatrix = mEngine->GetSocketMatrix(
		mRighitHandBoneIndex, playerIdol,
		mIdolHoldPos, mIdolHoldRot, mIdolHoldScale,
		mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
	);

	// 敵
	enemyModel = mEngine->LoadSkinnedModel("resources/Zako/Zako.fbx");
	enemyIdle = mEngine->LoadAnimation("resources/Zako/Zako.fbx", enemyModel);
	enemyRun = mEngine->LoadAnimation("resources/Zako/ZakoRun.fbx", enemyModel);
	enemyAttack = mEngine->LoadAnimation("resources/Zako/ZakoAttack.fbx", enemyModel);
	enemyCorpseModel = mEngine->LoadModel("resources/Zako/ZakoShitai.fbx");

	enemySkullModel = mEngine->LoadModel("resources/Skull/Skull.fbx");

	// エリート敵
	eliteModel = mEngine->LoadSkinnedModel("resources/Elite/Elite.fbx");
	eliteIdle = mEngine->LoadAnimation("resources/Elite/Elite.fbx", eliteModel);
	eliteRun = mEngine->LoadAnimation("resources/Elite/EliteRun.fbx", eliteModel);
	eliteAttack = mEngine->LoadAnimation("resources/Elite/EliteAttack.fbx", eliteModel);
	eliteCorpseModel = mEngine->LoadModel("resources/Elite/EliteShitai.fbx");

	// ボス
	bossModel = mEngine->LoadSkinnedModel("resources/Boss/Boss.fbx");
	bossAnimation = mEngine->LoadAnimation("resources/Boss/Boss.fbx", bossModel);
	bossAnimation = mEngine->CreateAnimator(bossAnimation);
	bossRun = mEngine->LoadAnimation("resources/Boss/BossRun.fbx", bossModel);
	bossEat = mEngine->LoadAnimation("resources/Boss/BossEat.fbx", bossModel);


	/*チュートリアルのフラグをボス側にセット*/
	mBoss.SetFlagIsTutorial(true);
	mBoss.SetRunAnimation(bossRun);
	mBoss.SetEatAnimation(bossEat);

	mBoss.Initialize(bossModel, bossAnimation, { 5.0f, 0.0f, 5.0f });

	// ザコ敵の初期化（残っている敵のアニメーターを解放してから消す）
	for (const Enemy& enemy : mEnemies) {
		mEngine->ReleaseAnimator(enemy.GetAnimator());
	}
	mEnemies.clear();

	mOrbs.clear();
	mPrevCollectButton = false;

	mSpawnTimer = 0.0f;
	mSpawnCount = 0;


	/*チュートリアルで使用するUIの画像読み込み*/

	tutorial1 = mEngine->LoadTexture("resources/GameUI/Tutorial1.png");
	tutorial2 = mEngine->LoadTexture("resources/GameUI/Tutorial2.png");
	tutorial3 = mEngine->LoadTexture("resources/GameUI/Tutorial3.png");
	tutorial4 = mEngine->LoadTexture("resources/GameUI/Tutorial4.png");
	tutorial5 = mEngine->LoadTexture("resources/GameUI/Tutorial5.png");
	tutorial6 = mEngine->LoadTexture("resources/GameUI/Tutorial6.png");
	tutorial7 = mEngine->LoadTexture("resources/GameUI/Tutorial7.png");
	tutorial8 = mEngine->LoadTexture("resources/GameUI/Tutorial8.png");
	tutorial9 = mEngine->LoadTexture("resources/GameUI/Tutorial9.png");
	tutorial10 = mEngine->LoadTexture("resources/GameUI/Tutorial10.png");
	tutorial11 = mEngine->LoadTexture("resources/GameUI/Tutorial11.png");
	tutorial12 = mEngine->LoadTexture("resources/GameUI/Tutorial12.png");

	tutorialUI = {
		tutorial1,
		tutorial2,
		tutorial3,
		tutorial4,
		tutorial5,
		tutorial6,
		tutorial7,
		tutorial8,
		tutorial9,
		tutorial10,
		tutorial11,
		tutorial12
	};

	tutorialGaugeUI = mEngine->LoadTexture("resources/white1x1.png");

	/*ポーズ用のUI画像読み込み*/
	poseBackground = mEngine->LoadTexture("resources/white1x1.png");
	poseSelectUI = mEngine->LoadTexture("resources/white1x1.png");
	poseUI = mEngine->LoadTexture("resources/GameUI/GamePoseUI.png");

	/*カメラの初期化*/
	mFollowCamera.Initialize(mPlayer.GetPosition());
	mEngine->GetCamera().SetCameraRot(
		mFollowCamera.UpdateRotate({ 0,0,0 })
	);
	mEngine->GetCamera().SetCameraPos(
		mFollowCamera.UpdatePos(mPlayer.GetPosition())
	);

	mFade = new Fade();
	mFade->Initialize(mEngine);

	mFade->Start(Fade::Status::FadeIn, 1.0f);

}

void Tutorial::Update(float dt) {

	AudioManager::GetInstance().Update();

	mFade->Update();

	/*武器のソケットを一回更新するためのコード*/
	if (!mPlayer.IsAttaking()) {
		mPlayerSocketMatrix = mEngine->GetSocketMatrix(
			mRighitHandBoneIndex, playerIdol,
			mIdolHoldPos, mIdolHoldRot, mIdolHoldScale,
			mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
		);
	} else {
		mPlayerSocketMatrix = mEngine->GetSocketMatrix(
			mRighitHandBoneIndex, playerIdol,
			mAttackHoldPos, mAttackHoldRot, mIdolHoldScale,
			mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
		);
	}
	/*ソケットのマトリックスを入れる*/
	mPlayer.SetWeaponMatrix(mPlayerSocketMatrix);
	if (mEngine->GetInput().GetKeyDown(VK_ESCAPE) ||
		mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_START)
		) {
		isPoseMode = !isPoseMode;
	}

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		Run(dt);

		if (isAllClear) {
			isTutorialEnd = true;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese = Phese::kFadeOut;
		}

		break;
	case Phese::kFadeOut:

		if (mFade->IsFinished()) {
			isFinished = true;
		}

		break;
	default:
		break;
	}

}

void Tutorial::Draw() {

	mFade->Draw();

	mEngine->DrawModel(
		mSkyDomeDarkModel,
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 1,1,1 },
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		false
	);

	mPlayer.Draw(mEngine);

	if (!mBoss.IsDead()) {
		mBoss.Draw(mEngine);
	}

	for (Enemy& enemy : mEnemies) {
		enemy.Draw(mEngine);
	}

	/*武器の持ち方調整用GUI*/
	DrawHoldGUI();
	DrawAnimationLog();
	// 玉と墓の描画
	for (const SoulOrb& orb : mOrbs) {

		// まだ発射されていない玉だけ墓を描画
		if (!orb.homing && !orb.exploding) {

			mEngine->DrawModel(
				mGraveModel,
				orb.gravePosition,
				{ 0.0f, 0.0f, 0.0f },
				{ 1.0f, 1.0f, 1.0f },
				{ 1.0f, 1.0f, 1.0f, 1.0f }
			);
		}

		mEngine->DrawSphere(
			orb.position,
			{ 0.0f, 0.0f, 0.0f },
			{ orb.radius, orb.radius, orb.radius },
			{ 0.6f, 0.2f, 1.0f, 1.0f }
		);
	}

	mEngine->DrawModel(
		field,
		{ 0,0,0 },
		{ 0,0,0 },
		{ 1,1,1 },
		{ 1,1,1,1 }
	);

	// 画面左下に表示（1280 × 720想定）
	const float hpX = 30.0f;
	const float hpY = 665.0f;

	const float hpWidth = 220.0f;
	const float hpHeight = 22.0f;

	// HPの割合を計算
	float hpRate = 0.0f;

	if (mPlayer.GetMaxHP() > 0) {

		hpRate =
			static_cast<float>(mPlayer.GetHP()) /
			static_cast<float>(mPlayer.GetMaxHP());
	}

	hpRate = std::clamp(hpRate, 0.0f, 1.0f);

	// ゲージの背景
	mEngine->DrawSprite(
		{ hpX, hpY },
		0.0f,
		hpWidth,
		hpHeight,
		{ 0.25f, 0.10f, 0.10f, 1.0f }
	);

	// 現在のHP
	if (hpRate > 0.0f) {

		mEngine->DrawSprite(
			{ hpX, hpY },
			0.0f,
			hpWidth * hpRate,
			hpHeight,
			{ 1.0f, 0.2f, 0.2f, 1.0f }
		);
	}

	if (isPoseMode) {
		mEngine->DrawSprite(
			{ 0,0 }, 0, 600, 720,
			{ 1.0f, 1.0f, 1.0f, 0.6f },
			poseBackground
		);
		mEngine->DrawSprite(
			mPauseCursorPos, 0, mPauseCursorScale.x, mPauseCursorScale.y,
			{ 0.3f, 0.3f, 0.3f, mSelectAlpha },
			poseSelectUI
		);

		mEngine->DrawSprite(
			{ 0,0 }, 0, 1280, 720,
			{ 1.0f, 1.0f, 1.0f, 1.0f },
			poseUI
		);
	}

	/*チュートリアルのUI描画*/
	DrawTutorialUI();
	DrawTutorialGaugeUI();
}

Tutorial::~Tutorial() {
	delete mFade;
	mFade = nullptr;

	/*スキン付きモデルの破棄*/
	player = -1;
	enemyModel = -1;
	eliteModel = -1;
	bossModel = -1;

	/*アニメーターのメモリを消す*/
	mEngine->ReleaseAnimator(playerIdol);
	/*敵ごとに作ったアニメーターを解放*/
	for (const Enemy& enemy : mEnemies) {
		mEngine->ReleaseAnimator(enemy.GetAnimator());
	}
	mEngine->ReleaseAnimator(bossAnimation);

}

void Tutorial::Run(float dt) {

	if (!isPoseMode) {

		UpdateTutorial();
		mDt = dt;
		PlayerCommand cmd = mInputMapper.Make(mEngine->GetInput(), dt);

		// LBを押した瞬間だけ回収
		bool collectPressed = cmd.isCollect && !mPrevCollectButton;

		isCollectPressed = collectPressed;

		mPrevCollectButton = cmd.isCollect;

		mEngine->GetCamera().SetCameraRot(
			mFollowCamera.UpdateRotate(cmd.aim)
		);

		// 更新前の回避状態を保存
		bool wasDodging = mPlayer.IsDodging();

		// プレイヤー更新
		mPlayer.Update(cmd, mFollowCamera.GetYaw(), dt);

		// 攻撃した瞬間
		if (mPlayer.IsAttackThisFrame()) {

			AudioManager::GetInstance().PlaySE(
				AudioManager::SE::kAttack
			);
		}

		// 回避を開始した瞬間
		if (!wasDodging && mPlayer.IsDodging()) {

			AudioManager::GetInstance().PlaySE(
				AudioManager::SE::kDodge
			);
		}

		/*ソケットの更新処理*/
		if (!mPlayer.IsAttaking()) {
			mPlayerSocketMatrix = mEngine->GetSocketMatrix(
				mRighitHandBoneIndex, playerIdol,
				mIdolHoldPos, mIdolHoldRot, mIdolHoldScale,
				mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
			);
		} else {
			mPlayerSocketMatrix = mEngine->GetSocketMatrix(
				mRighitHandBoneIndex, playerIdol,
				mAttackHoldPos, mAttackHoldRot, mIdolHoldScale,
				mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
			);
		}

		/*ソケットのマトリックスを入れる*/
		mPlayer.SetWeaponMatrix(mPlayerSocketMatrix);

		mEngine->GetCamera().SetCameraPos(
			mFollowCamera.UpdatePos(mPlayer.GetPosition())
		);

		// ボスが生きている場合だけ更新
		// 死体を食べるチュートリアルまでは動かさない
		// （死体を食べている間はUpdateBossCorpseBehaviorの中で更新するので、ここで更新すると2回進んでしまう）
		if (!mBoss.IsDead() &&
			tutorialState > TutorialState::kBossEat) {

			mBoss.Update(mPlayer.GetPosition(), dt);

			// エリート召喚

			if (mBoss.ConsumeSummonRequest()) {
				SpawnEliteEnemy();
			}
		}

		// ザコ敵出現タイマー
		mSpawnTimer += dt;

		if (mSpawnTimer >= mSpawnInterval) {

			mSpawnTimer = 0.0f;

			// 生きている敵の数を数える
			int aliveCount = 0;

			for (const Enemy& enemy : mEnemies) {

				if (!enemy.IsDead()) {
					aliveCount++;
				}
			}

			// 生きている敵が20体未満なら出現
			if (aliveCount < kMaxEnemies) {
				SpawnEnemy();
			}
		}

		// 敵の移動前の位置を保存
		mEnemyOldPositions.clear();

		for (Enemy& enemy : mEnemies) {
			mEnemyOldPositions.push_back(enemy.GetPosition());
		}

		// 敵の更新
		for (Enemy& enemy : mEnemies) {

			if (!enemy.IsDead()) {

				// 生きている敵は通常更新
				enemy.Update(mPlayer.GetPosition(), dt);


				if (enemy.GetType() == Enemy::Type::kRanged) {
					mEnemySocketMatrix = mEngine->GetSocketMatrix(
						mBoneRighitIndex, enemy.GetAnimator(),
						mEnemtHoldPos,
						mEnemylHoldRot,
						mEnemylHoldScale,

						enemy.GetPosition(),
						{ 0,enemy.GetRotY(),0 },
						{ 1,1,1 }
					);

					enemy.SetSocktMatrix(mEnemySocketMatrix);

				}

			} else {
				// 死体は腐敗時間を更新
				enemy.UpdateCorpse(dt);
			}
		}

		// 当たり判定
		AllCollision();

		// 玉を更新
		UpdateOrbs(dt);

		// LBを押したら半径10以内の死体を回収
		if (collectPressed && !mPlayer.IsDead()) {
			CollectCorpses();
		}
	} else {
		UpdatePoseMode();
	}

}

void Tutorial::SpawnEnemy() {

	/*敵を倒すチュートリアルと、玉の爆発チュートリアル以降だけ出現させる（爆発以降は無限に湧く）*/
	if (tutorialState != TutorialState::kAttackEnemy &&
		tutorialState < TutorialState::kObresBomoer) {
		return;
	}

	Vector3 spawnPosition{};

	// フィールドの四隅付近から順番に出現
	switch (mSpawnCount % 4) {

	case 0:
		spawnPosition = { 30.0f, 0.0f, 30.0f };
		break;

	case 1:
		spawnPosition = { -30.0f, 0.0f, 30.0f };
		break;

	case 2:
		spawnPosition = { 30.0f, 0.0f, -30.0f };
		break;

	case 3:
		spawnPosition = { -30.0f, 0.0f, -30.0f };
		break;
	}

	// 敵の種類
	Enemy::Type type = Enemy::Type::kChase;

	// 5体に1体を遠距離型にする
	if (mSpawnCount % 5 == 1) {
		type = Enemy::Type::kRanged;
	}

	/*敵ごとにアニメーターを作る*/
	int enemyAnimator = mEngine->CreateAnimator(enemyIdle);

	// ザコ敵生成
	Enemy newEnemy;

	newEnemy.Initialize(
		enemyModel,
		enemyAnimator,
		spawnPosition,
		type
	);

	/*アニメーションの種類に応じてセッターでアニメーションを取得（遠距離も同じ攻撃モーション）*/
	newEnemy.SetIdleAnimation(enemyIdle);
	newEnemy.SetRunAnimation(enemyRun);
	newEnemy.SetAttackAnimation(enemyAttack);

	/*倒されたときの死体のモデル*/
	newEnemy.SetCorpseModel(enemyCorpseModel);

	if (type == Enemy::Type::kRanged) {
		newEnemy.SetBulletModel(mEnemyBulletModel);

		/*手に持つドクロは遠距離だけ（近距離はソケット行列を更新しないので原点に描かれてしまう）*/
		newEnemy.SetWaeponModel(enemySkullModel);
	}

	if (type == Enemy::Type::kRanged) {
		mBoneRighitIndex = mEngine->GetBoneIndex(enemyModel, "RightWrist");
	}

	mEnemies.push_back(newEnemy);

	mSpawnCount++;
}

void Tutorial::SpawnEliteEnemy() {

	// ボスの周囲に4体召喚する
	const int summonCount = 4;

	// ボスからの出現距離
	const float spawnDistance = 6.0f;

	for (int i = 0; i < summonCount; i++) {

		Vector3 spawnPosition = mBoss.GetPosition();

		// ボスの周囲4方向に出現
		switch (i) {

		case 0:
			spawnPosition.x += spawnDistance;
			break;

		case 1:
			spawnPosition.x -= spawnDistance;
			break;

		case 2:
			spawnPosition.z += spawnDistance;
			break;

		case 3:
			spawnPosition.z -= spawnDistance;
			break;
		}

		// フィールド外に出ないようにする
		spawnPosition.x = std::clamp(
			spawnPosition.x, -30.0f, 30.0f
		);

		spawnPosition.z = std::clamp(
			spawnPosition.z, -30.0f, 30.0f
		);

		spawnPosition.y = 0.0f;

		/*敵ごとにアニメーターを作る*/
		int eliteAnimator = mEngine->CreateAnimator(eliteIdle);

		// エリート敵生成
		Enemy elite;

		elite.Initialize(
			eliteModel,
			eliteAnimator,
			spawnPosition,
			Enemy::Type::kElite
		);

		/*アニメーションの種類に応じてセッターでアニメーションを取得*/
		elite.SetIdleAnimation(eliteIdle);
		elite.SetRunAnimation(eliteRun);
		elite.SetAttackAnimation(eliteAttack);

		/*倒されたときの死体のモデル*/
		elite.SetCorpseModel(eliteCorpseModel);

		mEnemies.push_back(elite);
	}
}

void Tutorial::AllCollision() {
	BossToPlayerCollision();
	EnemyToEnemyCollision();
	PlayerAttackCollision();
}

void Tutorial::BossToPlayerCollision() {

	if (mBoss.IsDead() || mPlayer.IsDead()) {
		return;
	}

	std::vector<OBB> playerObb{};

	playerObb = mEngine->CreateAnimationModelOBBsCollision(
		player,
		playerIdol,
		mPlayer.GetPosition(),
		{ 0,mPlayer.GetRotationY(),0 },
		mPlayer.GetScale()
	);

	OBB bossObb{};
	bossObb.center = mBoss.GetPosition();
	bossObb.orientations[0] = { 1,0,0 };
	bossObb.orientations[1] = { 0,1,0 };
	bossObb.orientations[2] = { 0,0,1 };
	bossObb.size = mBoss.GetScale();

	// ------------------------------------
	// ボスの突進攻撃
	// ------------------------------------
	if (mBoss.GetState() == Boss::State::kCharge) {

		if (mEngine->IsAnimationOBBToOBB(
			playerObb, bossObb)) {

			// プレイヤーに1ダメージ
			if (mPlayer.TakeDamage(1)) {

				OutputDebugStringA(
					"Boss Charge Hit!\n"
				);
			}
		}
	}

	// ------------------------------------
	// 薙ぎ払い攻撃
	// ------------------------------------
	if (mBoss.GetState() == Boss::State::kSweep) {

		float dx =
			mPlayer.GetPosition().x - mBoss.GetPosition().x;

		float dz =
			mPlayer.GetPosition().z - mBoss.GetPosition().z;

		float distance = std::sqrt(
			dx * dx + dz * dz
		);

		// 薙ぎ払いの範囲
		const float sweepRange = 10.0f;

		if (distance <= sweepRange) {

			float targetAngle = std::atan2(dx, dz);

			float angleDiff =
				targetAngle - mBoss.GetRotationY();

			angleDiff = std::atan2(
				std::sin(angleDiff),
				std::cos(angleDiff)
			);

			// 左右60度
			const float halfAngle =
				3.14159265f / 3.0f;

			if (std::abs(angleDiff) <= halfAngle) {

				if (mPlayer.TakeDamage(1)) {

					OutputDebugStringA(
						"Boss Sweep Hit!\n"
					);
				}
			}
		}
	}

	// ------------------------------------
	// 波動攻撃
	// ------------------------------------
	if (mBoss.GetState() == Boss::State::kShockwave) {

		Vector3 wavePosition =
			mBoss.GetShockwavePosition();

		float dx =
			mPlayer.GetPosition().x - wavePosition.x;

		float dz =
			mPlayer.GetPosition().z - wavePosition.z;

		float distance = std::sqrt(
			dx * dx + dz * dz
		);

		float radius =
			mBoss.GetShockwaveRadius();

		// 波動の当たり判定の幅
		const float hitWidth = 1.5f;

		if (radius > 0.0f &&
			std::abs(distance - radius) <= hitWidth) {

			mPlayer.TakeDamage(1);
		}
	}

	// ------------------------------------
	// ジャンプ攻撃
	// ------------------------------------
	if (mBoss.IsJumpLandedThisFrame()) {

		Vector3 targetPosition =
			mBoss.GetJumpTargetPosition();

		float dx =
			mPlayer.GetPosition().x - targetPosition.x;

		float dz =
			mPlayer.GetPosition().z - targetPosition.z;

		float distance = std::sqrt(
			dx * dx + dz * dz
		);

		// 着地点から半径5.0
		const float jumpRange = 5.0f;

		if (distance <= jumpRange) {

			mPlayer.TakeDamage(1);
		}
	}
}

void Tutorial::EnemyToEnemyCollision() {

	// 移動前の位置が保存されていなければ処理しない
	if (mEnemyOldPositions.size() != mEnemies.size()) {
		return;
	}

	// 移動先が他の敵と重なるかを調べる
	auto IsBlocked = [&](size_t index, const Vector3& position) {

		OBB enemyObb1{};
		enemyObb1.center = position;
		enemyObb1.orientations[0] = { 1,0,0 };
		enemyObb1.orientations[1] = { 0,1,0 };
		enemyObb1.orientations[2] = { 0,0,1 };
		enemyObb1.size = { 1.0f,1.0f,1.0f };

		for (size_t j = 0; j < mEnemies.size(); j++) {

			if (index == j) {
				continue;
			}

			// 死体とは衝突しない
			if (mEnemies[j].IsDead()) {
				continue;
			}

			OBB enemyObb2{};
			enemyObb2.center = mEnemies[j].GetPosition();
			enemyObb2.orientations[0] = { 1,0,0 };
			enemyObb2.orientations[1] = { 0,1,0 };
			enemyObb2.orientations[2] = { 0,0,1 };
			enemyObb2.size = { 1.0f,1.0f,1.0f };

			if (mEngine->IsOBBToOBB(enemyObb1, enemyObb2)) {
				return true;
			}
		}

		return false;
		};

	// 敵を1体ずつ確認
	for (size_t i = 0; i < mEnemies.size(); i++) {

		Enemy& enemy = mEnemies[i];

		// 死亡した敵は移動・衝突処理をしない
		if (enemy.IsDead()) {
			continue;
		}

		Vector3 oldPosition = mEnemyOldPositions[i];
		Vector3 nextPosition = enemy.GetPosition();

		// 今回のフレームで進もうとした距離
		float dx = nextPosition.x - oldPosition.x;
		float dz = nextPosition.z - oldPosition.z;

		float distance = std::sqrt(dx * dx + dz * dz);

		// 移動していない敵は処理しない
		if (distance <= 0.0001f) {
			continue;
		}

		// 重ならなければ普通に移動
		if (!IsBlocked(i, nextPosition)) {
			continue;
		}

		// いったん移動前の位置に戻す
		enemy.SetPosition(oldPosition);

		// 進もうとした方向を正規化
		float dirX = dx / distance;
		float dirZ = dz / distance;

		// 回り込み用の角度
		const float kPi = 3.14159265f;

		const float angles[] = {
			45.0f,
			90.0f,
			135.0f
		};

		bool moved = false;

		// 左右の回り込みを試す
		for (float angleDegree : angles) {

			float angle = angleDegree * kPi / 180.0f;

			for (int side = 0; side < 2; side++) {

				// 敵ごとに優先方向を固定して、
				// 左右の切り替わりを減らす
				float sign = (i % 2 == 0) ? 1.0f : -1.0f;

				if (side == 1) {
					sign = -sign;
				}

				float a = angle * sign;

				// 移動方向を回転
				float moveX =
					dirX * std::cos(a) -
					dirZ * std::sin(a);

				float moveZ =
					dirX * std::sin(a) +
					dirZ * std::cos(a);

				Vector3 candidate = oldPosition;

				candidate.x += moveX * distance;
				candidate.z += moveZ * distance;

				// フィールドから出ないようにする
				candidate.x = std::clamp(
					candidate.x, -95.0f, 95.0f
				);

				candidate.z = std::clamp(
					candidate.z, -95.0f, 95.0f
				);

				// 回り込んだ先が空いていれば移動
				if (!IsBlocked(i, candidate)) {

					enemy.SetPosition(candidate);
					moved = true;
					break;
				}
			}

			if (moved) {
				break;
			}
		}

		// 回り込めない場合はその場で停止
		if (!moved) {
			enemy.SetPosition(oldPosition);
		}
	}
}

void Tutorial::PlayerAttackCollision() {

	// Aボタンを押した瞬間だけ判定
	if (!mPlayer.IsAttaking()) {
		return;
	}

	// 1回の攻撃ダメージ
	const int attackDamage = 8;

	OBB weaponObb{};
	weaponObb = mEngine->CreatModelOBBCollision(weapon, mPlayerSocketMatrix);
	weaponObb.size.x = weaponObb.size.x * 2;
	weaponObb.size.y = weaponObb.size.y * 2;
	weaponObb.size.z = weaponObb.size.z * 2;
	for (Enemy& enemy : mEnemies) {
		// すでに倒れている敵は無視
		if (enemy.IsDead()) {
			continue;
		}

		OBB enemyObb{};
		enemyObb.center.x = enemy.GetPosition().x;
		enemyObb.center.y = enemy.GetPosition().y + 0.5f;
		enemyObb.center.z = enemy.GetPosition().z;
		enemyObb.orientations[0] = { 1,0,0 };
		enemyObb.orientations[1] = { 0,1,0 };
		enemyObb.orientations[2] = { 0,0,1 };
		enemyObb.size = { 2.0f,2.0f,2.0f };

		if (mEngine->IsOBBToOBB(weaponObb, enemyObb)) {
			// ダメージを与える前のHP
			int oldHP = enemy.GetHP();

			// ダメージ処理
			enemy.TakeDamage(attackDamage);

			// HPが実際に減った場合だけ音を鳴らす
			if (enemy.GetHP() < oldHP) {

				if (enemy.IsDead()) {

					// 敵を倒した音
					AudioManager::GetInstance().PlaySE(
						AudioManager::SE::kEnemyDead
					);
				}
				else {

					// 敵の被ダメ音
					AudioManager::GetInstance().PlaySE(
						AudioManager::SE::kEnemyDamage
					);
				}
			}

			break;
		}
	}
}

void Tutorial::CollectCorpses() {

	// 回収範囲
	const float collectRange = 10.0f;

	// 玉の最大ダメージ
	const int maxDamage = 30;

	// 玉の大きさ
	const float baseRadius = 0.1f;
	const float radiusPerPower = 0.05f;
	const float maxRadius = 1.0f;

	// プレイヤーの位置
	const Vector3 playerPos = mPlayer.GetPosition();

	Vector3 center{};

	// 回収した死体の数
	int corpseCount = 0;

	// 合計威力
	int totalPower = 0;

	// 半径10以内の死体を探す
	for (const Enemy& enemy : mEnemies) {

		// 生きている敵は対象外
		if (!enemy.IsDead()) {
			continue;
		}

		const Vector3 pos = enemy.GetPosition();

		float dx = pos.x - playerPos.x;
		float dz = pos.z - playerPos.z;

		float distance = std::sqrt(
			dx * dx + dz * dz
		);

		if (distance <= collectRange) {

			// 死体の位置を加算
			center.x += pos.x;
			center.z += pos.z;

			corpseCount++;

			// 腐敗状態と敵の種類から威力を加算
			totalPower += enemy.GetCorpsePower();
		}
	}

	// 回収できる死体がなければ何もしない
	if (corpseCount == 0) {
		return;
	}

	// 埋める音
	AudioManager::GetInstance().PlaySE(
		AudioManager::SE::kBury
	);

	// 玉の出現位置
	center.x /= static_cast<float>(corpseCount);
	center.z /= static_cast<float>(corpseCount);

	// 地面から浮かせる
	center.y = 1.5f;

	// 玉の生成
	SoulOrb orb{};

	orb.position = center;

	// 玉に対応する墓の位置
	orb.gravePosition = center;
	orb.gravePosition.y = 0.0f;

	// 死体の数
	orb.corpseCount = corpseCount;

	// 最大ダメージで制限した威力
	orb.power = std::min(
		totalPower,
		maxDamage
	);

	// 威力に応じて大きさを計算
	orb.radius = std::min(
		baseRadius +
		radiusPerPower * static_cast<float>(orb.power),
		maxRadius
	);

	// 最初は浮遊状態
	orb.homing = false;

	// 玉を追加
	mOrbs.push_back(orb);

	/*死体を埋めるモーションを流す*/
	mPlayer.StartBury();

	/*チュートリアル用：実際に玉を作れたときだけ進める*/
	isCreateOrb = true;

	// 回収した死体を削除
	mEnemies.erase(
		std::remove_if(
			mEnemies.begin(),
			mEnemies.end(),
			[&](const Enemy& enemy) {

				// 生きている敵は削除しない
				if (!enemy.IsDead()) {
					return false;
				}

				const Vector3 pos = enemy.GetPosition();

				float dx = pos.x - playerPos.x;
				float dz = pos.z - playerPos.z;

				float distance = std::sqrt(
					dx * dx + dz * dz
				);

				// 半径10以内の死体だけ削除
				bool isRemove = distance <= collectRange;

				// 削除する敵のアニメーターを解放
				if (isRemove) {
					mEngine->ReleaseAnimator(enemy.GetAnimator());
				}

				return isRemove;
			}
		),
		mEnemies.end()
	);
}

void Tutorial::UpdateOrbs(float dt) {

	// 玉のホーミング速度
	const float homingSpeed = 20.0f;

	// 接触判定の半径
	const float playerRadius = 1.0f;
	const float bossRadius = 2.0f;

	// 爆発時のプレイヤー当たり判定半径
	const float explosionPlayerRadius = 0.5f;

	// 爆発によるダメージ
	const int explosionDamage = 8;

	const Vector3 playerPos = mPlayer.GetPosition();

	// 玉を1個ずつ更新
	for (auto it = mOrbs.begin();
		it != mOrbs.end();) {

		SoulOrb& orb = *it;

		// ----------------------------------------
		// 爆発中の処理
		// ----------------------------------------
		if (orb.exploding) {

			// 爆発の表示時間を減らす
			orb.explosionTimer -= dt;

			// 爆発表示が終わったら削除
			if (orb.explosionTimer <= 0.0f) {

				it = mOrbs.erase(it);
				continue;
			}

			++it;
			continue;
		}

		// ----------------------------------------
		// 浮遊中の玉の寿命
		// ----------------------------------------
		if (!orb.homing) {

			// 爆発までの時間を減らす
			orb.lifeTimer -= dt;

			// 時間切れで爆発
			if (orb.lifeTimer <= 0.0f) {

				// 爆発状態にする
				orb.exploding = true;

				isBoomber = true;

				// 爆発を0.3秒間表示
				orb.explosionTimer = 0.3f;

				// プレイヤーとの距離
				float dx = playerPos.x - orb.position.x;
				float dz = playerPos.z - orb.position.z;

				float distanceSq = dx * dx + dz * dz;

				// 爆発の当たり判定範囲
				float hitRange = orb.explosionRadius + explosionPlayerRadius;

				// 爆発範囲内にプレイヤーがいる
				if (distanceSq <= hitRange * hitRange) {

					// プレイヤーにダメージ
					mPlayer.TakeDamage(explosionDamage);
				}

				// 爆発した玉は追尾しない
				++it;
				continue;
			}
		}

		// ----------------------------------------
		// 浮遊中の玉
		// ----------------------------------------
		if (!orb.homing &&
			!mPlayer.IsDead() &&
			!mBoss.IsDead()) {

			// プレイヤーと玉の距離
			float dx = playerPos.x - orb.position.x;
			float dz = playerPos.z - orb.position.z;

			// 接触判定の範囲
			float touchRange = orb.radius + playerRadius;

			// 玉に触れているか
			bool isTouching = dx * dx + dz * dz <= touchRange * touchRange;

			// 生成直後、まだ発射できない場合
				if (tutorialState == Tutorial::TutorialState::kAttackBoss) {
					if (!orb.canLaunch) {

						// 一度玉から離れたら発射可能
						if (!isTouching) {
							orb.canLaunch = true;
						}
					} else {

						// 再び玉に触れたら発射
						if (isTouching) {
							orb.homing = true;
						}
					}
				}
		}

		// 触れていない玉はその場に浮く
		if (!orb.homing) {

			++it;
			continue;
		}

		// ----------------------------------------
		// ボスへのホーミング
		// ----------------------------------------

		// ボスが死亡したら玉を削除
		if (mBoss.IsDead()) {

			it = mOrbs.erase(it);
			continue;
		}

		// ボスの位置
		Vector3 target = mBoss.GetPosition();

		// ボスの中心を狙う
		target.y += 1.5f;

		Vector3 direction{
			target.x - orb.position.x,
			target.y - orb.position.y,
			target.z - orb.position.z
		};

		float distance = direction.Length();

		float hitRange = orb.radius + bossRadius;

		// ボスへホーミング
		if (distance > hitRange && distance > 0.001f) {

			float moveDistance = std::min(
				homingSpeed * dt,
				distance
			);

			orb.position += direction * (moveDistance / distance);

			// 移動後の距離を再計算
			direction = {
				target.x - orb.position.x,
				target.y - orb.position.y,
				target.z - orb.position.z
			};

			distance = direction.Length();
		}

		// ----------------------------------------
		// ボスへの命中判定
		// ----------------------------------------
		if (distance <= hitRange) {

			// 玉はボスの無敵時間を無視する
			// 玉が当たっても無敵時間は発生しない
			mBoss.TakeDamage(orb.power, true);

			/*チュートリアルクリア判定*/
			isClear = true;

			// 命中した玉を削除
			it = mOrbs.erase(it);
		} else {

			++it;
		}
	}
}

void Tutorial::UpdatePoseMode() {

	int nextIndex = mSelectIndex;

	if (mEngine->GetInput().GetKeyDown('W')
		|| mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_DPAD_UP)) {

		nextIndex = mSelectIndex - 1;
		if (nextIndex < 0) {
			nextIndex = mMaxSelectIndex;
		}
		if (nextIndex != mSelectIndex) {
			// 選択音
			AudioManager::GetInstance().PlaySE(
				AudioManager::SE::kSelect
			);
		}
	}
	if (mEngine->GetInput().GetKeyDown('S')
		|| mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_DPAD_DOWN)) {

		nextIndex = mSelectIndex + 1;
		if (nextIndex > mMaxSelectIndex) {
			nextIndex = 0;
		}
		if (nextIndex != mSelectIndex) {
			// 選択音
			AudioManager::GetInstance().PlaySE(
				AudioManager::SE::kSelect
			);
		}
	}

	if (nextIndex != mSelectIndex) {
		mSelectIndex = nextIndex;
		if (mSelectIndex == 0) {
			mSelectAlpha = 0.5f;
			mPauseCursorScale = { 300,100 };
			mPauseCursorPos.y = 215;
		} else if (mSelectIndex == 1) {
			mSelectAlpha = 0.5f;
			mPauseCursorScale = { 250, 100 };
			mPauseCursorPos.y = 330;
		} else if (mSelectIndex == 2) {
			mSelectAlpha = 0.5f;
			mPauseCursorScale = { 250, 100 };
			mPauseCursorPos.y = 430;
		}
	}

	/*ポーズ中に選択したものでどのシーンにとぶか*/
	if (mEngine->GetInput().GetKeyDown(VK_SPACE) ||
		mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_A)) {

		// 決定音
		AudioManager::GetInstance().PlaySE(
			AudioManager::SE::kDecide
		);

		switch (mSelectIndex)
		{
		case 0:
			isPoseMode = false;
			break;
		case 1:
			mPhese = Phese::kFadeOut;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			isTutorialEnd = false;
			/*チュートリアルを最初からやり直す*/
			isRetry = true;
			break;
		case 2:
			mPhese = Phese::kFadeOut;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			isTitle = true;
			break;
		default:
			break;
		}
	}

	mSelectAlpha -= mAlphaSpeed;
	if (mSelectAlpha < 0.2f) {
		mAlphaSpeed *= -1;
	} else if (mSelectAlpha > 0.8f) {
		mAlphaSpeed *= -1;
	}

}


void Tutorial::DrawHoldGUI() {
#ifdef USE_IMGUI
	if (ImGui::Begin("武器の持ち方")) {

		ImGui::Text("今使っている値：%s", mPlayer.IsAttaking() ? "攻撃" : "アイドル");
		ImGui::TextDisabled("回転はラジアン");

		ImGui::SeparatorText("アイドル");
		ImGui::DragFloat3("位置##Idol", &mIdolHoldPos.x, 0.01f);
		ImGui::DragFloat3("回転##Idol", &mIdolHoldRot.x, 0.01f);
		ImGui::DragFloat3("スケール##Idol", &mIdolHoldScale.x, 0.01f, 0.01f, 10.0f);

		ImGui::SeparatorText("攻撃");
		ImGui::DragFloat3("位置##Attack", &mAttackHoldPos.x, 0.01f);
		ImGui::DragFloat3("回転##Attack", &mAttackHoldRot.x, 0.01f);
		ImGui::DragFloat3("スケール##Attack", &mAttackHoldScale.x, 0.01f, 0.01f, 10.0f);
	}
	ImGui::End();
#endif
}



void Tutorial::DrawAnimationLog() {
#ifdef USE_IMGUI
	if (ImGui::Begin("アニメーションのメモリログ")) {
		ImGui::Text("プレイヤーのメモリ：%d", playerIdol);
		ImGui::Text("ボスのメモリ：%d", bossAnimation);
	}
	ImGui::End();
#endif
}


void Tutorial::UpdateTutorial() {

	PlayerCommand cmd = mInputMapper.Make(mEngine->GetInput(), mDt);

	switch (tutorialState)
	{
	case Tutorial::TutorialState::kMove:
		/*移動チュートリアル*/
	{
		/*移動操作のUI表示*/
		uiIndex = 0;
		Vector2 dist{};
		dist.x = cmd.move.x;
		dist.y = cmd.move.z;
		mGaugeDistance = std::sqrt(dist.x * dist.x + dist.y * dist.y);
		mGaugeWidth += mGaugeDistance * 0.5f;
		if (mGaugeWidth >= mGaugeMax) {
			/*TODO成功時の音声再生*/

			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kCamereaMovement;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
		}

	}
	break;
	case Tutorial::TutorialState::kCamereaMovement:
		/*カメラ操作チュートリアル*/
	{
		uiIndex = 1;

		/*カメラ操作のUI表示*/
		Vector2 dist{};
		dist.x = cmd.aim.y;
		dist.y = cmd.aim.z;
		mGaugeDistance = std::sqrt(dist.x * dist.x + dist.y * dist.y);
		mGaugeWidth += mGaugeDistance * 15.0f;
		if (mGaugeWidth >= mGaugeMax) {
			/*TODO成功時の音声再生*/

			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kAvoidance;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
		}
	}

	break;
	case Tutorial::TutorialState::kAvoidance:
		/*回避チュートリアル*/
	{
		uiIndex = 2;

		/*回避のゲージUI表示*/

		/*ボタンを押している間ずっと数えないように、回避を始めた瞬間だけ数える*/
		bool isDodging = mPlayer.IsDodging();
		if (isDodging && !mPrevDodging) {
			mDodgingCount++;
			mGaugeWidth = mGaugeMax * static_cast<float>(mDodgingCount) / 3.0f;
		}
		mPrevDodging = isDodging;
		if (mDodgingCount >= 3) {
			/*TODO成功時の音声再生*/
			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kRecovery;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
		}
	}

	break;

	case Tutorial::TutorialState::kRecovery:
		/*回復チュートリアル*/
	{
		uiIndex = 3;

		if (mPlayer.GetHealCount() >= 3 &&
			mPlayer.GetHP() >= mPlayer.GetMaxHP()
			) {
			mPlayer.SetHP(60);
		}

		if (mPlayer.GetHealCount() <= 2) {
			mDodgingCount++;
			mGaugeWidth++;
		}
		if (mGaugeWidth >= mGaugeMax) {

			/*TODO成功時の音声再生*/
			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kAttackEnemy;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
		}
	}

	break;

	case Tutorial::TutorialState::kAttackEnemy:
		/*攻撃チュートリアル*/
	{
		uiIndex = 4;

		mKillEnemyCount = 0;

		for (Enemy& enemy : mEnemies) {

			/*敵を倒したときのゲージUI表示*/
			mKillEnemyCount += enemy.IsDead();

			mGaugeWidth = 25 * mKillEnemyCount;

			if (mKillEnemyCount >= 4) {
				/*TODO成功時の音声再生*/
				mGaugeWidth = mGaugeMax;
				tutorialState = TutorialState::kCorrosion;
				mGaugeDistance = 0.0f;
				mGaugeWidth = 0.0f;
				mKillEnemyCount = 0;
			}
		}
	}

	break;

	case TutorialState::kCorrosion:
		/*腐敗チュートリアル*/
	{
		uiIndex = 5;
		for (Enemy& enemy : mEnemies) {
			if (enemy.GetCorrosoin()) {
				mDodgingCount++;
				mGaugeWidth +=0.5f;
			}

			if (mGaugeWidth >= mGaugeMax) {

				/*TODO成功時の音声再生*/
				mGaugeWidth = mGaugeMax;
				tutorialState = TutorialState::kAttackEliteEnemy;
				mGaugeDistance = 0.0f;
				mGaugeWidth = 0.0f;
			}
		}
	}

	break;

	case TutorialState::kAttackEliteEnemy:
		/*精鋭チュートリアル*/
	{
		uiIndex = 6;
		if (isActive) {
			SpawnEliteEnemy();
			isActive = false;
		}
		mKillEnemyCount = 0;
		for (Enemy& enemy : mEnemies) {
			if (enemy.GetType() == Enemy::Type::kElite) {
				/*敵を倒したときのゲージUI表示*/
				mKillEnemyCount += enemy.IsDead();

				mGaugeWidth = 25 * mKillEnemyCount;
			}
		}

		if (mKillEnemyCount >= 4) {
			/*TODO成功時の音声再生*/
			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kCreatObres;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
			mKillEnemyCount = 0.0f;
		}
	}

	break;

	case Tutorial::TutorialState::kCreatObres:
		/*埋葬チュートリアル*/
	{
		uiIndex = 7;

		/*オーブを作成する（LBを押しただけではなく、玉ができたときだけ進める）*/
		if (isCreateOrb) {
			isClear = true;
		}

		if (isClear) {
			mGaugeWidth ++;
		}

		if (mGaugeWidth >= mGaugeMax) {
			/*TODO成功時の音声再生*/

			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kObresBomoer;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
			isClear = false;
			/*これより前に爆発していた分で次のチュートリアルが進まないようにリセット*/
			isBoomber = false;
		}
	}

	break;

	case Tutorial::TutorialState::kObresBomoer:
		/*玉の爆発チュートリアル*/
	{
		uiIndex = 8;

		if (isBoomber) {
			mGaugeWidth++;
		}

		if (mGaugeWidth >= mGaugeMax) {
			/*TODO成功時の音声再生*/

			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kBossEat;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
			isClear = false;
		}
	}
	break;

	case Tutorial::TutorialState::kBossEat:
		/*死体食べチュートリアル*/
	{
		uiIndex = 9;

		mBoss.CanSeekCorpse();
		UpdateBossCorpseBehavior(mDt);

		if (isClear) {
			mGaugeWidth++;
		}

		if (mGaugeWidth >= mGaugeMax) {
			/*TODO成功時の音声再生*/

			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kAttackBoss;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
			isClear = false;
		}
	}

	break;

	case Tutorial::TutorialState::kAttackBoss:
		/*玉攻撃チュートリアル*/
	{
		uiIndex = 10;
		istutorialPheaseBossAttack = true;
		if (isClear) {
			mGaugeWidth++;
		}

		if (mGaugeWidth >= mGaugeMax) {
			/*TODO成功時の音声再生*/

			mGaugeWidth = mGaugeMax;
			tutorialState = TutorialState::kClear;
			mGaugeDistance = 0.0f;
			mGaugeWidth = 0.0f;
			isClear = false;

		}
	}

	break;

	case TutorialState::kClear:
		/*クリアして少しの余裕を持たしてゲームシーンへ*/
	{
		uiIndex = 11;

		isAllClear = true;
	}
	break;

	default:
		break;
	}
}


void Tutorial::UpdateBossCorpseBehavior(float dt) {

	if (mBoss.IsDead()) {
		return;
	}

	// 狙っていた死体が残っているか確認
	if (mBoss.HasCorpseTarget()) {

		const Vector3 target = mBoss.GetCorpseTargetPosition();

		bool exists = false;

		for (const Enemy& enemy : mEnemies) {

			if (!enemy.IsDead()) {
				continue;
			}

			const Vector3 pos = enemy.GetPosition();

			float dx = pos.x - target.x;
			float dz = pos.z - target.z;

			if (dx * dx + dz * dz < 0.0001f) {
				exists = true;
				break;
			}
		}

		// 死体が回収されていたら中断
		if (!exists) {
			mBoss.CancelCorpseTarget();
		}
	}

	// 臭いを頼りに新しい死体を探す
	if (mBoss.CanSeekCorpse()) {

		const Vector3 bossPos = mBoss.GetPosition();

		const Enemy* nearest = nullptr;
		float nearestDistanceSq = 999999.0f;

		for (const Enemy& enemy : mEnemies) {

			if (!enemy.IsDead()) {
				continue;
			}

			const Vector3 corpsePos = enemy.GetPosition();

			float dx = corpsePos.x - bossPos.x;
			float dz = corpsePos.z - bossPos.z;

			float distanceSq = dx * dx + dz * dz;

			// 腐敗状態で臭いの届く範囲が変わる
			float smellRange = enemy.GetCorpseSmellRange();

			if (distanceSq <= smellRange * smellRange &&
				distanceSq < nearestDistanceSq) {

				nearest = &enemy;
				nearestDistanceSq = distanceSq;
			}
		}

		if (nearest != nullptr) {

			mBoss.SetCorpseTarget(
				nearest->GetPosition()
			);
		}
	}

	// ボスの移動や攻撃を更新
	mBoss.Update(mPlayer.GetPosition(), dt);

	// 食事完了後に死体を削除しHP回復
	if (mBoss.ConsumeEatFinished()) {

		const Vector3 target = mBoss.GetCorpseTargetPosition();

		auto it = std::find_if(
			mEnemies.begin(),
			mEnemies.end(),
			[&](const Enemy& enemy) {

				if (!enemy.IsDead()) {
					return false;
				}

				const Vector3 pos = enemy.GetPosition();

				float dx = pos.x - target.x;
				float dz = pos.z - target.z;

				return dx * dx + dz * dz < 0.0001f;
			}
		);

		if (it != mEnemies.end()) {
			isClear = true;
			// 食べた死体のアニメーターを解放してから削除
			mEngine->ReleaseAnimator(it->GetAnimator());
			mEnemies.erase(it);

			// HPを5回復
			mBoss.Heal(5);
		}
	}

	// 既存のエリート召喚
	if (mBoss.ConsumeSummonRequest()) {
		SpawnEliteEnemy();
	}
}



void Tutorial::DrawTutorialUI() {


	mEngine->DrawSprite(
		{ 0,0 }, 0,
		1280, 720,
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		tutorialUI[uiIndex]
	);

	mEngine->DrawSprite(
		{ mGaugePos }, 0,
		mGaugeMax * 7, 30,
		{ 0.3f, 0.3f, 0.3f, 1.0f },
		poseBackground
	);
	mEngine->DrawSprite(
		{ mGaugePos }, 0,
		mGaugeWidth * 7, 30,
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		poseBackground
	);

}

void Tutorial::DrawTutorialGaugeUI() {
#ifdef USE_IMGUI
	if (ImGui::Begin("ゲージの位置調整UI")) {
		ImGui::DragFloat2("ゲージの位置", &mGaugePos.x, 0.01f);
	}
	ImGui::End();
#endif
}
