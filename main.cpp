#include <Windows.h>
#include <cmath>

#include "KamataEngine.h"

using namespace KamataEngine;

// ウィンドウサイズ
const int kWindowWidth = 1280;
const int kWindowHeight = 720;

// グラフ設定
const Vector2 kGraphOrigin = {640.0f, 360.0f};
const float kGraphScale = 90.0f;

const float kMinX = -7.0f;
const float kMaxX = 7.0f;

const int kGraphDivision = 200;

// 四角形のサイズ
const float kRectWidth = 100.0f;
const float kRectHeight = 36.0f;

// 接点のx
float x = 0.0f;

// 白テクスチャ
int whiteTextureHandle = -1;

// Windowsアプリでのエントリーポイント
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	//==================================================
	// KamataEngine 初期化
	//==================================================
	KamataEngine::Initialize(L"SinGraph");

	// DirectX
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	// 白テクスチャ
	whiteTextureHandle = TextureManager::Load("white1x1.png");

	//==================================================
	// メインループ
	//==================================================
	while (true) {

		// エンジン更新
		if (KamataEngine::Update()) {
			break;
		}

		//==================================================
		// ① xを更新
		//==================================================

		if (Input::GetInstance()->PushKey(DIK_LEFT)) {
			x -= 0.03f;
		}

		if (Input::GetInstance()->PushKey(DIK_RIGHT)) {
			x += 0.03f;
		}

		//==================================================
		// ② yとy'を計算
		//==================================================

		float y = std::sin(x);

		// sin(x)の微分
		float derivative = std::cos(x);

		//==================================================
		// ③ 接点Pを画面座標へ変換
		//==================================================

		Vector2 contactPoint = {kGraphOrigin.x + x * kGraphScale, kGraphOrigin.y - y * kGraphScale};

		//==================================================
		// ④ 接線ベクトル t
		//==================================================

		Vector2 tangent = {1.0f, -derivative};

		//==================================================
		// ⑤ 正規化して u を求める
		//==================================================

		float tangentLength = std::sqrt(tangent.x * tangent.x + tangent.y * tangent.y);

		tangent.x /= tangentLength;
		tangent.y /= tangentLength;

		//==================================================
		// ⑥ 法線 n
		//==================================================

		Vector2 normal = {tangent.y, -tangent.x};

		//==================================================
		// ⑦ 四角形の4頂点を計算
		//==================================================

		// BL
		Vector2 rectLeftBottom = {
		    contactPoint.x - tangent.x * kRectWidth / 2.0f,

		    contactPoint.y - tangent.y * kRectWidth / 2.0f};

		// BR
		Vector2 rectRightBottom = {
		    contactPoint.x + tangent.x * kRectWidth / 2.0f,

		    contactPoint.y + tangent.y * kRectWidth / 2.0f};

		// TL
		Vector2 rectLeftTop = {
		    rectLeftBottom.x + normal.x * kRectHeight,

		    rectLeftBottom.y + normal.y * kRectHeight};

		// TR
		Vector2 rectRightTop = {
		    rectRightBottom.x + normal.x * kRectHeight,

		    rectRightBottom.y + normal.y * kRectHeight};

		//==================================================
		// 描画開始
		//==================================================

		dxCommon->PreDraw();

		//==================================================
		// sinグラフを描画
		//==================================================

		float step = (kMaxX - kMinX) / static_cast<float>(kGraphDivision);

		for (int i = 0; i < kGraphDivision; i++) {

			float x0 = kMinX + step * static_cast<float>(i);

			float x1 = x0 + step;

			float y0 = std::sin(x0);
			float y1 = std::sin(x1);

			// p0
			Vector2 p0 = {
			    kGraphOrigin.x + x0 * kGraphScale,

			    kGraphOrigin.y - y0 * kGraphScale};

			// p1
			Vector2 p1 = {
			    kGraphOrigin.x + x1 * kGraphScale,

			    kGraphOrigin.y - y1 * kGraphScale};

			// 短い線分をつなげてsinグラフにする
			KamataEngine::DrawLine(static_cast<int>(p0.x), static_cast<int>(p0.y), static_cast<int>(p1.x), static_cast<int>(p1.y), 0x44CCFFFF);
		}

		//==================================================
		// 接点を描画
		//==================================================

		KamataEngine::DrawEllipse(static_cast<int>(contactPoint.x), static_cast<int>(contactPoint.y), 6, 6, 0.0f, 0xFFFFFFFF, kFillModeSolid);

		//==================================================
		// 接線を描画
		//==================================================

		const float kTangentLength = 100.0f;

		Vector2 tangentStart = {
		    contactPoint.x - tangent.x * kTangentLength,

		    contactPoint.y - tangent.y * kTangentLength};

		Vector2 tangentEnd = {
		    contactPoint.x + tangent.x * kTangentLength,

		    contactPoint.y + tangent.y * kTangentLength};

		KamataEngine::DrawLine(static_cast<int>(tangentStart.x), static_cast<int>(tangentStart.y), static_cast<int>(tangentEnd.x), static_cast<int>(tangentEnd.y), 0xFFFF00FF);

		//==================================================
		// 法線を描画
		//==================================================

		const float kNormalLength = 70.0f;

		Vector2 normalEnd = {
		    contactPoint.x + normal.x * kNormalLength,

		    contactPoint.y + normal.y * kNormalLength};

		KamataEngine::DrawLine(static_cast<int>(contactPoint.x), static_cast<int>(contactPoint.y), static_cast<int>(normalEnd.x), static_cast<int>(normalEnd.y), 0xFF00FFFF);

		//==================================================
		// 四角形を描画
		//==================================================

		KamataEngine::DrawQuad(
		    static_cast<int>(rectLeftTop.x), static_cast<int>(rectLeftTop.y),

		    static_cast<int>(rectRightTop.x), static_cast<int>(rectRightTop.y),

		    static_cast<int>(rectLeftBottom.x), static_cast<int>(rectLeftBottom.y),

		    static_cast<int>(rectRightBottom.x), static_cast<int>(rectRightBottom.y),

		    0, 0, 1, 1, whiteTextureHandle, 0x88FF8800);

		//==================================================
		// 描画終了
		//==================================================

		dxCommon->PostDraw();
	}

	//==================================================
	// 終了処理
	//==================================================

	KamataEngine::Finalize();

	return 0;
}
