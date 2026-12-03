#include "GameClear.h"

void GameClear::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	gameClearUI = mEngine->LoadTexture("resources/GameUI/GameClear.png");

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

}

void GameClear::Update(float dt) {

	mFade->Update();

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		if (mEngine->GetInput().GetKeyDown(VK_SPACE) ||
			mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_A)) {
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese=Phese::kFadeOut;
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

void GameClear::Draw() {

	mFade->Draw();

	mEngine->DrawSprite(
		{ 0,0 },0,1,1,
		{ 1,1,1,1 },
		gameClearUI
	);

}

GameClear::~GameClear() {
	delete mFade;
	gameClearUI = -1;
}
