#include "ShizukuEngine.h"
#include "Collision/BoneCollider.h"

using namespace std;
//インスタンス初期化
ShizukuEngine* ShizukuEngine::mInstance = nullptr;

void ShizukuEngine::GetInstance(int width, int Height, wstring WinName) {
	if (mInstance == nullptr) {
		//インスタンスがない場合はnewをする
		mInstance = new ShizukuEngine(Height, width, WinName);
	}
}

ShizukuEngine::ShizukuEngine(int width, int Height, wstring WinName) {
	mHeight = Height;
	mWidth = width;
	mWinApp.InitWindow(width, Height, WinName);
	Initialize(width, Height);
}

//初期化関数
void ShizukuEngine::Initialize(int width, int Height) {

	// COM は Windows 機能を使うために先に初期化しておく
	HRESULT hrCo = CoInitializeEx(0, COINIT_MULTITHREADED);
	// ログ用フォルダの作成とログ初期化
	std::filesystem::create_directory("logs");
	InitializeLog();

	mClock.InitializeFixFPS();

#ifdef _DEBUG
	mDebugLayer.EnableDebugLayer();
#endif
	//ファクトリーとobjectの初期化
	mDX12Context.InitDXGIFactory(mWinApp.GetHwnd());
	mDX12Context.CreateCommandObjects(mWinApp.GetHwnd(), mHeight, mWidth);
	//テクスチャマネジャの初期化
	mTextureManager.Initialize(
		mDX12Context.GetDevice(),
		mDX12Context.GetDescriptorHeap(),
		mDX12Context.GetCommandList()
	);

	mTextureManager.LoadTexture("resources/white1x1.png");
	/*ライトマネージャーの初期化*/
	mLightManager.Initialize(mDX12Context.GetDevice());
	/*モデルマネージャーの初期化*/
	mModelManager.Initialize(mDX12Context.GetDevice(), &mTextureManager);
	/*ランダムエンジンの初期化*/
	mRandomEngine = new RandomEngine();

	/*テクスチャのRTVの作成*/
	mRenderTexture.CreateSceneRtv(
		mDX12Context.GetDevice(),
		&mTextureManager,
		width,
		Height
	);

	//レンダーリクエストの初期化
	mRenderRequests.CreateOrthographicMatrix(width, Height);
	mRenderRequests.InitRender(
		mDX12Context.GetDevice(),
		&mTextureManager,
		&mLightManager,
		&mDX12Context,
		&mRenderTexture);


	/*マウス固定機能*/
	mInput.SetWindow(mWinApp.GetHwnd());


	//ImGuiの初期化
#ifdef USE_IMGUI

	mImGuiManager.Initialize(
		mWinApp.GetHwnd(),
		mDX12Context.GetDevice(),
		mDX12Context.GetCommandQueue(),
		mDX12Context.GetDescriptorHeap(),
		TextureManager::kImGuiReserved,
		DXGI_FORMAT_R8G8B8A8_UNORM,
		DXGI_FORMAT_UNKNOWN
	);
#endif // USE_IMGUI

	mSound = new Sound;

#ifdef _DEBUG
	mDebugLayer.SetupInfoQueue(mDX12Context.GetDevice());
#endif
}


int ShizukuEngine::LoadTexture(const std::string& filePath) {
	//画像ファイルの読み込む
	return mTextureManager.LoadTexture(filePath);
}

int ShizukuEngine::LoadModel(const std::string& filePath) {
	//モデルファイルの読み込む
	return mModelManager.Load(filePath);
}

int ShizukuEngine::LoadSkinnedModel(const std::string& filePath) {
	//スキン読み込み
	return mModelManager.LoadSkinnedModel(filePath);
}

SoundData ShizukuEngine::LoadSound(const char* filePath) {
	/*サウンドのロード関数*/
	return mSound->SoundLoad(filePath);
}

void ShizukuEngine::SoundPlay(SoundData soundData) {
	/*音楽再生*/
	mSound->SoundPlayer(soundData);
}

