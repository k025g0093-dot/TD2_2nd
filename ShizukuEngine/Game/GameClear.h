#pragma once
#include "IScene.h"
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"

class GameClear : public IScene
{

public:

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

	bool IsTitle()const { return isTitle; }

	~GameClear();

private:
	void UpdateGameClearUI();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	//素材（モデルど）int型で指定

	/*天球と地面のモデル*/
	int mSkyDomeDarkModel = -1;
	int field = -1;

	/*天球と地面が見えるカメラの位置*/
	Vector3 mCameraPos = { 0.0f, 3.0f, -10.0f };
	Vector3 mCameraRot = { 0.2f, 0.0f, 0.0f };
	int gameClearUI = 0;
	int selectUI = 0;

	//ゲームの状態
	bool isFinished = false;

	/*各シーンへの移動*/

	bool isTitle = false;

	Vector2 mPauseCursorPos = { 440,307 };
	Vector2 mPauseCursorScale = { 370,100 };
	int mSelectIndex = 0;
	int mMaxSelectIndex = 2;
	float mSelectAlpha = 0.7f;
	float mAlphaSpeed = 0.012f;
};

