#pragma once

#include "IScene.h"

class ShizukuEngine;
class TitleScene;
class GameScene;
class GameClear;
class GameOver;
class Tutorial;

class SceneManager {

public:

	enum class Scene {
		kUnknown = 0,
		kTitle,
		kTutorial,
		kGame,
		kGameClear,
		kGameOver
	};

public:

	void Initialize(ShizukuEngine* engine);

	void ChangeScene();
	void UpdateScene();
	void DrawScene();

	bool IsGameEnd()const { return gameEnd; }

	~SceneManager();

private:

	ShizukuEngine* engine = nullptr;
	TitleScene* title = nullptr;
	GameScene* gameScene = nullptr;
	GameClear* gameClear = nullptr;
	GameOver* gameOver = nullptr;
	Tutorial* tutorial = nullptr;

	bool gameEnd = false;

	Scene scene = Scene::kTitle;

};