void ShizukuEngine::OnFileDropped(const std::wstring& path) {

	std::filesystem::path filePath(path);
	std::string ext = filePath.extension().string();
	std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

	if (ext == ".png" || ext == ".jpg") {
		std::string pathStr = ConvertString(path); // パスを文字列に変換する
		OutputDebugStringA(("Texture Loaded: " + pathStr + "\n").c_str());
	}
	else {

		std::string dir = filePath.parent_path().string();
		std::string filename = filePath.filename().string();
		std::string modelPath = "resources/" + dir + "/" + filename;

		int model = mModelManager.Load(modelPath);
		int skinnedModel = mModelManager.LoadSkinnedModel(modelPath);

		if (model != -1 || skinnedModel != -1) {

		}

	}
}

int ShizukuEngine::CreateEmitter(const Emitter& emitter, int modelIndex, Vector4 color, bool isFixedColor) {

	auto particleEmitter = std::make_unique<ParticleEmitter>();
	particleEmitter->CreateEmitter(emitter, color, isFixedColor);

	mEmitters.push_back({ std::move(particleEmitter),modelIndex });
	return static_cast<int>(mEmitters.size()) - 1;
}

int ShizukuEngine::CreateGPUEmitter(const Emitter& emitter, int modelIndex, Vector4 color, bool isFixedColor) {

	auto particleEmitter = std::make_unique<GPUParticleEmitter>();
	MeshModel* model = mModelManager.Get(modelIndex);
	if (model == nullptr) { return -1; }//モデルが見つからない場合はリターンする
	particleEmitter->CreateEmitter(emitter, mDX12Context.GetDevice(), &mTextureManager, model->GetTextureIndex(), model, color, isFixedColor);

	mGPUEmitters.push_back(std::move(particleEmitter));
	return static_cast<int>(mGPUEmitters.size()) - 1;
}


int ShizukuEngine::CreateAccelerationField(const AccelerationField& field, int emitterIndex) {
	if (emitterIndex < 0 || emitterIndex >= mEmitters.size()) {
		return -1; // 無効なインデックスの場合はエラーコードを返す
	}
	mEmitters[emitterIndex].emitter->SetAccelerationField(field);
	return 0; // 成功
}

int ShizukuEngine::LoadAnimation(const std::string& animationPath, int skinnedModel)
{
	SkinnedModel* model = mModelManager.GetSkinned(skinnedModel);
	if (model == nullptr)return -1;

	auto animationModel = std::make_unique<Animation>();
	animationModel->Initialize(animationPath, model);
	mAnimations.push_back(std::move(animationModel));
	return static_cast<int>(mAnimations.size()) - 1;
}


int ShizukuEngine::CreateAnimator(int animation) {
	if (animation < 0) { return -1; }
	int freeSlot{};
	auto animator = std::make_unique<Animator>();
	animator->Initialize(mAnimations[animation].get());
	/*アニメーターの空きがあるかつフリースロットに空きがある場合は優先的に入れる*/
	if (!mFreeAnimatorSlots.empty()) {
		/*スロットの番号を取得*/
		freeSlot = mFreeAnimatorSlots.back();
		/*スロットからリストを削除*/
		mFreeAnimatorSlots.pop_back();
		/*該当のスロットにアニメーターを格納*/
		mAnimators[freeSlot] = std::move(animator);
		mRenderRequests.EnsureSkinnedCapacity(static_cast<int>(mAnimators.size()));
		return static_cast<int>(freeSlot);
	}
	else {
		/*空きがない場合は後ろに追加していく*/
		mAnimators.push_back(std::move(animator));
	}
	mRenderRequests.EnsureSkinnedCapacity(static_cast<int>(mAnimators.size()));
	return static_cast<int>(mAnimators.size()) - 1;
}

void ShizukuEngine::ChangeAnimation(int animators, int animation, bool isRoped) {
	/*アニメーション切り替え時に変える先にアニメーションが存在するかの確認*/
	/*無ければ早期return*/
	if (animators < 0 || animators >= (int)mAnimators.size()) { return; }
	if (mAnimators[animators] == nullptr) { return; }
	mAnimators[animators]->PlayAnimation(mAnimations[animation].get(), isRoped);
}

