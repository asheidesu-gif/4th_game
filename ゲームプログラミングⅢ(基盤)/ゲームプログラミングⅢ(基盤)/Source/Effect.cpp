#include "System/Graphics.h"
#include "Effect.h"
#include "EffectManager.h"


using namespace DirectX;

//コンストラクタ
Effect::Effect(const char* filename)
{
	//Effekseerのリソースを読み込む
	//EffekseerはUTF-16のファイルパス以外は対応していない為文字コード変換が必要
	char16_t utf16Filename[256];
	Effekseer::ConvertUtf8ToUtf16(utf16Filename, 256, filename);

	//Effekseer::Managerを取得
	Effekseer::ManagerRef effekseerManager = EffectManager::Instance().GetEffekseerManager();

	//Effekseerエフェクトを読み込み
	effekseerEffect = Effekseer::Effect::Create(effekseerManager, (EFK_CHAR*)utf16Filename);


}

//再生
Effekseer::Handle Effect::Play(const DirectX::XMFLOAT3& position, float scale)
{
	Effekseer::ManagerRef effekseerManager = EffectManager::Instance().GetEffekseerManager();

	Effekseer::Handle handle = effekseerManager->Play(effekseerEffect,
		position.x, position.y, position.z);


	Effekseer::Vector3D axiz;

	effekseerManager->SetRotation(handle, 0, 0, 0);	// 回転する
	effekseerManager->SetScale(handle, scale, scale, scale);
	return handle;
}

//ワイヤー再生
Effekseer::Handle Effect::WirePlay(const DirectX::XMFLOAT3& position, const float scaleZ, const float angle, const Effekseer::Vector3D& axis)
{
	Effekseer::ManagerRef effekseerManager = EffectManager::Instance().GetEffekseerManager();

	Effekseer::Handle handle = effekseerManager->Play(effekseerEffect,
		position.x, position.y, position.z);
	effekseerManager->SetRotation(handle, axis, angle);
	//2つのベクトルから任意軸回転と角度を求める方法
	//DirectX::XMVector2Cross←外積が出る　＝　軸出てるかも
	//atan2f(x,y)zがいらないから座標から角度を求められる
	//上の為に座標がいる
	effekseerManager->SetScale(handle, 5.0f, 5.0f, scaleZ * 0.1f);//エフェクトの大きさ処理
	return handle;
}



//停止
void Effect::Stop(Effekseer::Handle handle)
{
	Effekseer::ManagerRef effekseerManager = EffectManager::Instance().GetEffekseerManager();
	effekseerManager->StopEffect(handle);
}


//座標設定
void Effect::SetPosition(Effekseer::Handle handle, const DirectX::XMFLOAT3& position)
{
	Effekseer::ManagerRef effekseerManager = EffectManager::Instance().GetEffekseerManager();
	effekseerManager->SetLocation(handle, position.x, position.y, position.z);
}

//スケール設定
void Effect::SetScale(Effekseer::Handle handle, const DirectX::XMFLOAT3& scale)
{
	Effekseer::ManagerRef effekseerManager = EffectManager::Instance().GetEffekseerManager();
	effekseerManager->SetScale(handle, scale.x, scale.y, scale.z);
}

//角度変更関数
void Effect::SetRotation(Effekseer::Handle handle, const Effekseer::Vector3D& axis, float angle)
{
	Effekseer::ManagerRef effekseerManager = EffectManager::Instance().GetEffekseerManager();
	effekseerManager->SetRotation(handle, axis, angle);
}

