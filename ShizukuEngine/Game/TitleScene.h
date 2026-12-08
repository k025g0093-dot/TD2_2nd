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
	bool IsTutorial()const { return isTutorial; }
	bool IsPlayGame()const { return isPlayGame; }
	bool IsGameEnd()const { return isGameEmd; }
private:

	void UpdateTitleUI();

	void DrawImGui();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	//素材（モデルど）int型で指定
	int mTitleUI = -1;
	int mTutorialClearTitle = -1;
	int mSelectUI = -1;

	//ゲームの状態
	bool isFinished = false;
	bool isTutorialEnd = false;
	bool isTutorial = false;
	bool isPlayGame = false;
	bool isGameEmd = false;

	/*タイトルの選択UI*/
	Vector2 mPauseCursorPos = { 77,318 };
	Vector2 mPauseCursorScale = { 372,75 };
	int mSelectIndex = 0;
	int mMaxSelectIndex = 3;
	float mSelectAlpha = 0.7f;
	float mAlphaSpeed = 0.012f;

};

