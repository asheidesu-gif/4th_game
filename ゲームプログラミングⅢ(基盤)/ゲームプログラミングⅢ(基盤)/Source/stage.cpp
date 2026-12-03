#include "stage.h"

//コンストラクタ
Stage::Stage()
{
	//ステージモデルの読み込み
	model = new Model("Data/Model/Stage/ExampleStage.mdl");
}

Stage::~Stage()
{
	//ステージモデルの破棄
	delete model;
}
//更新処理

void Stage::Update(float elapsedTime)
{
	//今は特にやることがない
}

//描画処理←ステージモデルを変形なしの状態で3D画面に描画している
void Stage::Render(const RenderContext& rc, ModelRenderer* renderer)
{
	DirectX::XMFLOAT4X4 transform;
	DirectX::XMStoreFloat4x4(&transform, DirectX::XMMatrixIdentity());

	//レンダラーにモデルを描画してもらう
	renderer-> Render(rc, transform, model, ShaderId::Lambert);
	//  rcはカメラやライトの描画に必要な情報　　transformはモデル(stage)の位置、回転、スケール　　
	// modelは実際に描画スル３Dモデル    ShaderId::Lambertはどんな陰影表現で書くか
}