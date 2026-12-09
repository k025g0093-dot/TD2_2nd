#include "GameScene.h"
#include "../ShizukuEngine/Engine/Sound/AudioManager.h"

#include <cmath>
#include <cstdio>
#include <Windows.h>
#include <algorithm>
#include <random>
#ifdef USE_IMGUI
#include <imgui.h>
#endif

void GameScene::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	AudioManager::GetInstance().Initialize();

	AudioManager::GetInstance().PlayBGM(
		AudioManager::BGM::kGame
	);

	//モデル読み込み
	field = mEngine->LoadModel("resources/Jimen/Jimen.fbx");
	mSkyDomeDarkModel = mEngine->LoadModel("resources/SkyDomeDark/SkyDomeDark.fbx");

	player = mEngine->LoadSkinnedModel("resources/PlayerKuro/PlayerIdle.fbx");
	playerIdol = mEngine->LoadAnimation("resources/PlayerKuro/PlayerIdle.fbx", player);
	playerIdol = mEngine->CreateAnimator(playerIdol);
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
	mPlayer.SetDeathAnimation(playerFill);


	/*武器などを持たせる時に使うもの*/
	mRighitHandBoneIndex = mEngine->GetBoneIndex(player, "rightHand");
	mPlayer.SetRighitHandBoneIndex(mRighitHandBoneIndex);

	mPlayerSocketMatrix = mEngine->GetSocketMatrix(
		mRighitHandBoneIndex, playerIdol,
		mIdolHoldPos, mIdolHoldRot, mIdolHoldScale,
		mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
	);

	// 近距離敵
	enemy = mEngine->LoadSkinnedModel("resources/Zako/Zako.fbx");
	enemyIdle = mEngine->LoadAnimation("resources/Zako/Zako.fbx", enemy);
	enemyRun = mEngine->LoadAnimation("resources/Zako/ZakoRun.fbx", enemy);
	enemyAttack = mEngine->LoadAnimation("resources/Zako/ZakoAttack.fbx", enemy);
	enemyCorpseModel = mEngine->LoadModel("resources/Zako/ZakoShitai.fbx");

	// 遠距離敵
	rangedModel = mEngine->LoadSkinnedModel("resources/Enkyori/Enkyori.fbx");
	rangedAnimation = mEngine->LoadAnimation("resources/Enkyori/Enkyori.fbx", rangedModel);
	rangedAnimation = mEngine->CreateAnimator(rangedAnimation);
	zakoCorpseModel = mEngine->LoadModel("resources/Zako/ZakoShitai.fbx");

	// エリート敵
	eliteModel = mEngine->LoadSkinnedModel("resources/Elite/Elite.fbx");
	eliteAnimation = mEngine->LoadAnimation("resources/Elite/Elite.fbx", eliteModel);
	eliteAnimation = mEngine->CreateAnimator(eliteAnimation);
	eliteCorpseModel = mEngine->LoadModel("resources/Elite/EliteShitai.fbx");

	rangedRun = mEngine->LoadAnimation("resources/Enkyori/EnkyoriRun.fbx", rangedModel);
	/*遠距離は専用の攻撃モーションがないのでエリートの攻撃モーションを使う*/
	rangedAttack = mEngine->LoadAnimation("resources/Elite/EliteAttack.fbx", rangedModel);
	rangedCorpseModel = mEngine->LoadModel("resources/Enkyori/EnkyoriShitai.fbx");

	// エリート敵
	eliteRun = mEngine->LoadAnimation("resources/Elite/EliteRun.fbx", eliteModel);
	eliteAttack = mEngine->LoadAnimation("resources/Elite/EliteAttack.fbx", eliteModel);
	eliteCorpseModel = mEngine->LoadModel("resources/Elite/EliteShitai.fbx");

	// ボス
	bossModel = mEngine->LoadSkinnedModel("resources/Boss/Boss.fbx");
	bossIdleAnimation = mEngine->LoadAnimation("resources/Boss/Boss.fbx", bossModel);
	bossAnimation = mEngine->CreateAnimator(bossIdleAnimation);
	rangedCorpseModel = mEngine->LoadModel("resources/Enkyori/EnkyoriShitai.fbx");

	/*攻撃アニメーション*/
	bossJanpingAttck = mEngine->LoadAnimation("resources/Boss/BossJanpingAttack.fbx", bossModel);
	bossSweepAttack = mEngine->LoadAnimation("resources/Boss/BossSweepingAttack.fbx", bossModel);
	bossDashAttack = mEngine->LoadAnimation("resources/Boss/BossDashModel.fbx", bossModel);
	bossShockWaveAttack = mEngine->LoadAnimation("resources/Boss/BossShockwaveAttack.fbx", bossModel);
	bossRun=mEngine->LoadAnimation("resources/Boss/BossRun.fbx", bossModel);
	bossEat = mEngine->LoadAnimation("resources/Boss/BossEat.fbx", bossModel);
	/*ボス周辺モデル*/
	bossBarria = mEngine->LoadModel("resources/Barrier/Barrier.fbx");


	/*アニメーションのセッター*/
	mBoss.SetJanpingAttackAnimation(bossJanpingAttck);
	mBoss.SetIdolAnimation(bossIdleAnimation);
	mBoss.SetSweepingAttackAnimation(bossSweepAttack);
	mBoss.SetDashAttackAnimation(bossDashAttack);
	mBoss.SetBossShockwaveAttackAnimation(bossShockWaveAttack);
	mBoss.SetRunAnimation(bossRun);
	mBoss.SetEatAnimation(bossEat);
	/*モデルのセッター*/
	mBoss.SetBarriaModel(bossBarria);

	mBoss.Initialize(bossModel, bossAnimation, { 0.0f, -7.0f, 5.0f });

	// ザコ敵の初期化（残っている敵のアニメーターを解放してから消す）
	for (const Enemy& enemy : mEnemies) {
		mEngine->ReleaseAnimator(enemy.GetAnimator());
	}
	mEnemies.clear();

	mOrbs.clear();
	mPrevCollectButton = false;

	mSpawnTimer = 0.0f;
	mSpawnCount = 0;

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

