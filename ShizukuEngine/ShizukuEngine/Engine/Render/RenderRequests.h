#pragma once
#include "Model/Model.h"
#include "DirectX/PSO.h"
#include "Camera/Camera.h"
#include "InstanceData.h"
#include <algorithm> 
#include<array>
#include "ShadowPass.h"
#include "Model/SkinningConstants.h"

//ドローリクエストの構造体
struct DrawRequest {
	Model* model = nullptr;
	std::vector<Vector3>vertices;
	BlendMode blendMode = kBlendModeNormal;
	Vector4 color = { 1,1,1,1 };
	Vector3 rot = { 0,0,0 };
	Vector3 scale = { 1,1,1 };
	Vector3 pos = { 0,0,0 };
	Vector2 uvSize = { 1.0f,1.0f };//UVの幅
	Vector2 uvOffset = { 0.0f,0.0f };//UVの開始位置
	int textureIndex = 0;
	bool isMesh = false;//3Dオブジェクト化どうかの確認
	bool isSprit = false;//スプライトかそうでないかの確認
	bool is2D = false;
	bool isParticle = false;//パーティクルかどうかの確認
	bool isSkinnedModel = false;//3D
	int lightId = -1;//ライトを付与する際のID
	int renderOrder = 1;//レンダーのオーダー
	int boneSlot = 0;
	/*マトリックスをそのまま使う（武器や帽子など）*/
	bool useWorldMatrix = false;/*trueの場合そのワールドマトリックスを使う(武器ど)*/
	Matrix4x4 worldMatrix{};

};
//前方宣言
class TextureManager;
class LightManager;
class DX12Context;
class RenderTexture;
class Line;

class RenderRequests {
public:

	void InitRender(
		ComPtr<ID3D12Device> device,
		TextureManager* textureManager,
		LightManager* lightManager,
		DX12Context* dX12Context,
		RenderTexture* renderTexture
	);

	//描画レンダーリクエスト
	void RenderAllRequests(
		ComPtr<ID3D12GraphicsCommandList> commandList,
		Matrix4x4 viewProjectionMatrix,
		Vector3 cameraTranslate,
		Matrix4x4 billBoard
	);

	void DrawRequestsSubmission(DrawRequest drawRequest);

	//正射影行列作成
	void CreateOrthographicMatrix(int width, int height);

	void SetBoneMatrices(const std::vector<Matrix4x4>& matrix, int slot);

	void EnsureSkinnedCapacity(int count);

	void AddLine(
		const Vector3& start,
		const Vector3& end,
		const Vector4& color
	);

private://ヘルパー関数など

	//----------------------------------------
	//3Dオブジェクトを対象とした描画リクエスト送信関数
	//----------------------------------------

	void Render3DTarget(const std::vector<DrawRequest>& requests3D, ComPtr<ID3D12GraphicsCommandList> commandList);

	//----------------------------------------
	//2Dオブジェクトを対象とした描画リクエスト送信関数
	//----------------------------------------
	void Render2DTarget(const std::vector<DrawRequest>& requests2D, ComPtr<ID3D12GraphicsCommandList> commandList, int instanceOffset);

	//----------------------------------------
	//インスタンスバッファーを再作成する関数
	//----------------------------------------
	void CreateInstanceBuffer(int DrawCount);

	//バッチのテクスチャをparam 2にセットする（範囲外は0番）
	void BindTexture(ID3D12GraphicsCommandList* commandList, int textureIndex);


private://メンバ変数

	int mLastRequestCount = 0;   //前フレームの描画リクエスト数
	int mLastDrawCallCount = 0;  //前フレームのドローコール数

	int mMaxDrawCount = 128;
	int mMaxSkinnedModelCount = 128;

	ComPtr<ID3D12RootSignature>  rootSignature;//ルートシグネチャ
	ComPtr<ID3D12RootSignature>  mLineRootSignature;//線用のルートシグネチャ
	//ブレンドモードごとのPSO（添字にBlendModeを使う）
	std::array<ComPtr<ID3D12PipelineState>, kCountOfBlendMode> pipelineState3D;//3D用
	std::array<ComPtr<ID3D12PipelineState>, kCountOfBlendMode> pipelineStateSkinned3D;//アニメーションモデル用
	std::array<ComPtr<ID3D12PipelineState>, kCountOfBlendMode> pipelineStateParticle3D;//パーティクル用
	std::array<ComPtr<ID3D12PipelineState>, kCountOfBlendMode> pipelineState2D;//2D用
	ComPtr<ID3D12PipelineState> mLinePipelineState;//線用のPSO

	/*マネージャーなど*/
	TextureManager* mTextureManager = nullptr;
	LightManager* mLightManager = nullptr;
	DX12Context* mDX12Context = nullptr;
	RenderTexture* mRenderTexture = nullptr;

	std::vector<DrawRequest> mDrawRequests;//ドローリクエストの変数


	ComPtr<ID3D12Resource> mInstanceBuffer;
	ComPtr<ID3D12Resource> mSkinnedInstanceBuffer;

	ID3D12Device* mDevice = nullptr;


	InstanceData* mInstanceData = nullptr;
	ShadowPass mShadowPass;
	std::unique_ptr<Line>mLine;

	Matrix4x4 mViewProjectionMatrix{};
	Matrix4x4 mBillBoard{};
	Matrix4x4 mOrtho{};
	Matrix4x4* mMappedBoneMatrices{};
	Vector3 mCameraTranslate{};

};
