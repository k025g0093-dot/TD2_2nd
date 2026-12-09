#include "Sound.h"
#include <algorithm>

Sound::Sound() {

    HRESULT hr = CoInitializeEx(
        nullptr,
        COINIT_MULTITHREADED
    );

    mComInitialized = SUCCEEDED(hr);

    hr = MFStartup(
        MF_VERSION,
        MFSTARTUP_NOSOCKET
    );

    mMFInitialized = SUCCEEDED(hr);

    hr = XAudio2Create(
        &xAudio2,
        0,
        XAUDIO2_DEFAULT_PROCESSOR
    );

    if (FAILED(hr) || !xAudio2) {
        return;
    }

    hr = xAudio2->CreateMasteringVoice(
        &masterVoice
    );

    if (FAILED(hr)) {
        return;
    }

    isInitialized = true;
}

Sound::~Sound() {

    // 再生中の音を全て停止
    StopAll();

    // マスターボイスを破棄
    if (masterVoice != nullptr) {
        masterVoice->DestroyVoice();
        masterVoice = nullptr;
    }

    xAudio2.Reset();

    if (mMFInitialized) {
        MFShutdown();
    }

    if (mComInitialized) {
        CoUninitialize();
    }
}

SoundData Sound::SoundLoad(const char* filename)
{
    // 拡張子を取得
    std::string path(filename);
    std::string ext = path.substr(path.find_last_of('.'));

    if (ext == ".wav" || ext == ".WAV") {
        return SoundLoadWave(filename);
    }
    else if (ext == ".mp3" || ext == ".MP3") {
        return SoundLoadMP3(filename);
    }
    else {
        assert(false && "未対応のフォーマットです");
        return {};
    }
}

SoundData Sound::SoundLoadWave(
    const char* filename)
{

    //ファイルオープン処理

    std::ifstream file;
    file.open(filename, std::ios_base::binary);
    assert(file.is_open());

    //データ読み込み
    RiffHander riff;
    file.read((char*)&riff, sizeof(riff));

    //リーフかの確認
    if (strncmp(riff.chunk.id, "RIFF", 4) != 0) {
        assert(0);
    }
    //WAVEかの確認処理
    if (strncmp(riff.type, "WAVE", 4) != 0) {
        assert(0);
    }

    //フォーマット読み込み
    FormatChunk format = {};
    file.read((char*)&format, sizeof(ChunkHeader));
    if (strncmp(format.chunk.id, "fmt ", 4) != 0) {
        assert(0);
    }
    assert(format.chunk.size <= sizeof(format.fmt));
    file.read((char*)&format.fmt, format.chunk.size);

    ChunkHeader data;
    file.read((char*)&data, sizeof(data));

    //JUNKチャンクを検出した場合
    if (strncmp(data.id, "JUNK", 4) == 0) {
        //読み取り位置をJUNKチャンクの終わりまですすめる
        file.seekg(data.size, std::ios_base::cur);
        //再読み込み
        file.read((char*)&data, sizeof(data));
    }

    if (strncmp(data.id, "data", 4) != 0) {
        assert(0);
    }
    //データのチャンク部分の読み込み
    BYTE* pBuffer = new BYTE[data.size];
    file.read(reinterpret_cast<char*>(pBuffer), data.size);
    //WAVEファイルを閉じる
    file.close();

    SoundData soundData = {};

    soundData.wfex = format.fmt;
    soundData.pBuffer = reinterpret_cast<BYTE*>(pBuffer);
    soundData.bufferSize = data.size;

    return soundData;

}


