#pragma once

#include "System/ModelRenderer.h"
#include "Character.h"
//プレイヤー
class Player : public Character
{
public:
	Player();
	~Player() override;

	//デバック用GUI描画
	void DrawDebugGUI();
	//更新処理
	void Update(float elapsedTime);
	//描画処理
	void Render(const RenderContext& rc, ModelRenderer* renderer);

	//デバックプリミティブ描画
	void RenderDebugPrimitive(const RenderContext& rc, ShapeRenderer* renderer);

	//ジャンプ入力処理
	void InputJump();

protected:
	//着地した時に呼ばれる
	void OnLanding() override;

private:
	//スティック入力値から移動ベクトルを取得
	DirectX::XMFLOAT3 GetMoveVec() const;

	//移動入力処理
	void InputMove(float elapsedTime);

	//プレイヤーとエネミーとの衝突判定
	void CollisionPlayerVsEnemies();

private:
	Model* model = nullptr;
	float moveSpeed = 30.0f;
	float turnSpeed = DirectX::XMConvertToRadians(720);

	float jumpSpeed = 12.0f;
	int jumpCount = 0;
	int jumpLimit = 2;
};
