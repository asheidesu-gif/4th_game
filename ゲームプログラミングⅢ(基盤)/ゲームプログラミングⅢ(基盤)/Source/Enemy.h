#pragma once
#include "System/ModelRenderer.h"
#include "Character.h"

//エネミー
class Enemy : public Character
{
public:
	Enemy(){}
	~Enemy() override{}

	//更新処理
	virtual void Update(float elapsedTime) = 0;//純粋仮想関数の為=0をつける
	//Updateを継承先で必ず作ってくださいという意味

	//描画処理
	virtual void Render(const RenderContext& rc, ModelRenderer* renderer) = 0;
};
