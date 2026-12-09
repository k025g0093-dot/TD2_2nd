#include "GameClear.h"
#include "../ShizukuEngine/Engine/Sound/AudioManager.h"
#ifdef USE_IMGUI
#include <imgui.h>
#endif

void GameClear::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	AudioManager::GetInstance().Initialize();

	AudioManager::GetInstance().PlayBGM(
		AudioManager::BGM::kClear
	);

	selectUI = mEngine->LoadTexture("resources/white1x1.png");
	gameClearUI = mEngine->LoadTexture("resources/GameUI/GameClear.png");

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

	/*天球と地面を読み込む*/
	field = mEngine->LoadModel("resources/Jimen/Jimen.fbx");
	mSkyDomeDarkModel = mEngine->LoadModel("resources/SkyDomeDark/SkyDomeDark.fbx");

	/*クリア用のプレイヤーのモデルとアニメーション*/
	mClearPlayerModel = mEngine->LoadSkinnedModel("resources/PlayerKuro/PlayerClear.fbx");
	mClearPlayerAnimation = mEngine->LoadAnimation("resources/PlayerKuro/PlayerClear.fbx", mClearPlayerModel);
	mClearPlayerAnimator = mEngine->CreateAnimator(mClearPlayerAnimation);

	/*クリア用の墓石だけのモデル*/
	mClearGraveModel = mEngine->LoadModel("resources/PlayerKuro/PlayerClear2.fbx");

	/*シャベルと、持たせる右手のボーン*/
	mShovelModel = mEngine->LoadModel("resources/Shovel/Shovel.fbx");
	mRightHandBoneIndex = mEngine->GetBoneIndex(mClearPlayerModel, "rightHand");

	/*前のシーンのカメラのままにならないようにカメラを固定する*/
	mEngine->GetCamera().SetCameraPos(mCameraPos);
	mEngine->GetCamera().SetCameraRot(mCameraRot);

}

void GameClear::Update(float dt) {

	AudioManager::GetInstance().Update();

	mFade->Update();

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		UpdateGameClearUI();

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

void GameClear::Draw() {

	mFade->Draw();

	/*天球*/
	mEngine->DrawModel(
		mSkyDomeDarkModel,
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 1,1,1 },
		{ 1.0f, 1.0f, 1.0f, 1.0f },
		false
	);

	/*地面*/
	mEngine->DrawModel(
		field,
		{ 0,0,0 },
		{ 0,0,0 },
		{ 1,1,1 },
		{ 1,1,1,1 }
	);

	/*クリア用のプレイヤー*/
	mEngine->DrawSkinnedModel(
		mClearPlayerModel,
		mClearPlayerAnimator,
		mClearPlayerPos,
		mClearPlayerRot,
		{ 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f, 1.0f }
	);

	/*右手のボーンに合わせてシャベルを持たせる*/
	Matrix4x4 shovelMatrix = mEngine->GetSocketMatrix(
		mRightHandBoneIndex, mClearPlayerAnimator,
		mShovelHoldPos, mShovelHoldRot, mShovelHoldScale,
		mClearPlayerPos, mClearPlayerRot, { 1.0f, 1.0f, 1.0f }
	);
	mEngine->DrawSocketModel(
		mShovelModel,
		shovelMatrix,
		{ 1.0f, 1.0f, 1.0f, 1.0f }, -1
	);

	/*シャベルの持ち方調整用GUI*/
	DrawShovelHoldGUI();

	/*墓石（Blenderでプレイヤーと同じ場所に作ってある前提で、プレイヤーと同じ位置・向きに置く）*/
	mEngine->DrawModel(
		mClearGraveModel,
		mClearPlayerPos,
		mClearPlayerRot,
		{ 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f, 1.0f }
	);

	mEngine->DrawSprite(
		mPauseCursorPos, 0, mPauseCursorScale.x, mPauseCursorScale.y,
		{ 0.3f, 0.3f, 0.3f, mSelectAlpha },
		selectUI
	);

	mEngine->DrawSprite(
		{ 0,0 },0,1280,720,
		{ 1,1,1,1 },
		gameClearUI
	);

}

GameClear::~GameClear() {
	delete mFade;

	/*アニメーターのメモリを消す*/
	mEngine->ReleaseAnimator(mClearPlayerAnimator);
	gameClearUI = -1;
}

void GameClear::UpdateGameClearUI() {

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
			mPauseCursorScale = { 370,100 };
			mPauseCursorPos.y = 307;
		}
		else if (mSelectIndex == 1) {
			mSelectAlpha = 0.5f;
			mPauseCursorScale = { 203,85 };
			mPauseCursorPos.y = 437;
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
			mPhese = Phese::kFadeOut;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			isTitle = false;
			break;
		case 1:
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

void GameClear::DrawShovelHoldGUI() {
#ifdef USE_IMGUI
	if (ImGui::Begin("シャベルの持ち方（クリア）")) {

		ImGui::TextDisabled("回転はラジアン");
		ImGui::DragFloat3("位置", &mShovelHoldPos.x, 0.01f);
		ImGui::DragFloat3("回転", &mShovelHoldRot.x, 0.01f);
		ImGui::DragFloat3("スケール", &mShovelHoldScale.x, 0.01f, 0.01f, 10.0f);
	}
	ImGui::End();
#endif
}