SoundData Sound::SoundLoadMP3(const char* filename)
{
    // wchar_t に変換
    wchar_t wFilename[256];
    MultiByteToWideChar(CP_ACP, 0, filename, -1, wFilename, 256);

    // SourceReaderを作成
    ComPtr<IMFSourceReader> pReader;
    MFCreateSourceReaderFromURL(wFilename, nullptr, &pReader);

    // 出力フォーマットをPCMに指定
    ComPtr<IMFMediaType> pType;
    MFCreateMediaType(&pType);
    pType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    pType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
    pReader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, pType.Get());

    // デコード後のフォーマット取得 → wfex に詰める
    ComPtr<IMFMediaType> pOutType;
    pReader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM, &pOutType);

    WAVEFORMATEX* pwfex = nullptr;
    UINT32 wfexSize = 0;
    MFCreateWaveFormatExFromMFMediaType(pOutType.Get(), &pwfex, &wfexSize);

    // サンプルを全部読んでバッファに結合
    std::vector<BYTE> audioData;
    while (true) {
        DWORD dwFlags = 0;
        ComPtr<IMFSample> pSample;
        pReader->ReadSample(MF_SOURCE_READER_FIRST_AUDIO_STREAM,
            0, nullptr, &dwFlags, nullptr, &pSample);

        if (dwFlags & MF_SOURCE_READERF_ENDOFSTREAM) break;
        if (!pSample) continue;

        ComPtr<IMFMediaBuffer> pBuffer;
        pSample->ConvertToContiguousBuffer(&pBuffer);

        BYTE* pAudioData = nullptr;
        DWORD cbBuffer = 0;
        pBuffer->Lock(&pAudioData, nullptr, &cbBuffer);
        audioData.insert(audioData.end(), pAudioData, pAudioData + cbBuffer);
        pBuffer->Unlock();
    }

    // SoundDataに詰めて返す
    SoundData soundData = {};
    soundData.wfex = *pwfex;
    soundData.bufferSize = (UINT32)audioData.size();
    soundData.pBuffer = new BYTE[soundData.bufferSize];
    memcpy(soundData.pBuffer, audioData.data(), soundData.bufferSize);

    CoTaskMemFree(pwfex);
    return soundData;
}


void Sound::SoundPlayer(
    const SoundData& soundData,
    bool loop) {

    if (loop) {
        // ループ再生する場合はBGM
        PlayBGM(soundData);
    }
    else {
        // 通常再生する場合はSE
        PlaySE(soundData);
    }
}

void Sound::SoundUnLoad(SoundData* soundData) {

    if (soundData == nullptr) {
        return;
    }

    delete[] soundData->pBuffer;

    soundData->pBuffer = nullptr;
    soundData->bufferSize = 0;
    soundData->wfex = {};
}


void Sound::PlayBGM(
    const SoundData& soundData) {

    if (!isInitialized ||
        soundData.pBuffer == nullptr ||
        soundData.bufferSize == 0) {
        return;
    }

    // 現在のBGMを停止
    StopBGM();

    HRESULT hr = xAudio2->CreateSourceVoice(
        &mBGMVoice,
        &soundData.wfex
    );

    if (FAILED(hr) || mBGMVoice == nullptr) {
        mBGMVoice = nullptr;
        return;
    }

    // 音量設定
    mBGMVoice->SetVolume(mBGMVolume);

    XAUDIO2_BUFFER buffer{};
    buffer.pAudioData = soundData.pBuffer;
    buffer.AudioBytes = soundData.bufferSize;
    buffer.Flags = XAUDIO2_END_OF_STREAM;

    // 無限ループ
    buffer.LoopCount = XAUDIO2_LOOP_INFINITE;

    hr = mBGMVoice->SubmitSourceBuffer(&buffer);

    if (SUCCEEDED(hr)) {
        hr = mBGMVoice->Start();
    }

    if (FAILED(hr)) {
        StopBGM();
    }
}

void Sound::StopBGM() {

    if (mBGMVoice == nullptr) {
        return;
    }

    mBGMVoice->Stop();
    mBGMVoice->FlushSourceBuffers();
    mBGMVoice->DestroyVoice();

    mBGMVoice = nullptr;
}

