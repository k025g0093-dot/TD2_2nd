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

	~TitleScene();
private:

	void UpdateTitleUI();

	void DrawImGui();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	//素材（モデルど）int型で指定

	/*天球と地面のモデル*/
	int mSkyDomeDarkModel = -1;
	int field = -1;

	/*天球と地面が見えるカメラの位置*/
	Vector3 mCameraPos = { 0.0f, 2.0f, -6.0f };
	Vector3 mCameraRot = { 0.15f, 0.0f, 0.0f };

	/*タイトルのプレイヤーのモデルとアニメーション*/
	int mTitlePlayerModel = -1;
	int mTitlePlayerAnimation = -1;
	int mTitlePlayerAnimator = -1;

	/*タイトルのプレイヤーの位置と向き（少し中央寄りに置き、カメラの方を向かせる）*/
	Vector3 mTitlePlayerPos = { 1.2f, 0.0f, 0.0f };
	Vector3 mTitlePlayerRot = { 0.0f, -1.5707963f, 0.0f };

	/*プレイヤーの近くに建てる墓石*/
	int mGraveModel = -1;
	Vector3 mGravePos = { 2.4f, 0.0f, 0.8f };
	Vector3 mGraveRot = { 0.0f, 2.8f, 0.0f };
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