void GameScene::Update(float dt) {

	AudioManager::GetInstance().Update();

	mFade->Update();
	UpdateBossIntro();

	if (!isIntorEnd) {
		mBoss.CutinRot(mPlayer.GetPosition());
	}
	else {


		/*武器のソケットを一回更新するためのコード*/
		if (!mPlayer.IsAttaking()) {
			mPlayerSocketMatrix = mEngine->GetSocketMatrix(
				mRighitHandBoneIndex, playerIdol,
				mIdolHoldPos, mIdolHoldRot, mIdolHoldScale,
				mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
			);
		}
		else {
			mPlayerSocketMatrix = mEngine->GetSocketMatrix(
				mRighitHandBoneIndex, playerIdol,
				mAttackHoldPos, mAttackHoldRot, mIdolHoldScale,
				mPlayer.GetPosition(), { 0,mPlayer.GetRotationY(),0 }, mPlayer.GetScale()
			);
		}
		/*ソケットのマトリックスを入れる*/
		mPlayer.SetWeaponMatrix(mPlayerSocketMatrix);
		/*ポーズモードに入る*/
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

			// プレイヤーのHPが0になったら終了
			if (mPlayer.IsDead()) {
				isClear = false;
				mFade->Start(Fade::Status::FadeOut, 1.0f);
				mPhese = Phese::kFadeOut;
			}

			if (mBoss.IsDead()) {
				isClear = true;
				mFade->Start(Fade::Status::FadeOut, 1.0f);
				mPhese = Phese::kFadeOut;
			}

#ifdef DEBUG
			if (mEngine->GetInput().GetKeyDown(VK_CONTROL)) {
				mFade->Start(Fade::Status::FadeOut, 1.0f);
				isClear = true;
				mPhese = Phese::kFadeOut;
			}
#endif // DEBUG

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
}

void GameScene::Draw() {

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

		// 爆発中
		if (orb.exploding) {

			mEngine->DrawSphere(
				orb.position,
				{ 0.0f, 0.0f, 0.0f },
				{
					orb.explosionRadius,
					orb.explosionRadius,
					orb.explosionRadius
				},
				{ 1.0f, 0.25f, 0.1f, 0.5f }
			);

			continue;
		}

		// 通常の玉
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

	// 回復回数を丸で表示

	// 残り回復回数
	const int healCount = mPlayer.GetHealCount();

	// 丸の最大数
	const int maxHealCount = 3;

	// 丸の半径
	const float healRadius = 10.0f;

	// 丸同士の間隔
	const float healSpacing = 30.0f;

	// HPバーより上に表示
	const float healY = hpY - 35.0f;

	// 回復回数を表示
	for (int i = 0; i < maxHealCount; i++) {

		// 丸の位置
		Vector2 healPos = {
			hpX + healRadius + i * healSpacing,
			healY
		};

		// 残っている回復は緑色
		Vector4 healColor = {
			0.15f, 0.85f, 0.55f, 1.0f
		};

		// 使用済みの回復は灰色
		if (i >= healCount) {
			healColor = {
				0.25f, 0.25f, 0.25f, 1.0f
			};
		}

		// 丸を描画
		mEngine->DrawSprite(
			{ healPos.x - healRadius, healPos.y - healRadius },
			0.0f,
			healRadius * 2.0f,
			healRadius * 2.0f,
			healColor
		);
	}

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

	// ボスのHPバー
	// HPバーの位置
	const float bossHpX = 750.0f;
	const float bossHpY = 30.0f;

	// HPバーの大きさ
	const float bossHpWidth = 500.0f;
	const float bossHpHeight = 40.0f;

	// ボスのHP割合
	float bossHpRate = 0.0f;

	if (mBoss.GetMaxHP() > 0) {

		bossHpRate =
			static_cast<float>(mBoss.GetHP()) /
			static_cast<float>(mBoss.GetMaxHP());
	}

	// 0.0～1.0の範囲に制限
	bossHpRate = std::clamp(
		bossHpRate,
		0.0f,
		1.0f
	);

	// HPバーの背景
	mEngine->DrawSprite(
		{ bossHpX, bossHpY },
		0.0f,
		bossHpWidth,
		bossHpHeight,
		{ 0.2f, 0.2f, 0.2f, 1.0f }
	);

	// HPバー本体
	if (bossHpRate > 0.0f) {

		mEngine->DrawSprite(
			{ bossHpX, bossHpY },
			0.0f,
			bossHpWidth * bossHpRate,
			bossHpHeight,
			{ 0.8f, 0.1f, 0.1f, 1.0f }
		);
	}

	if (!mBoss.IsDead()) {

		// ボスHPバーの下に表示
		const float shieldX = bossHpX;
		const float shieldY = bossHpY + bossHpHeight + 8.0f;

		// シールドゲージの大きさ
		const float shieldWidth = bossHpWidth;
		const float shieldHeight = 12.0f;

		// シールド残量の割合
		float shieldRate = 0.0f;

		if (mBoss.GetShieldMaxHP() > 0) {

			shieldRate =
				static_cast<float>(mBoss.GetShieldHP()) /
				static_cast<float>(mBoss.GetShieldMaxHP());
		}

		shieldRate = std::clamp(
			shieldRate,
			0.0f,
			1.0f
		);

		// シールドゲージの背景
		mEngine->DrawSprite(
			{ shieldX, shieldY },
			0.0f,
			shieldWidth,
			shieldHeight,
			{ 0.1f, 0.15f, 0.2f, 1.0f }
		);

		// シールドの残量
		if (shieldRate > 0.0f) {

			mEngine->DrawSprite(
				{ shieldX, shieldY },
				0.0f,
				shieldWidth * shieldRate,
				shieldHeight,
				{ 0.15f, 0.65f, 1.0f, 1.0f }
			);
		}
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

	DrawEffect();

}

GameScene::~GameScene() {

	// シーン終了時に移動音を停止
	AudioManager::GetInstance().StopMoveSE();

	delete mFade;
	mFade = nullptr;

	/*スキン付きモデルの破棄*/
	player = -1;
	enemy = -1;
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

void GameScene::Run(float dt) {

	if (!isPoseMode) {

		PlayerCommand cmd = mInputMapper.Make(mEngine->GetInput(), dt);

		// LBを押した瞬間だけ回収
		bool collectPressed = cmd.isCollect && !mPrevCollectButton;

		mPrevCollectButton = cmd.isCollect;

		mEngine->GetCamera().SetCameraRot(
			mFollowCamera.UpdateRotate(cmd.aim)
		);

		// 更新前の回避状態を保存
		bool wasDodging = mPlayer.IsDodging();

		// 更新前のプレイヤー位置を保存
		Vector3 oldPlayerPosition = mPlayer.GetPosition();

		// プレイヤー更新
		mPlayer.Update(cmd, mFollowCamera.GetYaw(), dt);

		// 更新後の位置
		Vector3 newPlayerPosition = mPlayer.GetPosition();

		// 移動した距離を計算
		float moveX =
			newPlayerPosition.x - oldPlayerPosition.x;

		float moveZ =
			newPlayerPosition.z - oldPlayerPosition.z;

		float moveDistanceSq =
			moveX * moveX + moveZ * moveZ;

		// 通常移動しているか
		bool isMoving =
			moveDistanceSq > 0.000001f &&
			!mPlayer.IsDodging() &&
			!mPlayer.IsDead();

		// 移動中ならループ開始
		if (isMoving) {

			AudioManager::GetInstance().StartMoveSE();
		}
		else {

			// 停止・回避中なら移動音を止める
			AudioManager::GetInstance().StopMoveSE();
		}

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
		}
		else {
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

		// ボスの死体探知・食事・通常行動
		UpdateBossCorpseBehavior(dt);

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
			}
			else {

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
	}
	else {
		// ポーズ中は移動音を停止
		AudioManager::GetInstance().StopMoveSE();

		UpdatePoseMode();
	}

}

void GameScene::SpawnEnemy() {

	// 乱数生成器
	static std::mt19937 random(std::random_device{}());

	// ステージ内のランダムな座標
	std::uniform_real_distribution<float> spawnRange(
		-27.0f, 27.0f
	);

	// プレイヤーから最低限離す距離
	const float minPlayerDistance = 6.0f;

	// ボスから最低限離す距離
	const float minBossDistance = 3.0f;

	Vector3 spawnPosition{};

	bool canSpawn = false;

	// 最大30回までランダムな位置を探す
	for (int i = 0; i < 30; i++) {

		spawnPosition = {
			spawnRange(random),
			0.0f,
			spawnRange(random)
		};

		// プレイヤーとの距離
		Vector3 playerPos = mPlayer.GetPosition();

		float playerDx = spawnPosition.x - playerPos.x;
		float playerDz = spawnPosition.z - playerPos.z;

		float playerDistanceSq =
			playerDx * playerDx +
			playerDz * playerDz;

		// プレイヤーに近すぎる場合はやり直し
		if (playerDistanceSq <
			minPlayerDistance * minPlayerDistance) {
			continue;
		}

		// ボスとの距離
		if (!mBoss.IsDead()) {

			Vector3 bossPos = mBoss.GetPosition();

			float bossDx = spawnPosition.x - bossPos.x;
			float bossDz = spawnPosition.z - bossPos.z;

			float bossDistanceSq =
				bossDx * bossDx +
				bossDz * bossDz;

			// ボスに近すぎる場合はやり直し
			if (bossDistanceSq <
				minBossDistance * minBossDistance) {
				continue;
			}
		}

		// 出現できる位置が見つかった
		canSpawn = true;
		break;
	}

	// 出現可能な位置がなければ今回は生成しない
	if (!canSpawn) {
		return;
	}

	// 現在生きている遠距離敵の数
	int rangedCount = 0;

	for (const Enemy& enemy : mEnemies) {

		// 死亡している敵は数えない
		if (enemy.IsDead()) {
			continue;
		}

		// 遠距離型だけ数える
		if (enemy.GetType() == Enemy::Type::kRanged) {
			rangedCount++;
		}
	}

	// 敵の種類
	Enemy::Type type = Enemy::Type::kChase;

	// 10体に1体を遠距離型にする
	if (mSpawnCount % 10 == 1) {

		// 遠距離敵が上限未満なら生成
		if (rangedCount < kMaxRangedEnemies) {

			type = Enemy::Type::kRanged;
		}
	}

	// 通常は近距離敵のモデル
	int useModel = enemy;
	int useIdle = enemyIdle;
	int useRun = enemyRun;
	int useAttack = enemyAttack;
	int useCorpseModel = enemyCorpseModel;

	// 遠距離敵の場合は専用モデルに変更
	if (type == Enemy::Type::kRanged) {

		useModel = rangedModel;
		useIdle = rangedIdle;
		useRun = rangedRun;
		useAttack = rangedAttack;
		useCorpseModel = rangedCorpseModel;
	}

	/*敵ごとにアニメーターを作る*/
	int useAnimator = mEngine->CreateAnimator(useIdle);

	// ザコ敵生成
	Enemy newEnemy;

	newEnemy.Initialize(
		useModel,
		useAnimator,
		spawnPosition,
		type
	);

	// 敵の種類によって死体モデルを設定
	if (type == Enemy::Type::kRanged) {

		newEnemy.SetCorpseModel(rangedCorpseModel);
	}
	else {

		newEnemy.SetCorpseModel(zakoCorpseModel);
	}
	/*アニメーションの種類に応じてセッターでアニメーションを取得*/
	newEnemy.SetIdleAnimation(useIdle);
	newEnemy.SetRunAnimation(useRun);
	newEnemy.SetAttackAnimation(useAttack);

	/*倒されたときの死体のモデル*/
	newEnemy.SetCorpseModel(useCorpseModel);

	// 遠距離敵だけ弾モデルを設定
	if (type == Enemy::Type::kRanged) {

		newEnemy.SetBulletModel(
			mEnemyBulletModel
		);
	}

	mEnemies.push_back(newEnemy);

	mSpawnCount++;
}

void GameScene::SpawnEliteEnemy() {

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

		// エリート敵専用の死体モデル
		elite.SetCorpseModel(eliteCorpseModel);
		/*アニメーションの種類に応じてセッターでアニメーションを取得*/
		elite.SetIdleAnimation(eliteIdle);
		elite.SetRunAnimation(eliteRun);
		elite.SetAttackAnimation(eliteAttack);

		/*倒されたときの死体のモデル*/
		elite.SetCorpseModel(eliteCorpseModel);

		mEnemies.push_back(elite);
	}
}

void GameScene::AllCollision() {
	EnemyToPlayer();
	BossToPlayerCollision();
	EnemyToEnemyCollision();
	PlayerAttackCollision();
}

void GameScene::EnemyToPlayer() {

	if (mPlayer.IsDead()) {
		return;
	}

	std::vector<OBB> playerObb{};

	playerObb = mEngine->CreateAnimationModelOBBsCollision(
		player,
		playerIdol,
		mPlayer.GetPosition(),
		{ 0, mPlayer.GetRotationY(), 0 },
		mPlayer.GetScale()
	);

	for (Enemy& enemy : mEnemies) {

		if (enemy.IsDead()) {
			continue;
		}

		OBB enemyObb{};
		enemyObb.center = enemy.GetPosition();

		enemyObb.orientations[0] = { 1,0,0 };
		enemyObb.orientations[1] = { 0,1,0 };
		enemyObb.orientations[2] = { 0,0,1 };

		enemyObb.size = { 2.5f,1.0f,2.5f };

		// 近距離ザコ・エリート敵
		if (enemy.GetType() == Enemy::Type::kChase ||
			enemy.GetType() == Enemy::Type::kElite) {

			if (enemy.IsMeleeAttackThisFrame()) {

				// OBB判定
				bool obbHit = mEngine->IsAnimationOBBToOBB(
					playerObb, enemyObb
				);

				// 距離による判定
				float dx = mPlayer.GetPosition().x - enemy.GetPosition().x;
				float dz = mPlayer.GetPosition().z - enemy.GetPosition().z;

				float distance = std::sqrt(
					dx * dx + dz * dz
				);

				bool rangeHit = distance <= enemy.GetMeleeAttackRange();

				// どちらかが当たれば命中
				if (obbHit || rangeHit) {

					mPlayer.TakeDamage(8);

				}
			}
		}

		// 遠距離ザコ
		else if (enemy.GetType() == Enemy::Type::kRanged) {

			if (enemy.CheckBulletHit(mPlayer.GetPosition(), 0.5f)) {

				mPlayer.TakeDamage(8);

			}
		}
	}
}

void GameScene::BossToPlayerCollision() {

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

			mPlayer.TakeDamage(24);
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

				mPlayer.TakeDamage(20);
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

			mPlayer.TakeDamage(34);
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

			mPlayer.TakeDamage(26);
		}
	}
}

