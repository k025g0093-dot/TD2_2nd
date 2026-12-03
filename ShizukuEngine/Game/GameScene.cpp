#include "GameScene.h"

#include <cmath>
#include <cstdio>
#include <Windows.h>
#include <algorithm>

void GameScene::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

	//モデル読み込み
	field = mEngine->LoadModel("resources/field/field.obj");
	player = mEngine->LoadSkinnedModel("resources/PlayerMaru/PlayerMaru.fbx");
	dancce= mEngine->LoadAnimation("resources/PlayerMaru/PlayerMaru.fbx", player);
	playerAttack = mEngine->LoadAnimation("resources/PlayerMaru/PlayerAttackMotion.fbx", player);
	dancce = mEngine->CreateAnimator(dancce);
	weapon = mEngine->LoadModel("resources/Shovel/Shovel.fbx");

	

	mPlayer.Initialize(player, dancce, weapon, Vector3{ 0.0f,0.0f,0.0f });

	/*アニメーションの種類に応じてセッターでアニメーションを取得*/
	mPlayer.SetIdleAnimation(dancce);
	mPlayer.SetAttackAnimation(playerAttack);

	/*武器などを持たせる時に使うもの*/
	mRighitHandBoneIndex = mEngine->GetBoneIndex(player, "rightHand");
	mPlayer.SetRighitHandBoneIndex(mRighitHandBoneIndex);



	// 敵
	enemy = mEngine->LoadSkinnedModel("resources/Zako/Zako.fbx");
	enemyAnimation = mEngine->LoadAnimation("resources/Zako/Zako.fbx", enemy);
	enemyAnimation = mEngine->CreateAnimator(enemyAnimation);

	// エリート敵
	eliteModel = mEngine->LoadSkinnedModel("resources/Zako/Zako.fbx");
	eliteAnimation = mEngine->LoadAnimation("resources/Zako/Zako.fbx", eliteModel);
	eliteAnimation = mEngine->CreateAnimator(eliteAnimation);

	// ボス
	bossModel = mEngine->LoadSkinnedModel("resources/Zako/Zako.fbx");
	bossAnimation = mEngine->LoadAnimation("resources/Zako/Zako.fbx", bossModel);
	bossAnimation = mEngine->CreateAnimator(bossAnimation);

	mBoss.Initialize(bossModel, bossAnimation, { 5.0f, 0.0f, 5.0f });

	// ザコ敵の初期化
	mEnemies.clear();

	mSpawnTimer = 0.0f;
	mSpawnCount = 0;

	/*カメラの初期化*/
	mFollowCamera.Initialize(mPlayer.GetPosition());
	mEngine->GetCamera().SetCameraRot(
		mFollowCamera.UpdateRotate({ 0,0,0 })
	);
	mEngine->GetCamera().SetCameraPos(
		mFollowCamera.UpdatePos(mPlayer.GetPosition())
	);

}