void ShizukuEngine::ReleaseAnimator(int animator) {
	/*アニメーターのメモリが存在するかの確認*/
	if (animator < 0 || animator >= (int)mAnimators.size()) { return; }
	/*すでにアニメーターのメモリがない場合の確認*/
	if (mAnimators[animator] == nullptr) { return; }
	/*アニメーターのメモリ開放*/
	mAnimators[animator] = nullptr;
	mFreeAnimatorSlots.push_back(animator);
}

int ShizukuEngine::GetBoneIndex(int skinnedModel, const std::string& boneName) {

	SkinnedModel* skineed{};
	skineed = mModelManager.GetSkinned(skinnedModel);

	if (skineed == nullptr) { return -1; }
	const std::map<std::string, BoneInFo>& boneInFo = skineed->GetBoneInFoMap();

	auto it = boneInFo.find(boneName);
	if (it != boneInFo.end()) {
		return it->second.id;
	}
	return -1;
}


Matrix4x4 ShizukuEngine::GetSocketMatrix(
	int boneIndex, int boneSlot,
	const Vector3& pos, const Vector3& rot, const Vector3& scale,
	const Vector3& actorPos, const Vector3& actorRot, const Vector3& actorScale
) {

	Matrix4x4 actorWorldMatrix = MakeAffineMatrix(actorScale, actorRot, actorPos);
	/*武器などの持ち物の行列*/
	Matrix4x4 worldMat = MakeAffineMatrix(scale, rot, pos);

	Matrix4x4 boneWorldMatrix = mAnimators[boneSlot]->GetBoneWorldMatrix(boneIndex, MakeIdentity4x4());

	if (boneSlot<0 || boneSlot>mAnimators.size() ||
		boneIndex<0 || boneIndex>kMaxBones) {
		return Multiply(worldMat, actorWorldMatrix);
	}


	/*各軸のレングスを計算*/
	float lengthX = std::sqrt(
		boneWorldMatrix.m[0][0] * boneWorldMatrix.m[0][0] +
		boneWorldMatrix.m[0][1] * boneWorldMatrix.m[0][1] +
		boneWorldMatrix.m[0][2] * boneWorldMatrix.m[0][2]
	);

	float lengthY = std::sqrt(
		boneWorldMatrix.m[1][0] * boneWorldMatrix.m[1][0] +
		boneWorldMatrix.m[1][1] * boneWorldMatrix.m[1][1] +
		boneWorldMatrix.m[1][2] * boneWorldMatrix.m[1][2]
	);

	float lengthZ = std::sqrt(
		boneWorldMatrix.m[2][0] * boneWorldMatrix.m[2][0] +
		boneWorldMatrix.m[2][1] * boneWorldMatrix.m[2][1] +
		boneWorldMatrix.m[2][2] * boneWorldMatrix.m[2][2]
	);

	if (lengthX <= 0.0f || lengthY <= 0.0f || lengthZ <= 0.0f) {
		return Multiply(worldMat, boneWorldMatrix);
	}

	/*Xのレングスと1行目と割る*/
	boneWorldMatrix.m[0][0] = boneWorldMatrix.m[0][0] / lengthX;
	boneWorldMatrix.m[0][1] = boneWorldMatrix.m[0][1] / lengthX;
	boneWorldMatrix.m[0][2] = boneWorldMatrix.m[0][2] / lengthX;

	/*Yのレングスと2行目と割る*/
	boneWorldMatrix.m[1][0] = boneWorldMatrix.m[1][0] / lengthY;
	boneWorldMatrix.m[1][1] = boneWorldMatrix.m[1][1] / lengthY;
	boneWorldMatrix.m[1][2] = boneWorldMatrix.m[1][2] / lengthY;

	/*Zのレングスと3行目と割る*/
	boneWorldMatrix.m[2][0] = boneWorldMatrix.m[2][0] / lengthZ;
	boneWorldMatrix.m[2][1] = boneWorldMatrix.m[2][1] / lengthZ;
	boneWorldMatrix.m[2][2] = boneWorldMatrix.m[2][2] / lengthZ;

	/*キャラクターの行列*/

	return Multiply(worldMat, Multiply(boneWorldMatrix, actorWorldMatrix));
}



