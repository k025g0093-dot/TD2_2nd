#include "AudioManager.h"

#include <fstream>
#include <algorithm>

AudioManager& AudioManager::GetInstance() {

    static AudioManager instance;

    return instance;
}

AudioManager::~AudioManager() {

    Finalize();
}

void AudioManager::Initialize() {

    // すでに初期化済みなら何もしない
    if (mInitialized) {
        return;
    }

    mInitialized = true;

    // BGM個別音量
    SetBGMVolume(BGM::kTitle, 0.2f);
    SetBGMVolume(BGM::kTutorial, 0.7f);
    SetBGMVolume(BGM::kGame, 0.2f);
    SetBGMVolume(BGM::kClear, 0.7f);
    SetBGMVolume(BGM::kGameOver, 0.7f);

    // SE個別音量
    SetSEVolume(SE::kSelect, 0.5f);
    SetSEVolume(SE::kDecide, 0.5f);
    SetSEVolume(SE::kAttack, 0.8f);
    SetSEVolume(SE::kMove, 0.2f);
    SetSEVolume(SE::kDodge, 0.7f);
    SetSEVolume(SE::kEnemyDamage, 0.8f);
    SetSEVolume(SE::kEnemyDead, 0.8f);
    SetSEVolume(SE::kBury, 0.6f);
    SetSEVolume(SE::kBarrierBreak, 1.0f);

    // BGM登録
    RegisterBGM(
        BGM::kTitle,
        "resources/Sound/BGM/Title.mp3"
    );

    RegisterBGM(
        BGM::kTutorial,
        "resources/Sound/BGM/Tutorial.mp3"
    );

    RegisterBGM(
        BGM::kGame,
        "resources/Sound/BGM/Game.mp3"
    );

    RegisterBGM(
        BGM::kClear,
        "resources/Sound/BGM/Clear.mp3"
    );

    RegisterBGM(
        BGM::kGameOver,
        "resources/Sound/BGM/GameOver.mp3"
    );

    // SE登録
    RegisterSE(
        SE::kSelect,
        "resources/Sound/SE/Select.wav"
    );

    RegisterSE(
        SE::kDecide,
        "resources/Sound/SE/Decide.wav"
    );

    RegisterSE(
        SE::kAttack,
        "resources/Sound/SE/Attack.mp3"
    );

    RegisterSE(
        SE::kMove,
        "resources/Sound/SE/Move.mp3"
    );

    RegisterSE(
        SE::kDodge,
        "resources/Sound/SE/Dodge.mp3"
    );

    RegisterSE(
        SE::kEnemyDamage,
        "resources/Sound/SE/EnemyDamage.mp3"
    );

    RegisterSE(
        SE::kEnemyDead,
        "resources/Sound/SE/EnemyDead.mp3"
    );

    RegisterSE(
        SE::kBury,
        "resources/Sound/SE/Bury.mp3"
    );

    RegisterSE(
        SE::kBarrierBreak,
        "resources/Sound/SE/BarrierBreak.mp3"
    );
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

    // このBGMの音量を設定
    mSound.SetBGMVolume(mBGMVolumes[index]);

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
    mSound.PlaySE(
        mSEs[index],
        mSEVolumes[index]
    );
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

void AudioManager::SetBGMVolume(
    BGM bgm,
    float volume) {

    size_t index = static_cast<size_t>(bgm);

    if (index >= kBGMCount) {
        return;
    }

    mBGMVolumes[index] = std::clamp(
        volume, 0.0f, 1.0f
    );

    // 現在再生中のBGMならすぐに反映
    if (mCurrentBGM == static_cast<int>(index)) {
        mSound.SetBGMVolume(mBGMVolumes[index]);
    }
}

void AudioManager::SetSEVolume(
    SE se,
    float volume) {

    size_t index = static_cast<size_t>(se);

    if (index >= kSECount) {
        return;
    }

    mSEVolumes[index] = std::clamp(
        volume, 0.0f, 1.0f
    );
}

void AudioManager::StartMoveSE() {

    const size_t index =
        static_cast<size_t>(SE::kMove);

    // 音が登録されていなければ何もしない
    if (!mSELoaded[index]) {
        return;
    }

    // 移動音を再生
    mSound.PlayMoveLoop(
        mSEs[index],
        0.5f
    );
}

void AudioManager::StopMoveSE() {

    mSound.StopMoveLoop();
}