void GameScene::Update(float dt) {

	mFade->Update();

	/*武器のソケットを一回更新するためのコード*/
	mPlayerSocketMatrix = mEngine->GetSocketMatrix(
		mRighitHandBoneIndex, dancce,
		holdPos, holdRot, holdScale,
		mPlayer.GetPosition(), {0,mPlayer.GetRotationY(),0}, mPlayer.GetScale()
	);
	/*ソケットのマトリックスを入れる*/
	mPlayer.SetWeaponMatrix(mPlayerSocketMatrix);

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

		if (mEngine->GetInput().GetKeyDown(VK_CONTROL)) {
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

void GameScene::Draw() {

	mFade->Draw();

	mPlayer.Draw(mEngine);

	if (!mBoss.IsDead()) {
		mBoss.Draw(mEngine);
	}

	for (Enemy& enemy : mEnemies) {
		enemy.Draw(mEngine);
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
}

GameScene::~GameScene() {
	delete mFade;
	mFade = nullptr;
	mEngine->ReleaseAnimator(dancce);
	mEngine->ReleaseAnimator(enemyAnimation);
	mEngine->ReleaseAnimator(eliteAnimation);
	mEngine->ReleaseAnimator(bossAnimation);

}

void GameScene::Run(float dt) {



	PlayerCommand cmd = mInputMapper.Make(mEngine->GetInput(),dt);

	mEngine->GetCamera().SetCameraRot(
		mFollowCamera.UpdateRotate(cmd.aim)
	);

	mPlayer.Update(cmd, mFollowCamera.GetYaw(), dt);

	/*武器のソケットを一回更新するためのコード*/
	mPlayerSocketMatrix = mEngine->GetSocketMatrix(
		mRighitHandBoneIndex, dancce,
		holdPos, holdRot, holdScale,
		mPlayer.GetPosition(), { 0, mPlayer.GetRotationY(), 0 }, mPlayer.GetScale()
	);
	/*ソケットのマトリックスを入れる*/
	mPlayer.SetWeaponMatrix(mPlayerSocketMatrix);

	mEngine->GetCamera().SetCameraPos(
		mFollowCamera.UpdatePos(mPlayer.GetPosition())
	);

	// ボスが生きている場合だけ更新
	if (!mBoss.IsDead()) {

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
			enemy.Update(mPlayer.GetPosition(), dt);
		}
	}

	// 当たり判定
	AllCollision();
}

void GameScene::SpawnEnemy() {

	Vector3 spawnPosition{};

	// フィールドの四隅付近から順番に出現
	switch (mSpawnCount % 4) {

	case 0:
		spawnPosition = { 50.0f, 0.0f, 50.0f };
		break;

	case 1:
		spawnPosition = { -50.0f, 0.0f, 50.0f };
		break;

	case 2:
		spawnPosition = { 50.0f, 0.0f, -50.0f };
		break;

	case 3:
		spawnPosition = { -50.0f, 0.0f, -50.0f };
		break;
	}

	// 敵の種類
	Enemy::Type type = Enemy::Type::kChase;

	// 5体に1体を遠距離型にする
	if (mSpawnCount % 5 == 1) {
		type = Enemy::Type::kRanged;
	}

	// ザコ敵生成
	Enemy newEnemy;

	newEnemy.Initialize(
		enemy,
		enemyAnimation,
		spawnPosition,
		type
	);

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
			spawnPosition.x, -95.0f, 95.0f
		);

		spawnPosition.z = std::clamp(
			spawnPosition.z, -95.0f, 95.0f
		);

		spawnPosition.y = 0.0f;

		// エリート敵生成
		Enemy elite;

		elite.Initialize(
			eliteModel,
			eliteAnimation,
			spawnPosition,
			Enemy::Type::kElite
		);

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
		dancce,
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

					mPlayer.TakeDamage(1);

				}
			}
		}

		// 遠距離ザコ
		else if (enemy.GetType() == Enemy::Type::kRanged) {

			if (enemy.CheckBulletHit(mPlayer.GetPosition(), 1.0f)) {

				mPlayer.TakeDamage(1);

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
		dancce,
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

			if (mPlayer.TakeDamage(1)) {

				OutputDebugStringA(
					"Boss Shockwave Hit!\n"
				);
			}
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

			if (mPlayer.TakeDamage(1)) {

				OutputDebugStringA(
					"Boss Jump Hit!\n"
				);
			}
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
	if (!mPlayer.IsAttackThisFrame()) {
		return;
	}

	// プレイヤーの位置
	Vector3 playerPosition = mPlayer.GetPosition();

	// 攻撃距離
	float attackRange = mPlayer.GetAttackRange();

	// 攻撃角度
	float attackHalfAngle = mPlayer.GetAttackHalfAngle();

	// プレイヤーの向き
	float playerYaw = mPlayer.GetRotationY();

	// 1回の攻撃ダメージ
	const int attackDamage = 1;

	// 扇形の攻撃範囲に入っているか調べる
	auto IsInAttackRange = [&](const Vector3& targetPosition) {

		// プレイヤーから対象への方向
		float dx = targetPosition.x - playerPosition.x;
		float dz = targetPosition.z - playerPosition.z;

		// 対象までの距離
		float distance = std::sqrt(
			dx * dx + dz * dz
		);

		// 攻撃範囲より遠い場合
		if (distance > attackRange) {
			return false;
		}

		// 同じ位置にいる場合
		if (distance <= 0.001f) {
			return true;
		}

		// 対象がいる角度
		float targetAngle = std::atan2(dx, dz);

		// プレイヤー正面との角度差
		float angleDiff = targetAngle - playerYaw;

		// -π ～ π に補正
		angleDiff = std::atan2(
			std::sin(angleDiff),
			std::cos(angleDiff)
		);

		// 扇形の範囲内か判定
		return std::abs(angleDiff) <= attackHalfAngle;

		};

	// 通常敵・遠距離敵・エリート敵
	for (Enemy& enemy : mEnemies) {

		// すでに倒れている敵は無視
		if (enemy.IsDead()) {
			continue;
		}

		// 攻撃範囲内ならダメージ
		if (IsInAttackRange(enemy.GetPosition())) {

			enemy.TakeDamage(attackDamage);

			OutputDebugStringA(
				"Player Attack Hit Enemy\n"
			);
		}
	}

	// ボスの攻撃判定
	if (!mBoss.IsDead()) {

		if (IsInAttackRange(mBoss.GetPosition())) {

			mBoss.TakeDamage(attackDamage);

			OutputDebugStringA(
				"Player Attack Hit Boss\n"
			);
		}
	}
}