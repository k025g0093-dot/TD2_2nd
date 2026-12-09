#pragma once
#include <xaudio2.h>
#include <xaudio2fx.h>
#pragma comment(lib,"xaudio2.lib")
#include <fstream>
#include <wrl.h>
#include <cassert>
#include <vector>
#include <cstdint>

#include <mfapi.h>          // MFの基本機能
#include <mfidl.h>          // MFのインターフェース定義
#include <mfreadwrite.h>    // ソースリーダー（ファイル読み込み用）
#include <mferror.h>        // エラーコード定義

#pragma comment(lib, "mf.lib")
#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "mfreadwrite.lib")

using Microsoft::WRL::ComPtr;

//ストラクト群
struct ChunkHeader
{
	char id[4];
	int32_t size;
};

struct RiffHander
{

	ChunkHeader chunk;
	char type[4];

};

struct FormatChunk
{
	ChunkHeader chunk;
	WAVEFORMATEX fmt;
};

struct SoundData
{
    WAVEFORMATEX wfex{};
    BYTE* pBuffer = nullptr;
    unsigned int bufferSize = 0;
};

class Sound
{
public:

    Sound();
    ~Sound();

    // コピー禁止
    Sound(const Sound&) = delete;
    Sound& operator=(const Sound&) = delete;

    // 音の読み込み
    SoundData SoundLoad(const char* filename);

    // 音データの解放
    void SoundUnLoad(SoundData* soundData);

    // 既存の再生関数
    void SoundPlayer(
        const SoundData& soundData,
        bool loop = false
    );

    // BGM再生
    void PlayBGM(const SoundData& soundData);

    // BGM停止
    void StopBGM();

    // SE再生
    void PlaySE(const SoundData& soundData, float volume = 1.0f);

    // BGM音量
    void SetBGMVolume(float volume);

    // SE音量
    void SetSEVolume(float volume);

    // SEの再生終了を確認して解放
    void Update();

    // 全ての音を停止
    void StopAll();

    // XAudio2
    ComPtr<IXAudio2> xAudio2;

    // 移動音をループ再生
    void PlayMoveLoop(const SoundData& soundData, float volume);

    // 移動音を停止
    void StopMoveLoop();

private:

    SoundData SoundLoadWave(const char* filename);
    SoundData SoundLoadMP3(const char* filename);

    IXAudio2MasteringVoice* masterVoice = nullptr;

    // 再生中のBGM
    IXAudio2SourceVoice* mBGMVoice = nullptr;

    // 再生中のSE
    std::vector<IXAudio2SourceVoice*> mSEVoices;

    float mBGMVolume = 1.0f;
    float mSEVolume = 1.0f;

    bool isInitialized = false;
    bool mComInitialized = false;
    bool mMFInitialized = false;

    // 移動音専用の再生ボイス
    IXAudio2SourceVoice* mMoveVoice = nullptr;
};