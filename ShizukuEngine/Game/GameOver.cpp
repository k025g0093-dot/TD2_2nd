#include "GameOver.h"
#include "../ShizukuEngine/Engine/Sound/AudioManager.h"

void GameOver::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	AudioManager::GetInstance().Initialize();

	AudioManager::GetInstance().PlayBGM(
		AudioManager::BGM::kGameOver
	);

	selectUi = mEngine->LoadTexture("resources/white1x1.png");
	gameOverUI= mEngine->LoadTexture("resources/GameUI/GameOver.png");

	/*敵の墓石を読み込む*/
	mGraveModel = mEngine->LoadModel("resources/Gravestone/Gravestone.fbx");

	/*前のシーンのカメラのままだと墓石が映らないので、墓石が見える位置に固定する*/
	mEngine->GetCamera().SetCameraPos(mCameraPos);
	mEngine->GetCamera().SetCameraRot(mCameraRot);

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

	/*天球と地面を読み込む*/
	field = mEngine->LoadModel("resources/Jimen/Jimen.fbx");
	mSkyDomeDarkModel = mEngine->LoadModel("resources/SkyDomeDark/SkyDomeDark.fbx");

}

void GameOver::Update(float dt) {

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

		UpdateGameOverUI();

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

void GameOver::Draw() {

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

	/*敵の墓石を並べる*/
	for (int i = 0; i < kGraveCount; i++) {
		mEngine->DrawModel(
			mGraveModel,
			mGravePositions[i],
			{ 0.0f, mGraveRotY[i], 0.0f },
			{ 1.0f, 1.0f, 1.0f },
			{ 1.0f, 1.0f, 1.0f, 1.0f }
		);
	}

	mEngine->DrawSprite(
		mPauseCursorPos, 0, mPauseCursorScale.x, mPauseCursorScale.y,
		{ 0.3f, 0.3f, 0.3f, mSelectAlpha },
		selectUi
	);

	mEngine->DrawSprite(
		{ 0,0 }, 0, 1280, 720,
		{ 1, 1, 1, 1 },
		gameOverUI
	);

}

GameOver::~GameOver() {
	delete mFade;
	gameOverUI = -1;
}

void GameOver::UpdateGameOverUI() {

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

			isTitle= false;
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

