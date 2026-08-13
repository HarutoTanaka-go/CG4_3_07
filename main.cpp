#include <Windows.h>
#include <cmath>
#include <vector>

#include "KamataEngine.h"

using namespace KamataEngine;

//==================================================
// グラフ設定
//==================================================

// グラフの原点
const Vector2 kGraphOrigin = {640.0f, 360.0f};

// 1.0あたりの画面上の大きさ
const float kGraphScale = 90.0f;

// グラフを描画する範囲
const float kMinX = -7.0f;
const float kMaxX = 7.0f;

// グラフを何本の線分に分けるか
const int kGraphDivision = 200;

//==================================================
// 四角形のサイズ
//==================================================

const float kRectWidth = 100.0f;
const float kRectHeight = 36.0f;

//==================================================
// 接点のx座標
//==================================================

float x = 0.0f;

//==================================================
// 白テクスチャ
//==================================================

int whiteTextureHandle = -1;

//==================================================
// 線をSpriteで描画する関数
//==================================================

void DrawLine(Sprite* sprite, const Vector2& start, const Vector2& end) {

	// 線分のX方向の長さ
	float dx = end.x - start.x;

	// 線分のY方向の長さ
	float dy = end.y - start.y;

	// 線分の長さ
	float length = std::sqrt(dx * dx + dy * dy);

	// 線分の角度
	float angle = std::atan2(dy, dx);

	// 始点を設定
	sprite->SetPosition(start);

	// Spriteを線の長さに合わせる
	sprite->SetSize({length, 2.0f});

	// 線の角度に合わせて回転
	sprite->SetRotation(angle);

	// 始点を線の左端にする
	sprite->SetAnchorPoint({0.0f, 0.5f});

	// 描画
	sprite->Draw();
}

