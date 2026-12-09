#include "AudioManager.h"

#include <fstream>

AudioManager::~AudioManager() {

    Finalize();
}

void AudioManager::Initialize() {
	// ここにBGM・SEの登録処理を追加する
}

void AudioManager::RegisterBGM(
    BGM bgm,
    const std::string& path) {

    size_t index = static_cast<size_t>(bgm);

    // 不正な番号・空文字は無視
    if (index >= kBGMCount || path.empty()) {
        return;
    }

    // ファイルが存在するか確認
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        return;
    }

    file.close();

    // 再登録時に再生中のデータが使われないようにする
    StopAll();

    // 登録済みなら古いデータを解放
    if (mBGMLoaded[index]) {

        mSound.SoundUnLoad(&mBGMs[index]);
        mBGMLoaded[index] = false;
    }

    // 音を読み込む
    mBGMs[index] = mSound.SoundLoad(
        path.c_str()
    );

    // 登録成功確認
    mBGMLoaded[index] =
        mBGMs[index].pBuffer != nullptr &&
        mBGMs[index].bufferSize > 0;
}

void AudioManager::RegisterSE(
    SE se,
    const std::string& path) {

    size_t index = static_cast<size_t>(se);

    if (index >= kSECount || path.empty()) {
        return;
    }

    // ファイルが存在するか確認
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        return;
    }

    file.close();

    // 再生中のデータを先に停止
    StopAll();

    // 古いSEを解放
    if (mSELoaded[index]) {

        mSound.SoundUnLoad(&mSEs[index]);
        mSELoaded[index] = false;
    }

    // SE読み込み
    mSEs[index] = mSound.SoundLoad(
        path.c_str()
    );

    // 登録成功確認
    mSELoaded[index] =
        mSEs[index].pBuffer != nullptr &&
        mSEs[index].bufferSize > 0;
}

void AudioManager::PlayBGM(BGM bgm) {

    size_t index = static_cast<size_t>(bgm);

    // 範囲外なら何もしない
    if (index >= kBGMCount) {
        return;
    }

    // 未登録なら何もしない
    if (!mBGMLoaded[index]) {
        return;
    }

    // 同じBGMが再生中なら何もしない
    if (mCurrentBGM == static_cast<int>(index)) {
        return;
    }

    // 前のBGMを停止
    StopBGM();

    // 新しいBGMをループ再生
    mSound.PlayBGM(mBGMs[index]);

    // 再生中のBGMを記録
    mCurrentBGM = static_cast<int>(index);
}

void AudioManager::RestartBGM(BGM bgm) {

    // 今のBGMを停止
    StopBGM();

    // 指定したBGMを再生
    PlayBGM(bgm);
}

void AudioManager::StopBGM() {

    mSound.StopBGM();

    // 再生中のBGMをリセット
    mCurrentBGM = -1;
}

void AudioManager::PlaySE(SE se) {

    size_t index = static_cast<size_t>(se);

    if (index >= kSECount) {
        return;
    }

    // 未登録SEは再生しない
    if (!mSELoaded[index]) {
        return;
    }

    // SE再生
    mSound.PlaySE(mSEs[index]);
}

void AudioManager::SetBGMVolume(float volume) {

    mSound.SetBGMVolume(volume);
}

void AudioManager::SetSEVolume(float volume) {

    mSound.SetSEVolume(volume);
}

void AudioManager::Update() {

    // 再生が終了したSEを解放
    mSound.Update();
}

void AudioManager::StopAll() {

    mSound.StopAll();

    mCurrentBGM = -1;
}

void AudioManager::Finalize() {

    // 音を停止してからデータを解放
    StopAll();

    // BGMデータを解放
    for (size_t i = 0; i < kBGMCount; i++) {

        if (mBGMLoaded[i]) {

            mSound.SoundUnLoad(&mBGMs[i]);

            mBGMLoaded[i] = false;
        }
    }

    // SEデータを解放
    for (size_t i = 0; i < kSECount; i++) {

        if (mSELoaded[i]) {

            mSound.SoundUnLoad(&mSEs[i]);

            mSELoaded[i] = false;
        }
    }
}