void GameScene::EnemyToEnemyCollision() {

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

void GameScene::PlayerAttackCollision() {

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

	OBB bossObb{};
	bossObb.center.x = mBoss.GetPosition().x;
	bossObb.center.y = mBoss.GetPosition().y + 0.5f;
	bossObb.center.z = mBoss.GetPosition().z;
	bossObb.orientations[0] = { 1,0,0 };
	bossObb.orientations[1] = { 0,1,0 };
	bossObb.orientations[2] = { 0,0,1 };
	bossObb.size = mBoss.GetScale() * 2.0f;

	if (mBoss.IsDead()) {
		return;
	}

	if (mEngine->IsOBBToOBB(weaponObb, bossObb)) {
		// ボス本体へのダメージ
		int bossDamage = 8;

		// シールドが残っている場合は4ダメージ
		if (mBoss.GetShieldHP() > 0) {
			bossDamage = 2;
		}

		// 攻撃前のボスHP
		int oldHP = mBoss.GetHP();

		// 攻撃前のシールドHP
		int oldShieldHP = mBoss.GetShieldHP();

		// ボスへダメージを与える
		mBoss.TakeDamage(bossDamage);

		// シールドが破壊された場合
		if (oldShieldHP > 0 &&
			mBoss.GetShieldHP() == 0) {

			AudioManager::GetInstance().PlaySE(
				AudioManager::SE::kBarrierBreak
			);
		}
		// ボス本体がダメージを受けた場合
		else if (mBoss.GetHP() < oldHP) {

			AudioManager::GetInstance().PlaySE(
				AudioManager::SE::kEnemyDamage
			);
		}
		// シールドがダメージを受けた場合
		else if (mBoss.GetShieldHP() < oldShieldHP) {

			AudioManager::GetInstance().PlaySE(
				AudioManager::SE::kEnemyDamage
			);
		}
	}
}

void GameScene::CollectCorpses() {

	// 回収範囲
	const float collectRange = 7.0f;

	// 玉の大きさ
	const float baseRadius = 0.1f;
	const float radiusPerPower = 0.005f;
	const float maxRadius = 1.5f;

	// プレイヤーの位置
	const Vector3 playerPos = mPlayer.GetPosition();

	// ボスが現在食べている死体か確認する
	auto IsBossEatingCorpse = [&](const Enemy& enemy) {

		// ボスが食事中でなければ回収可能
		if (mBoss.GetState() != Boss::State::kEatCorpse) {
			return false;
		}

		// ボスが狙っている死体がなければ回収可能
		if (!mBoss.HasCorpseTarget()) {
			return false;
		}

		// 食事中の死体の位置
		const Vector3 target = mBoss.GetCorpseTargetPosition();

		// 確認する死体の位置
		const Vector3 pos = enemy.GetPosition();

		float dx = pos.x - target.x;
		float dz = pos.z - target.z;

		// 同じ位置の死体なら食事中と判断
		return dx * dx + dz * dz < 0.0001f;
		};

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

		// ボスが食べている最中の死体は回収しない
		if (IsBossEatingCorpse(enemy)) {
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

	// 玉の生成
	SoulOrb orb{};

	// 玉は地面の下から出現
	center.y = -0.5f;

	orb.position = center;

	// 玉に対応する墓の位置
	orb.gravePosition = center;
	orb.gravePosition.y = 0.0f;

	// 地面から上昇する設定
	orb.rising = true;

	// 到達する高さ
	orb.targetHeight = 1.5f;

	// 上昇速度
	orb.riseSpeed = 2.0f;

	// 死体の数
	orb.corpseCount = corpseCount;

	// 回収した死体の威力をすべて加算
	orb.power = totalPower;

	// 威力に応じて大きさを計算
	orb.radius = std::min(
		baseRadius +
		radiusPerPower * static_cast<float>(orb.power),
		maxRadius
	);

	// 上昇が完了するまでは発射しない
	orb.homing = false;

	// 玉を追加
	mOrbs.push_back(orb);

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

				// ボスが食べている死体は削除しない
				if (IsBossEatingCorpse(enemy)) {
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

void GameScene::UpdateOrbs(float dt) {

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
		// 玉が地面から上昇する処理
		// ----------------------------------------
		if (orb.rising && !orb.exploding) {

			// 少しずつ上昇する
			orb.position.y += orb.riseSpeed * dt;

			// 目標の高さに到達したら停止
			if (orb.position.y >= orb.targetHeight) {

				orb.position.y = orb.targetHeight;

				// 上昇完了
				orb.rising = false;
			}
		}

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
		if (!orb.rising && !orb.homing) {

			// 爆発までの時間を減らす
			orb.lifeTimer -= dt;

			// 時間切れで爆発
			if (orb.lifeTimer <= 0.0f) {

				// 爆発状態にする
				orb.exploding = true;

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
		// 玉の発射判定
		// ----------------------------------------
		
		// 上昇完了後だけ発射できる
		if (!orb.rising &&
			!orb.homing &&
			!mPlayer.IsDead() &&
			!mBoss.IsDead()) {

			// プレイヤーと玉の距離
			float dx = playerPos.x - orb.position.x;
			float dz = playerPos.z - orb.position.z;

			// 玉に触れる範囲
			float touchRange = orb.radius + playerRadius;

			// プレイヤーが玉に触れているか
			bool isTouching =
				dx * dx + dz * dz <=
				touchRange * touchRange;

			// 触れていればそのまま発射
			if (isTouching) {

				orb.homing = true;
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

			// 玉が当たる前のシールドHP
			int oldShieldHP = mBoss.GetShieldHP();

			// 玉によるダメージ
			mBoss.TakeDamage(orb.power, true);

			// バリアが割れた場合
			if (oldShieldHP > 0 &&
				mBoss.GetShieldHP() == 0) {

				AudioManager::GetInstance().PlaySE(
					AudioManager::SE::kBarrierBreak
				);
			}
			// 命中した玉を削除
			it = mOrbs.erase(it);
		}
		else {

			++it;
		}
	}
}

void GameScene::UpdateBossCorpseBehavior(float dt) {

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

void GameScene::UpdatePoseMode() {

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
		}
		else if (mSelectIndex == 1) {
			mSelectAlpha = 0.5f;
			mPauseCursorScale = { 250, 100 };
			mPauseCursorPos.y = 330;
		}
		else if (mSelectIndex == 2) {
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
			isClear = false;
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
	}
	else if (mSelectAlpha > 0.8f) {
		mAlphaSpeed *= -1;
	}

}


void GameScene::DrawHoldGUI() {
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


void GameScene::DrawAnimationLog() {
#ifdef USE_IMGUI
	if (ImGui::Begin("アニメーションのメモリログ")) {
		ImGui::Text("プレイヤーのメモリ：%d", playerIdol);
		ImGui::Text("ボスのメモリ：%d", bossAnimation);
	}
	ImGui::End();
#endif
}






void GameScene::UpdateBossIntro() {

	/*ボスの演出更新*/

	switch (mBossIntor)
	{
	case GameScene::kStart:
		mCinemaBarHeight++;
		if (mCinemaBarHeight >= mMaxCinemaBarHeight) {
			mCinemaBarHeight = mMaxCinemaBarHeight;
			mBossIntor = BossIntoro::kUpdate;
		}
		break;
	case GameScene::kUpdate:
	{
		Vector3 IntorPos = mBoss.GetPosition();
		IntorPos.y += 0.3f;
		mBoss.SetPosition(IntorPos);
		UpdateCamera();
		if (mBoss.GetPosition().y >= 0) {

			mBoss.SetPosition({ 0,0,5 });

			if (!isRiseStarted) {
				mEngine->ChangeAnimation(bossAnimation, bossShockWaveAttack, false);
				isRiseStarted = true;
			}

			if (mEngine->IsAnimationFinished(bossAnimation)) {
				mEngine->ChangeAnimation(bossAnimation, bossIdleAnimation, true);


				mBossIntor = BossIntoro::kEnd;
				isIntorEnd = true;
				isRiseStarted = false;
			}
		}
	}
	break;
	case GameScene::kEnd:
		mCinemaBarHeight-=2;
		if (mCinemaBarHeight <= 0) {
			mCinemaBarHeight = 0;
		}
		break;

	default:
		break;
	}

}


void GameScene::DrawEffect() {

	mEngine->DrawSprite(
		{ 0,0 }, 0, 1280, mCinemaBarHeight,
		{ 0.0f, 0.0f, 0.0f, 1.0f },
		poseBackground
	);
	mEngine->DrawSprite(
		{ 0,720 }, 0, 1280, (mCinemaBarHeight * -1.0f),
		{ 0.0f, 0.0f, 0.0f, 1.0f },
		poseBackground
	);

}


void GameScene::UpdateCamera() {

	Vector3 playerPos = mPlayer.GetPosition();
	Vector3 bossPos = mBoss.GetPosition();

	float dx = bossPos.x - mEngine->GetCamera().GetPosition().x;
	float dy = horizontalDistance - mEngine->GetCamera().GetPosition().y;
	float dz = bossPos.z - mEngine->GetCamera().GetPosition().z;

	float lenght = std::sqrt(dx * dx + dz * dz);
	if (lenght <= 0.001f) {
		lenght = 1;
	}

	maxRand -= mDecayValue;
	
	if (maxRand <= 0) {
		maxRand = 0;
	}

	float randX = mEngine->RandomFloat(minRand, maxRand );
	float randY = mEngine->RandomFloat(minRand, maxRand );

	mEngine->GetCamera().SetCameraRot({ atan2(-dy,lenght),atan2(dx,dz),0 });
	mEngine->GetCamera().SetCameraPos({ bossPos.x+ randX,(horizontalDistance + lenght * 0.02f)+ randY,bossPos.z - lenght });

}