void ShizukuEngine::Update() {

	/*デルタタイマーの更新*/
	mClock.Update();
	const float deltaTime = mClock.GetDeltaTime();

	/*入力処理の更新*/
	mInput.Update();

	/*エミッターの更新*/
	for (EmitterSlot& slot : mEmitters) {
		slot.emitter->Update(deltaTime);
	}

	/*アニメーションの更新*/
	for (auto& animator : mAnimators) {
		if (animator == nullptr) { continue; }
		animator->UpdateAnimation(deltaTime);
	}
}

//開放処理
ShizukuEngine::~ShizukuEngine() {}


void ShizukuEngine::PreDraw()
{
	mDX12Context.PreDraw();
#ifdef USE_IMGUI
	mImGuiManager.Begin();
#endif // USE_IMGUI

}

#pragma region postDraw

void ShizukuEngine::PostDraw()
{
	/*エミッターの描画を持ってくる*/
	DrawEmitter();
#ifdef USE_IMGUI

	//各GUIwindowの更新
	mLightWindow.update(&mLightManager);
	mCameraWindow.update(&mCamera);
	mModelWindow.update(&mModelManager);
	mContentBrowser.update(&mTextureManager);

	for (size_t i = 0; i < mEmitters.size(); i++) {
		mImGuiParticleEmitter.Update(mEmitters[i].modelIndex, mEmitters[i].emitter.get());
	}

	mViewportWindow.update(&mRenderTexture, &mEntityManager, &mContentBrowser);
	mPlayViewportWindow.update(&mRenderTexture);

	DebugStats stats{};

	stats.textureCount = mTextureManager.GetTextureCount();
	stats.modelCount = mModelManager.GetModelCount();
	stats.lightCount = mLightManager.GetActiveLightCount();
	mDebugWindow.Update(stats);
#endif // USE_IMGUI
	/*マトリックスの作成*/
	Matrix4x4 view = mCamera.GetViewMatrix();
	Matrix4x4 proj = mCamera.GetProjectionMatrix((float)mWidth, (float)mHeight);
	mViewProjectionMatrix = Multiply(view, proj);
	Vector3 cameraTranslate = mCamera.transform.translate;
	Matrix4x4 billBoard = mCamera.GetBillboardMatrix();

	/*アニメーションのボーンのマトリックスをアニメータの数だけ詰める*/
	for (int it = 0; it < mAnimators.size(); it++) {
		if (mAnimators[it] == nullptr) { continue; }
		mRenderRequests.SetBoneMatrices(mAnimators[it]->GetAnimationMatrix(), it);
	}

	/*レンダーリクエストを集める*/
	mRenderRequests.RenderAllRequests(
		mDX12Context.GetCommandList(),
		mViewProjectionMatrix,
		cameraTranslate,
		billBoard
	);

	mDX12Context.SetImGuiRenderTarget();

#ifdef USE_IMGUI
	mImGuiManager.End(mDX12Context.GetCommandList());
#endif // USE_IMGUI

	mDX12Context.PostDraw();


#ifdef USE_IMGUI
	mImGuiManager.RenderPlatformWindows();
#endif // USE_IMGUI

	/*FPSの固定*/
	mClock.UpdateFixFPS();

}

#pragma endregion

#pragma region 三角形描画関数

