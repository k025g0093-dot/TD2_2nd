#include "GameClear.h"
#include "../ShizukuEngine/Engine/Sound/AudioManager.h"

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
