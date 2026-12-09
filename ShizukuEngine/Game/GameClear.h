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

	/*シャベルの持ち方調整用GUI（Drawの中で呼ぶ）*/
	void DrawShovelHoldGUI();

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

	/*クリア用のプレイヤーのモデルとアニメーション（PlayerClear.fbxのポーズ）*/
	int mClearPlayerModel = -1;
	int mClearPlayerAnimation = -1;
	int mClearPlayerAnimator = -1;

	/*クリア用の墓石だけのモデル（PlayerClear2.fbx）*/
	int mClearGraveModel = -1;

	/*ソケット式で右手に持たせるシャベル*/
	int mShovelModel = -1;
	int mRightHandBoneIndex = -1;
	/*シャベルの持ち方（ゲームシーンの待機時と同じ値から調整する）*/
	Vector3 mShovelHoldPos = { -0.03f, -0.020f, 0.03f };
	Vector3 mShovelHoldRot = { -0.770f, -0.520f, 1.620f };
	Vector3 mShovelHoldScale = { 1.0f, 1.0f, 1.0f };

	/*クリア用のプレイヤーの位置と向き（文字にかからないように右側に置き、カメラの方を向かせる）*/
	Vector3 mClearPlayerPos = { 2.0f, 0.0f, 0.0f };
	Vector3 mClearPlayerRot = { 0.0f, 3.14159265f, 0.0f };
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