void ShizukuEngine::DrawTriangle
(
	const Vector3& pos,
	const Vector3& rot,
	const Vector3& scale,
	const Vector4 color,
	int textureInd
) {
	if (!mTriangleModel) {
		mTriangleModel = std::make_unique<TriangleModel>();
		mTriangleModel->Initialization(mDX12Context.GetDevice());
	}
	DrawRequest req;
	req.model = mTriangleModel.get();
	req.pos = pos;//位置を渡す
	req.rot = rot;//回転度を渡す
	req.scale = scale;//スケールを渡す
	req.color = color;//色を渡す
	req.textureIndex = textureInd;//テクスチャのインデックスを渡す
	req.isMesh = false;//メッシュかの確認
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region 球体描画関数

void ShizukuEngine::DrawSphere
(
	const Vector3& pos,
	const Vector3& rot,
	const Vector3& scale,
	const Vector4 color,
	int textureInd
) {
	if (!mSphereModel) {
		mSphereModel = std::make_unique<Sphere>();
		mSphereModel->Initialization(mDX12Context.GetDevice());
	}
	DrawRequest req;
	req.model = mSphereModel.get();
	req.pos = pos;//位置を渡す
	req.rot = rot;//回転度を渡す
	req.scale = scale;//スケールを渡す
	req.color = color;//色を渡す
	req.textureIndex = textureInd;//テクスチャのインデックスを渡す
	req.lightId = 1;
	req.isMesh = false;//メッシュかの確認
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region 線描画関数

void ShizukuEngine::DrawLine
(
	const Vector3& start,
	Vector3 end,
	const Vector4 color
) {
	mRenderRequests.AddLine(start, end, color);
}
#pragma endregion

#pragma region 画像描画関数

void ShizukuEngine::DrawSprite
(
	const Vector2& pos,
	const float& rot,
	const float& width,
	const float& height,
	const Vector4 color,
	int textureInd
) {
	if (!mSprite) {
		mSprite = std::make_unique<Sprite>();
		mSprite->Initialization(mDX12Context.GetDevice());
	}

	DrawRequest req;
	req.model = mSprite.get();
	req.pos = { pos.x,pos.y,0 };
	req.rot = { 0,0,rot };
	req.scale = { width,height,0 };
	req.color = color;
	req.textureIndex = textureInd;
	req.lightId = 1;
	req.isSprit = true;
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region 画像描画関数

void ShizukuEngine::DrawSpriteRect
(
	const Vector2& pos,
	const Vector2 srcPos,
	const Vector2 srcSize,
	const float rot,
	const Vector2 size,
	const Vector4 color,
	int textureIndex
) {
	if (!mSprite) {
		mSprite = std::make_unique<Sprite>();
		mSprite->Initialization(mDX12Context.GetDevice());
	}



	DrawRequest req;
	req.model = mSprite.get();
	req.pos = { pos.x,pos.y,0 };

	req.uvOffset.x = srcPos.x / mTextureManager.GetTextureSize(textureIndex).x;
	req.uvOffset.y = srcPos.y / mTextureManager.GetTextureSize(textureIndex).y;
	req.uvSize.x = srcSize.x / mTextureManager.GetTextureSize(textureIndex).x;
	req.uvSize.y = srcSize.y / mTextureManager.GetTextureSize(textureIndex).y;

	req.scale = { size.x,size.y,0 };
	req.rot = { 0,0,rot };
	req.color = color;
	req.textureIndex = textureIndex;
	req.lightId = 1;
	req.isSprit = true;
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region 3Dモデル描画関数

void ShizukuEngine::DrawModel
(
	int modelIndex,
	const Vector3& pos,
	const Vector3& rot,
	const Vector3& scale,
	const Vector4 color,
	int textureIndex
) {
	//番号からモデルを借りる（読み込み失敗の-1や範囲外ならnullptrが返る）
	MeshModel* model = mModelManager.Get(modelIndex);
	if (!model) { return; }

	DrawRequest req;
	req.model = model;
	req.pos = pos;//位置を渡す
	req.rot = rot;//回転度を渡す
	req.scale = scale;//スケールを渡す
	req.color = color;//色を渡す
	if (textureIndex == -1) {
		req.textureIndex = model->GetTextureIndex();
	}
	else {
		req.textureIndex = textureIndex;//テクスチャのインデックスを渡す
	}
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region ソケットで使うモデル描画関数

void ShizukuEngine::DrawSocketModel
(
	int modelIndex,
	const Matrix4x4& worldMatrix,
	const Vector4 color,
	int textureIndex
) {
	//番号からモデルを借りる（読み込み失敗の-1や範囲外ならnullptrが返る）
	MeshModel* model = mModelManager.Get(modelIndex);
	if (!model) { return; }

	DrawRequest req;
	req.model = model;
	req.color = color;//色を渡す
	req.useWorldMatrix = true;
	req.worldMatrix = worldMatrix;
	if (textureIndex == -1) {
		req.textureIndex = model->GetTextureIndex();
	}
	else {
		req.textureIndex = textureIndex;//テクスチャのインデックスを渡す
	}
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region パーティクル用モデル描画関数

void ShizukuEngine::DrawModelParticle
(
	int modelIndex,
	const Vector3& pos,
	const Vector3& rot,
	const Vector3& scale,
	const Vector4 color,
	int textureIndex
) {
	//番号からモデルを借りる（読み込み失敗の-1や範囲外ならnullptrが返る）
	MeshModel* model = mModelManager.Get(modelIndex);
	if (!model) { return; }

	DrawRequest req;
	req.model = model;
	req.pos = pos;//位置を渡す
	req.rot = rot;//回転度を渡す
	req.scale = scale;//スケールを渡す
	req.color = color;//色を渡す
	req.isParticle = true;
	if (textureIndex == -1) {
		req.textureIndex = model->GetTextureIndex();
	}
	else {
		req.textureIndex = textureIndex;//テクスチャのインデックスを渡す
	}
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region スキンモデル用描画関数

void ShizukuEngine::DrawSkinnedModel
(
	int modelIndex,
	int boneSlot,
	const Vector3& pos,
	const Vector3& rot,
	const Vector3& scale,
	const Vector4 color,
	int textureIndex
) {
	//番号からモデルを借りる（読み込み失敗の-1や範囲外ならnullptrが返る）
	SkinnedModel* model = mModelManager.GetSkinned(modelIndex);

	if (!model) { return; }

	DrawRequest req;
	req.model = model;
	req.boneSlot = boneSlot;
	req.pos = pos;//位置を渡す
	req.rot = rot;//回転度を渡す
	req.scale = scale;//スケールを渡す
	req.color = color;//色を渡す
	req.isSkinnedModel = true;
	if (textureIndex == -1) {
		req.textureIndex = model->GetTextureIndex();
	}
	else {
		req.textureIndex = textureIndex;//テクスチャのインデックスを渡す
	}
	mRenderRequests.DrawRequestsSubmission(req);
}
#pragma endregion

#pragma region パーティクル用モデル描画関数

void ShizukuEngine::DrawEmitter()
{

	for (const EmitterSlot& slot : mEmitters) {
		for (const Particle& particle : slot.emitter->GetParticles()) {

			DrawModelParticle(

				slot.modelIndex,
				particle.position,
				particle.rotate,
				particle.scale,
				particle.color

			);
		}
	}
}
#pragma endregion


#pragma region 当たり判定作成用関数

std::vector<OBB> ShizukuEngine::CreateAnimationModelOBBsCollision(
	int modelIndex, int boneSlot,
	const Vector3& pos, const Vector3& rot, const Vector3& scale) {

	/*スキン付きモデルを受け取る*/
	SkinnedModel* model = mModelManager.GetSkinned(modelIndex);

	if (!model) { std::vector<OBB>; }
	if (boneSlot < 0) { std::vector<OBB>; }
	if (mAnimators[boneSlot] == nullptr) { std::vector<OBB>; }

	/*ワールドマトリックスの作成*/
	Matrix4x4 worldMat = MakeAffineMatrix(scale, rot, pos);

	std::vector<OBB>obb{};
	/*ボーンにつけたOBBを更新する*/
	obb = UpdateAnimationBoneOBBs(*model, *mAnimators[boneSlot], worldMat);
	return obb;
}


OBB ShizukuEngine::CreatModelOBBCollision(
	const int modelIndex,
	const Matrix4x4 mat
) {

	OBB obb{};
	obb = UpdateMoelOBB(mat, mModelManager.Get(modelIndex)->GetLocalOBB());
	return obb;
}

#pragma endregion 

#pragma region 当たり判定関数

bool ShizukuEngine::IsAnimationOBBsToAnimationOBBs(const std::vector<OBB>& obb1, const std::vector<OBB>& obb2) {
	return IsAnimationOBBsToOBBsCollision(obb1, obb2);
}

bool ShizukuEngine::IsAnimationOBBToOBB(const std::vector<OBB>& obb1, const OBB& obb2) {
	return IsAnimationOBBsToOBBCollision(obb1, obb2);
}

bool ShizukuEngine::IsOBBToOBB(const OBB& obb1, const OBB& obb2) {
	return IsOBBToOBBCollision(obb1, obb2);
}

#pragma endregion

#pragma region ランダムエンジンの関数

float ShizukuEngine::RandomFloat(float min, float max)
{
	return mRandomEngine->GetRandomFloat(min, max);
}

#pragma endregion 