void Sound::PlaySE(
    const SoundData& soundData,
    float volume) {

    if (!isInitialized ||
        soundData.pBuffer == nullptr ||
        soundData.bufferSize == 0) {
        return;
    }

    // 再生終了済みのSEを解放
    Update();

    IXAudio2SourceVoice* voice = nullptr;

    HRESULT hr = xAudio2->CreateSourceVoice(
        &voice,
        &soundData.wfex
    );

    if (FAILED(hr) || voice == nullptr) {
        return;
    }

    // SE全体の音量 × このSE個別の音量
    float finalVolume = std::clamp(
        mSEVolume * volume,
        0.0f,
        1.0f
    );

    voice->SetVolume(finalVolume);

    XAUDIO2_BUFFER buffer{};
    buffer.pAudioData = soundData.pBuffer;
    buffer.AudioBytes = soundData.bufferSize;
    buffer.Flags = XAUDIO2_END_OF_STREAM;
    buffer.LoopCount = 0;

    hr = voice->SubmitSourceBuffer(&buffer);

    if (SUCCEEDED(hr)) {
        hr = voice->Start();
    }

    if (FAILED(hr)) {
        voice->DestroyVoice();
        return;
    }

    // 複数SEの同時再生に対応
    mSEVoices.push_back(voice);
}

void Sound::SetBGMVolume(float volume) {

    mBGMVolume = volume;

    if (mBGMVolume < 0.0f) {
        mBGMVolume = 0.0f;
    }

    if (mBGMVolume > 1.0f) {
        mBGMVolume = 1.0f;
    }

    if (mBGMVoice != nullptr) {
        mBGMVoice->SetVolume(mBGMVolume);
    }
}

void Sound::SetSEVolume(float volume) {

    mSEVolume = volume;

    if (mSEVolume < 0.0f) {
        mSEVolume = 0.0f;
    }

    if (mSEVolume > 1.0f) {
        mSEVolume = 1.0f;
    }

    // 再生中のSEにも反映
    for (IXAudio2SourceVoice* voice : mSEVoices) {

        if (voice != nullptr) {
            voice->SetVolume(mSEVolume);
        }
    }
}

void Sound::Update() {

    for (auto it = mSEVoices.begin();
        it != mSEVoices.end();) {

        IXAudio2SourceVoice* voice = *it;

        XAUDIO2_VOICE_STATE state{};
        voice->GetState(&state);

        // 再生が終了していれば解放
        if (state.BuffersQueued == 0) {

            voice->DestroyVoice();

            it = mSEVoices.erase(it);
        }
        else {
            ++it;
        }
    }
}

void Sound::StopAll() {

    // 移動音を停止
    StopMoveLoop();

    // BGM停止
    StopBGM();

    // SE停止
    for (IXAudio2SourceVoice* voice : mSEVoices) {

        if (voice != nullptr) {

            voice->Stop();
            voice->FlushSourceBuffers();
            voice->DestroyVoice();
        }
    }

    mSEVoices.clear();
}

void Sound::PlayMoveLoop(
    const SoundData& soundData,
    float volume) {

    // すでに移動音が鳴っているなら再生し直さない
    if (mMoveVoice != nullptr) {
        return;
    }

    if (!isInitialized ||
        soundData.pBuffer == nullptr ||
        soundData.bufferSize == 0) {
        return;
    }

    HRESULT hr = xAudio2->CreateSourceVoice(
        &mMoveVoice,
        &soundData.wfex
    );

    if (FAILED(hr) || mMoveVoice == nullptr) {
        mMoveVoice = nullptr;
        return;
    }

    // 移動音の音量
    float finalVolume = std::clamp(
        volume, 0.0f, 1.0f
    );

    mMoveVoice->SetVolume(finalVolume);

    XAUDIO2_BUFFER buffer{};
    buffer.pAudioData = soundData.pBuffer;
    buffer.AudioBytes = soundData.bufferSize;
    buffer.Flags = XAUDIO2_END_OF_STREAM;

    // 無限ループ
    buffer.LoopCount = XAUDIO2_LOOP_INFINITE;

    hr = mMoveVoice->SubmitSourceBuffer(&buffer);

    if (SUCCEEDED(hr)) {
        hr = mMoveVoice->Start();
    }

    if (FAILED(hr)) {
        StopMoveLoop();
    }
}

void Sound::StopMoveLoop() {

    if (mMoveVoice == nullptr) {
        return;
    }

    mMoveVoice->Stop();
    mMoveVoice->FlushSourceBuffers();
    mMoveVoice->DestroyVoice();

    mMoveVoice = nullptr;
}