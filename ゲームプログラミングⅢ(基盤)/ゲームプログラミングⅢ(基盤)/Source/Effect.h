#pragma once
#include <DirectXMath.h>
#include <Effekseer.h>

//エフェクト
class Effect
{
public:
	Effect(const char* filename);
	~Effect() {};

	//再生
	Effekseer::Handle Play(const DirectX::XMFLOAT3& position, float scale = 1.0f);

	//ワイヤー再生
	Effekseer::Handle WirePlay(const DirectX::XMFLOAT3& position, const float scaleZ, const float angle, const Effekseer::Vector3D& axis);

	//停止
	void Stop(Effekseer::Handle handle);

	//座標設定
	void SetPosition(Effekseer::Handle handle, const DirectX::XMFLOAT3& position);

	//スケール設定
	void SetScale(Effekseer::Handle handle, const DirectX::XMFLOAT3& scale);

	//エフェクト角度操作実験
	void SetRotation(Effekseer::Handle handle, const Effekseer::Vector3D& axis, float angle);

	//エフェクトとの距離と角度を求める
	void DemandLength(const DirectX::XMFLOAT3 HitPosition,
		const DirectX::XMFLOAT3 Position,
		DirectX::XMFLOAT3 &length,
		Effekseer::Vector3D &axis,
		float &angle);

private:
	Effekseer::EffectRef effekseerEffect;

};

