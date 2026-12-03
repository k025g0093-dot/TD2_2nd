#include "GameOver.h"

void GameOver::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	gameOverUI= mEngine->LoadTexture("resources/GameUI/GameOver.png");

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

}

void GameOver::Update(float dt) {

	mFade->Update();

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		if (mEngine->GetInput().GetKeyDown(VK_SPACE)||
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

void GameOver::Draw() {

	mFade->Draw();
	mEngine->DrawSprite(
		{ 0,0 }, 0, 1280, 720,
		{ 1, 1, 1, 1 },
		gameOverUI
	);
}

GameOver::~GameOver() {
	delete mFade;
	//gameOverUI = -1;
}
