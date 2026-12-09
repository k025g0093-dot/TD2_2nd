#include "SceneManeger.h"

#include "TitleScene.h"
#include "GameScene.h"
#include "GameClear.h"
#include"GameOver.h"
#include"Tutorial.h"

// 初期化
void SceneManager::Initialize(ShizukuEngine* engine) {

	this->engine = engine;

	scene = Scene::kTitle;

	title = new TitleScene();
	title->Initialize(engine);
}

// シーン切り替え
void SceneManager::ChangeScene() {

	switch (scene) {

	case Scene::kTitle:
		/*ゲーム修了*/
		if (title->IsGameEnd()) {
			gameEnd = true;
		}
		else {
			/*チュートリアルが正常に終了していた場合ゲームシーンに飛べるように*/
			if (!title->IsTutorial()) {
				if (title->IsTutorialEndFlag()) {
					if (title->IsFinished()) {

						scene = Scene::kGame;

						delete title;
						title = nullptr;

						gameScene = new GameScene();
						gameScene->Initialize(engine);
					}
				}
			}
			else {
				if (title->IsFinished()) {

					scene = Scene::kTutorial;

					delete title;
					title = nullptr;

					tutorial = new Tutorial();
					tutorial->Initialize(engine);
				}
			}

		}

		break;

	case Scene::kTutorial:

		if (tutorial->IsFinished()) {
			if (tutorial->IsTutorialEnd()) {

				std::ofstream  inputFile("resources//tutorialData.csv");
				inputFile << "true\n";
				inputFile.close();

				scene = Scene::kGame;

				delete tutorial;
				tutorial = nullptr;

				gameScene = new GameScene;
				gameScene->Initialize(engine);
			}
			else if (!tutorial->IsTutorialEnd() &&
				tutorial->IsTitle()) {
				scene = Scene::kTitle;

				delete tutorial;
				tutorial = nullptr;

				title = new TitleScene();
				title->Initialize(engine);
			}
			/*ポーズでリトライを選んだらチュートリアルを最初から*/
			else if (tutorial->IsRetry()) {
				scene = Scene::kTutorial;

				delete tutorial;
				tutorial = nullptr;

				tutorial = new Tutorial();
				tutorial->Initialize(engine);
			}
		}

		break;

	case Scene::kGame:

		if (gameScene->IsFinished()) {

			if (gameScene->IsClear()) {
				scene = Scene::kGameClear;

				delete gameScene;
				gameScene = nullptr;

				gameClear = new GameClear();
				gameClear->Initialize(engine);
			}
			else if (
				!gameScene->IsClear() &&
				gameScene->IsTitle()) {
				scene = Scene::kTitle;

				delete gameScene;
				gameScene = nullptr;

				title = new TitleScene();
				title->Initialize(engine);

			}
			else if (!gameScene->IsClear() &&
				!gameScene->IsTitle() &&
				gameScene->IsPoseMode()) {
				scene = Scene::kGame;

				delete gameScene;
				gameScene = nullptr;

				gameScene = new GameScene();
				gameScene->Initialize(engine);
			}
			else if (!gameScene->IsClear() &&
				!gameScene->IsTitle() &&
				!gameScene->IsPoseMode()
				) {

				scene = Scene::kGameOver;

				delete gameScene;
				gameScene = nullptr;

				gameOver = new GameOver();
				gameOver->Initialize(engine);

			}
		}

		break;

	case Scene::kGameClear:

		if (gameClear->IsFinished()) {
			if (gameClear->IsTitle()) {
				scene = Scene::kTitle;

				delete gameClear;
				gameClear = nullptr;

				title = new TitleScene();
				title->Initialize(engine);
			}
			else {
				scene = Scene::kGame;

				delete gameClear;
				gameClear = nullptr;

				gameScene = new GameScene();
				gameScene->Initialize(engine);
			}
		}

		break;

	case Scene::kGameOver:

		if (gameOver->IsFinished()) {
			if (gameOver->IsTitle()) {

				scene = Scene::kTitle;

				delete gameOver;
				gameOver = nullptr;

				title = new TitleScene();
				title->Initialize(engine);

			}
			else {
				scene = Scene::kGame;

				delete gameClear;
				gameClear = nullptr;

				gameScene = new GameScene();
				gameScene->Initialize(engine);
			}
		}
		break;
	default:
		break;
	}
}

// ゲームの更新処理
void SceneManager::UpdateScene() {

	switch (scene) {

	case Scene::kTitle:

		title->Update(1.0f / 60.0f);

		break;

	case Scene::kTutorial:

		tutorial->Update(1.0f / 60.0f);

		break;

	case Scene::kGame:

		gameScene->Update(1.0f / 60.0f);

		break;

	case Scene::kGameClear:

		gameClear->Update(1.0f / 60.0f);
		break;

	case Scene::kGameOver:

		gameOver->Update(1.0f / 60.0f);
		break;

	default:
		break;
	}
}

// ゲームの描画処理
void SceneManager::DrawScene() {

	switch (scene) {

	case Scene::kTitle:

		title->Draw();

		break;

	case Scene::kTutorial:

		tutorial->Draw();

		break;

	case Scene::kGame:

		gameScene->Draw();

		break;

	case Scene::kGameClear:

		gameClear->Draw();
		break;
	case Scene::kGameOver:

		gameOver->Draw();
		break;

	default:
		break;
	}
}

SceneManager::~SceneManager() {

	delete title;
	title = nullptr;

	delete gameScene;
	gameScene = nullptr;

	delete gameClear;
	gameClear = nullptr;

	delete gameOver;
	gameOver = nullptr;

	delete tutorial;
	tutorial = nullptr;

}