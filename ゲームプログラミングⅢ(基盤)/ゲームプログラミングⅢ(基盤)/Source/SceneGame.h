#pragma once
#include "stage.h"
#include "player.h"
#include "CameraController.h"
#include "Effect.h"

// ゲームシーン
class SceneGame
{
public:
	SceneGame() {};
	~SceneGame() {};

	// 初期化
	void Initialize();

	// 終了化
	void Finalize();

	// 更新処理
	void Update(float elapsedTime);

	// 描画処理
	void Render();

	// GUI描画
	void DrawGUI();

private:
	Stage* stage = nullptr;//Stageが存在している場所を保管できる変数stageを作ったがStageはまだ制作できていないから何も刺さないnullptrにしてある。
	Player* player = nullptr;
	CameraController* cameraController = nullptr;
	Effect* TmpEffect = nullptr;
	DirectX::XMFLOAT3 p = { 0, 0, 0 };
};

