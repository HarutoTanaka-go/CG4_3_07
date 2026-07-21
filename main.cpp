#include <Windows.h>

#include "GameScene.h"
#include "KamataEngine.h"
#include "TitleScene.h"

using namespace KamataEngine;

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// エンジン初期化
	KamataEngine::Initialize(L"LE3D_15_タナカ_ハルト");

	// DirectX
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	// タイトル生成
	TitleScene* titleScene = new TitleScene();
	titleScene->Initialize();

	// ゲームシーン（まだ作らない）
	GameScene* gameScene = nullptr;

	// タイトル中か
	bool isTitle = true;

	// メインループ
	while (true) {

		if (KamataEngine::Update()) {
			break;
		}

		//=====================
		// 更新
		//=====================
		if (isTitle) {

			titleScene->Update();

			// タイトル終了
			if (titleScene->IsFinished()) {

				delete titleScene;
				titleScene = nullptr;

				gameScene = new GameScene();
				gameScene->Initialize();

				isTitle = false;
			}
		} else {

			gameScene->Update();
		}

		//=====================
		// 描画
		//=====================
		dxCommon->PreDraw();

		if (isTitle) {
			titleScene->Draw();
		} else {
			gameScene->Draw();
		}

		dxCommon->PostDraw();
	}

	// 解放
	delete gameScene;
	gameScene = nullptr;

	delete titleScene;
	titleScene = nullptr;

	KamataEngine::Finalize();

	return 0;
}