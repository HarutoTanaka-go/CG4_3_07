#include "GameScene.h"
#include <random>

using namespace KamataEngine;
using namespace MathUtility;

const size_t kMaxParticles = 50;

std::random_device seedGenerator;
std::mt19937 randomEngine(seedGenerator());
std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);

// デストラクタ
GameScene::~GameScene() {
	// 3Dモデルデータの解放
	delete modelParticle_;

	// パーティクルの解放
	for (Particle* particle : particles_) {
		delete particle;
	}
	particles_.clear();
}

// 初期化
void GameScene::Initialize() {
	// 乱数の初期化
	srand((unsigned)time(NULL));

	// 3Dモデルデータの生成
	modelParticle_ = Model::CreateSphere(4, 4);

	// カメラの初期化
	camera_.Initialize();
	// 追加
	camera_.translation_ = {0.0f, 0.0f, -50.0f};
	camera_.rotation_ = {0.0f, 0.0f, 0.0f};
	camera_.UpdateMatrix();
}

// 更新
void GameScene::Update() {
	// 確率で発生
	if (rand() % 3 == 0) {
		// 発生位置は乱数
		Vector3 position = {distribution(randomEngine) * 30.0f, distribution(randomEngine) * 20.0f, 0};
		// パーティクルの生成
		ParticleBorn(position);
	}
	// パーティクルの更新
	for (Particle* particle : particles_) {
		particle->Update();
	}

	// 終了フラグの立ったパーティクルを削除
	particles_.remove_if([](Particle* particle) {
		if (particle->IsFinished() == true) {
			delete particle;
			return true;
		}
		return false;
	});
}

// 描画
void GameScene::Draw() {
	// 3Dモデル描画前処理
	Model::PreDraw();

	// パーティクル描画
	for (Particle* particle : particles_) {
		particle->Draw(camera_);
	}

	// 3Dモデル描画後処理
	Model::PostDraw();
}

// パーティクルの発生
void GameScene::ParticleBorn(Vector3 position) {
	// すでに上限なら生成しない
	if (particles_.size() >= kMaxParticles) {
		return;
	}

	// パーティクルの生成
	for (int i = 0; i < 5 && particles_.size() < kMaxParticles; i++) {
		Particle* particle = new Particle();

		Vector3 velocity = {distribution(randomEngine), distribution(randomEngine), 0};

		Normalize(velocity);
		velocity *= distribution(randomEngine);
		velocity *= 0.1f;

		particle->Initialize(modelParticle_, position, velocity);

		particles_.push_back(particle);
	}
}
