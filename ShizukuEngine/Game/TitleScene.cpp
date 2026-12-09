#include "TitleScene.h"
#include "../ShizukuEngine/Engine/Sound/AudioManager.h"

void TitleScene::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	// AudioManager初期化
	AudioManager::GetInstance().Initialize();

	// タイトルBGM
	AudioManager::GetInstance().PlayBGM(
		AudioManager::BGM::kTitle
	);

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

	/*天球と地面を読み込む*/
	field = mEngine->LoadModel("resources/Jimen/Jimen.fbx");
	mSkyDomeDarkModel = mEngine->LoadModel("resources/SkyDomeDark/SkyDomeDark.fbx");

	/*タイトルのプレイヤーのモデルとアニメーション*/
	mTitlePlayerModel = mEngine->LoadSkinnedModel("resources/PlayerKuro/PlayerTitle.fbx");
	mTitlePlayerAnimation = mEngine->LoadAnimation("resources/PlayerKuro/PlayerTitle.fbx", mTitlePlayerModel);
	mTitlePlayerAnimator = mEngine->CreateAnimator(mTitlePlayerAnimation);

	/*墓石*/
	mGraveModel = mEngine->LoadModel("resources/Gravestone/Gravestone.fbx");

	/*前のシーンのカメラのままにならないようにカメラを固定する*/
	mEngine->GetCamera().SetCameraPos(mCameraPos);
	mEngine->GetCamera().SetCameraRot(mCameraRot);

	mSelectUI = mEngine->LoadTexture("resources/white1x1.png");
	mTitleUI = mEngine->LoadTexture("resources/GameUI/TitleUi.png");
	mTutorialClearTitle = mEngine->LoadTexture("resources/GameUI/TutorialClealTitleUi.png");


	std::ifstream outputTutorialData("resources/tutorialData.csv");
	std::string line;

	if (outputTutorialData.is_open()) {
		while (getline(outputTutorialData, line))
		{
			std::stringstream ss(line);
			std::string value;

			while (std::getline(ss, value, ','))
			{
				isTutorialEnd = (value == "true");
			}
		}
		outputTutorialData.close();
	}
	else {
		std::cerr << "ファイルが存在しません" << std::endl;
	}

}

void TitleScene::Update(float dt) {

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
		UpdateTitleUI();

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

void TitleScene::Draw() {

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

	/*タイトルのプレイヤー*/
	mEngine->DrawSkinnedModel(
		mTitlePlayerModel,
		mTitlePlayerAnimator,
		mTitlePlayerPos,
		mTitlePlayerRot,
		{ 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f, 1.0f }
	);

	/*プレイヤーの近くの墓石*/
	mEngine->DrawModel(
		mGraveModel,
		mGravePos,
		mGraveRot,
		{ 1.0f, 1.0f, 1.0f },
		{ 1.0f, 1.0f, 1.0f, 1.0f }
	);

	mEngine->DrawSprite(
		mPauseCursorPos, 0, mPauseCursorScale.x, mPauseCursorScale.y,
		{ 0.3f, 0.3f, 0.3f, mSelectAlpha },
		mSelectUI
	);

	mEngine->DrawSprite(
		{ 0,0 }, 0, 1280, 720,
		{ 1,1,1,1 },
		(!isTutorialEnd) ? mTitleUI : mTutorialClearTitle
	);

	DrawImGui();

}

TitleScene::~TitleScene() {

	/*アニメーターのメモリを消す*/
	mEngine->ReleaseAnimator(mTitlePlayerAnimator);
}

void TitleScene::UpdateTitleUI() {

	int nextIndex = mSelectIndex;

	if (mEngine->GetInput().GetKeyDown('W')
		|| mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_DPAD_UP)) {
		if (isTutorialEnd) {
			nextIndex = mSelectIndex - 1;
		}
		else {
			nextIndex = mSelectIndex - 2;
		}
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

		if (isTutorialEnd) {
			nextIndex = mSelectIndex + 1;
		}
		else {
			nextIndex = mSelectIndex + 2;
		}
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
			mPauseCursorPos.y = 318;
		}
		else if (mSelectIndex == 1) {
			mSelectAlpha = 0.5f;
			mPauseCursorPos.y = 403;
		}
		else if (mSelectIndex == 2) {
			mSelectAlpha = 0.5f;
			mPauseCursorPos.y = 485;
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
			isTutorial = true;
			break;
		case 1:
			mPhese = Phese::kFadeOut;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			isTutorial = false;
			break;
		case 2:

			mPhese = Phese::kFadeOut;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			isGameEmd = true;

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

void TitleScene::DrawImGui() {

#ifdef USE_IMGUI

	ImGui::Begin("選択カーソルの位置表示");
	ImGui::DragFloat2("位置##チュートリアル", &mPauseCursorPos.x, 1.0f);
	ImGui::DragFloat2("立幅と横幅##チュートリアル", &mPauseCursorScale.x, 1.0f);
	ImGui::End();

#endif // USE_IMGUI


}
