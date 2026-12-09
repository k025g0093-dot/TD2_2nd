#pragma once
#include "IScene.h"
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"

class GameOver : public IScene
{

public:

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

	bool IsTitle()const { return isTitle; }

	~GameOver();

private:
	void UpdateGameOverUI();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	//素材（モデルど）int型で指定

	/*天球と地面のモデル*/
	int mSkyDomeDarkModel = -1;
	int field = -1;

	/*敵の墓石のモデル*/
	int mGraveModel = -1;

	/*墓石を置く位置（文字にかからないように画面の左右に置く）*/
	static constexpr int kGraveCount = 4;
	Vector3 mGravePositions[kGraveCount] = {
		{ -7.0f, 0.0f, 2.0f },
		{ -5.0f, 0.0f, 5.0f },
		{  5.0f, 0.0f, 5.0f },
		{  7.0f, 0.0f, 2.0f },
	};
	/*墓石の向き（少しずつ傾けて並べる）*/
	float mGraveRotY[kGraveCount] = { 0.3f, -0.2f, 0.2f, -0.3f };

	/*ゲームオーバー画面のカメラ*/
	Vector3 mCameraPos = { 0.0f, 3.0f, -10.0f };
	Vector3 mCameraRot = { 0.2f, 0.0f, 0.0f };


	int selectUi = -1;
	int gameOverUI = 0;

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