//==================================================
// Windowsアプリのエントリーポイント
//==================================================

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	//==================================================
	// KamataEngine 初期化
	//==================================================

	KamataEngine::Initialize(L"SinGraph");

	//==================================================
	// DirectX
	//==================================================

	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	//==================================================
	// Input
	//==================================================

	Input* input = Input::GetInstance();

	//==================================================
	// 白テクスチャ読み込み
	//==================================================

	whiteTextureHandle = TextureManager::Load("white1x1.png");

	//==================================================
	// sinグラフ用Sprite
	//==================================================

	std::vector<Sprite*> graphLines;

	for (int i = 0; i < kGraphDivision; i++) {

		Sprite* line = Sprite::Create(whiteTextureHandle, {0.0f, 0.0f}, {0.8f, 1.0f, 1.0f, 0.27f}, {0.0f, 0.5f});

		// 線の初期サイズ
		line->SetSize({1.0f, 2.0f});

		graphLines.push_back(line);
	}

	//==================================================
	// 接点用Sprite
	//==================================================

	Sprite* contactSprite = Sprite::Create(whiteTextureHandle, {0.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.5f, 0.5f});

	// 接点の大きさ
	contactSprite->SetSize({12.0f, 12.0f});

	//==================================================
	// 接線用Sprite
	//==================================================

	Sprite* tangentSprite = Sprite::Create(whiteTextureHandle, {0.0f, 0.0f}, {1.0f, 0.0f, 1.0f, 1.0f}, {0.0f, 0.5f});

	tangentSprite->SetSize({1.0f, 2.0f});

	//==================================================
	// 法線用Sprite
	//==================================================

	Sprite* normalSprite = Sprite::Create(whiteTextureHandle, {0.0f, 0.0f}, {0.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 0.5f});

	normalSprite->SetSize({1.0f, 2.0f});

	//==================================================
	// 四角形用Sprite
	//==================================================

	Sprite* rectangleSprite = Sprite::Create(whiteTextureHandle, {0.0f, 0.0f}, {1.0f, 0.53f, 0.0f, 0.53f}, {0.5f, 0.5f});

	rectangleSprite->SetSize({kRectWidth, kRectHeight});

	//==================================================
	// メインループ
	//==================================================

	while (true) {

		//==================================================
		// エンジン更新
		//==================================================

		if (KamataEngine::Update()) {
			break;
		}

		//==================================================
		// ① xを更新
		//==================================================

		if (input->PushKey(DIK_LEFT)) {

			x -= 0.03f;
		}

		if (input->PushKey(DIK_RIGHT)) {

			x += 0.03f;
		}

		//==================================================
		// ② yとy'を計算
		//==================================================

		// y = sin(x)
		float y = std::sin(x);

		// y' = cos(x)
		float derivative = std::cos(x);

		//==================================================
		// ③ 接点Pを画面座標へ変換
		//==================================================

		Vector2 contactPoint = {

		    kGraphOrigin.x + x * kGraphScale,

		    kGraphOrigin.y - y * kGraphScale};

		//==================================================
		// ④ 接線ベクトル
		//==================================================

		Vector2 tangent = {

		    1.0f, -derivative};

		//==================================================
		// ⑤ 接線ベクトルを正規化
		//==================================================

		float tangentLength = std::sqrt(tangent.x * tangent.x + tangent.y * tangent.y);

		tangent.x /= tangentLength;

		tangent.y /= tangentLength;

		//==================================================
		// ⑥ 法線ベクトル
		//==================================================

		Vector2 normal = {

		    tangent.y, -tangent.x};

		//==================================================
		// ⑦ 四角形の4頂点を計算
		//==================================================

		// 左下
		Vector2 rectLeftBottom = {

		    contactPoint.x - tangent.x * kRectWidth / 2.0f,

		    contactPoint.y - tangent.y * kRectWidth / 2.0f};

		// 右下
		Vector2 rectRightBottom = {

		    contactPoint.x + tangent.x * kRectWidth / 2.0f,

		    contactPoint.y + tangent.y * kRectWidth / 2.0f};

		// 左上
		Vector2 rectLeftTop = {

		    rectLeftBottom.x + normal.x * kRectHeight,

		    rectLeftBottom.y + normal.y * kRectHeight};

		// 右上
		Vector2 rectRightTop = {

		    rectRightBottom.x + normal.x * kRectHeight,

		    rectRightBottom.y + normal.y * kRectHeight};

		//==================================================
		// sinグラフの線分を計算
		//==================================================

		float step = (kMaxX - kMinX) / static_cast<float>(kGraphDivision);

		for (int i = 0; i < kGraphDivision; i++) {

			// グラフ上のX座標
			float x0 = kMinX + step * static_cast<float>(i);

			float x1 = x0 + step;

			// sinの値
			float y0 = std::sin(x0);

			float y1 = std::sin(x1);

			// 画面上の座標
			Vector2 p0 = {

			    kGraphOrigin.x + x0 * kGraphScale,

			    kGraphOrigin.y - y0 * kGraphScale};

			Vector2 p1 = {

			    kGraphOrigin.x + x1 * kGraphScale,

			    kGraphOrigin.y - y1 * kGraphScale};

			// 線の長さ
			float dx = p1.x - p0.x;

			float dy = p1.y - p0.y;

			float length = std::sqrt(dx * dx + dy * dy);

			// 線の角度
			float angle = std::atan2(dy, dx);

			// Spriteに設定
			graphLines[i]->SetPosition(p0);

			graphLines[i]->SetSize({length, 2.0f});

			graphLines[i]->SetRotation(angle);

			graphLines[i]->SetAnchorPoint({0.0f, 0.5f});
		}

		//==================================================
		// 接点の位置
		//==================================================

		contactSprite->SetPosition(contactPoint);

		//==================================================
		// 接線
		//==================================================

		const float kTangentLength = 100.0f;

		Vector2 tangentStart = {

		    contactPoint.x - tangent.x * kTangentLength,

		    contactPoint.y - tangent.y * kTangentLength};

		Vector2 tangentEnd = {

		    contactPoint.x + tangent.x * kTangentLength,

		    contactPoint.y + tangent.y * kTangentLength};

		//==================================================
		// 法線
		//==================================================

		const float kNormalLength = 70.0f;

		Vector2 normalEnd = {

		    contactPoint.x + normal.x * kNormalLength,

		    contactPoint.y + normal.y * kNormalLength};

		//==================================================
		// 四角形の位置と回転
		//==================================================

		rectangleSprite->SetPosition(contactPoint);

		float rectangleAngle = std::atan2(tangent.y, tangent.x);

		rectangleSprite->SetRotation(rectangleAngle);

		//==================================================
		// 描画開始
		//==================================================

		dxCommon->PreDraw();

		Sprite::PreDraw();

		//==================================================
		// sinグラフを描画
		//==================================================

		for (int i = 0; i < kGraphDivision; i++) {

			graphLines[i]->Draw();
		}

		//==================================================
		// 接点を描画
		//==================================================

		contactSprite->Draw();

		//==================================================
		// 接線を描画
		//==================================================

		DrawLine(tangentSprite, tangentStart, tangentEnd);

		//==================================================
		// 法線を描画
		//==================================================

		DrawLine(normalSprite, contactPoint, normalEnd);

		//==================================================
		// 四角形を描画
		//==================================================

		rectangleSprite->Draw();

		//==================================================
		// Sprite描画終了
		//==================================================

		Sprite::PostDraw();

		//==================================================
		// 描画終了
		//==================================================

		dxCommon->PostDraw();
	}

	//==================================================
	// 解放
	//==================================================

	for (Sprite* sprite : graphLines) {

		delete sprite;
	}

	delete contactSprite;
	delete tangentSprite;
	delete normalSprite;
	delete rectangleSprite;

	//==================================================
	// KamataEngine終了
	//==================================================

	KamataEngine::Finalize();

	return 0;
}