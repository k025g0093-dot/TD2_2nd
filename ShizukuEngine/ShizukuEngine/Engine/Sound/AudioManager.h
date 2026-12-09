#pragma once

#include "Sound.h"

#include <array>
#include <cstddef>
#include <string>

class AudioManager
{
public:

    // BGMの種類
    enum class BGM {

        kTitle,       // タイトル
        kTutorial,    // チュートリアル
        kGame,        // ゲームシーン
        kClear,       // クリアシーン
        kGameOver,    // ゲームオーバー

        kCount
    };

    // SEの種類
    enum class SE {

        kSelect,        // 選択音
        kDecide,        // 決定音
        kAttack,        // 攻撃音
        kMove,          // 移動音
        kDodge,         // 回避音
        kEnemyDamage,   // 敵の被ダメ音
        kEnemyDead,     // 敵を倒したときの音
        kBury,          // 埋める音
        kBarrierBreak,  // バリアを割ったときの音

        kCount
    };

public:

    static AudioManager& GetInstance();

    ~AudioManager();

    // 初期化（BGM・SEの読み込み）
    void Initialize();

    // コピー禁止
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    // BGMを登録
    void RegisterBGM(BGM bgm, const std::string& path);

    // SEを登録
    void RegisterSE(SE se, const std::string& path);

    // BGM再生（ループ）
    void PlayBGM(BGM bgm);

    // BGMを最初から再生
    void RestartBGM(BGM bgm);

    // BGM停止
    void StopBGM();

    // SE再生
    void PlaySE(SE se);

    // BGM音量変更
    void SetBGMVolume(float volume);

    // SE音量変更
    void SetSEVolume(float volume);

    // 毎フレーム更新
    void Update();

    // 全音停止
    void StopAll();

    // 音データを解放
    void Finalize();

    // BGM個別音量
    void SetBGMVolume(BGM bgm, float volume);

    // SE個別音量
    void SetSEVolume(SE se, float volume);

    // 移動音のループ開始
    void StartMoveSE();

    // 移動音の停止
    void StopMoveSE();

private:

    // BGMの数
    static constexpr size_t kBGMCount = static_cast<size_t>(BGM::kCount);

    // SEの数
    static constexpr size_t kSECount = static_cast<size_t>(SE::kCount);

    // 音声処理
    Sound mSound;

    // BGMデータ
    std::array<SoundData, kBGMCount> mBGMs{};

    // SEデータ
    std::array<SoundData, kSECount> mSEs{};

    // BGMが登録されているか
    std::array<bool, kBGMCount> mBGMLoaded{};

    // SEが登録されているか
    std::array<bool, kSECount> mSELoaded{};

    // 現在再生中のBGM
    int mCurrentBGM = -1;

    // 1回だけ初期化するためのフラグ
    bool mInitialized = false;

    // 外部から直接生成できないようにする
    AudioManager() = default;

    // BGMごとの音量
    std::array<float, kBGMCount> mBGMVolumes{};

    // SEごとの音量
    std::array<float, kSECount> mSEVolumes{};
};