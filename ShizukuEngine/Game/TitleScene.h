#pragma once
#include "IScene.h"
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"
#include <string>
#include <fstream>
#include <sstream>

class TitleScene : public IScene
{

public:

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;
	
	bool IsFinished()const { return isFinished; }

	bool IsTutorialEndFlag()const { return isTutorialEnd; }
	bool IsPlayGame()const { return isPlayGame; }
private:
	bool TutorialEnd();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	//素材（モデルど）int型で指定


	//ゲームの状態
	bool isFinished = false;
	bool isTutorialEnd = false;

	bool isPlayGame = false;
};

