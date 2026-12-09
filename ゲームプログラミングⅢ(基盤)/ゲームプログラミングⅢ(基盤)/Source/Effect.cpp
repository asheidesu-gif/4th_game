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

//エフェクトとの距離と角度、軸を求める
//基本的に当たり判定処理orレイキャストとのセットで使う物だと考えた方がいいかも
//この関数でいうlengthは2点間の距離（effekseerのエフェクトの大きさの変更はスケールでしかできないので距離の値をscaleZに入れるものと考える）
//この関数は2点のＡからＢへの角度、回転軸、距離を求めてくれる。（引数名をＡとＢで書いていないのは当たった側と出す場所）
void Effect::DemandLength(const DirectX::XMFLOAT3 HitPosition,			//当たった側のエフェクトのpositionを入れる
	const DirectX::XMFLOAT3 Position,									//エフェクトを出す側のpositionを入れる		エフェクトを出す二点のpositionを入れてあげて
	DirectX::XMFLOAT3 &length,	//エフェクトの長さを格納する格納先
	Effekseer::Vector3D &axis,	//エフェクトの回転軸の格納先
	float &angle)				//エフェクトの角度の格納先
{
	//まずは距離を求める
	DirectX::XMVECTOR HitPos = DirectX::XMLoadFloat3(&HitPosition);					//当たる対象のpositionをこの後の計算に使うためにVECTOR型に変換
	DirectX::XMVECTOR SelfPosition = DirectX::XMLoadFloat3(&Position);				//エフェクトを出す対象のpositionを同じくVECTOR型に変換
	DirectX::XMVECTOR LongVec = DirectX::XMVectorSubtract(HitPos, SelfPosition);	//VECTOR型に変換した上記2つのベクトルを次の計算で使う為にの減法を行う
	DirectX::XMVECTOR Length = DirectX::XMVector3Length(LongVec);					//上で求めた長さが入ったベクトルの距離を求める
	DirectX::XMStoreFloat3(&length, Length);										//距離ってなんやかんや別のところでも使うかもしれないから参照渡しで結果を引数に入れる

	//ここからはeffekseerでエフェクトの角度を変更する関数のSetRotation()を使うために
	// 引数としてaxis,angleが要求されるからその２つを求める
	//まずはaxisから
	DirectX::XMVECTOR NormalizeAngleVec = DirectX::XMVector3Normalize(LongVec);	//上で求めた2つの対象間の長さが入ったLongVecを正規化して方向ベクトルに変換
	//エフェクトのAxis、つまり回転の軸は何軸になるのかを求める為に
	// 正規化されたエフェクシア側でのエフェクトの基準方向なのだが、
	// エフェクトの基準はZ軸プラス方向に作ってもらうように伝えてあるのでXMVectorSetで初期値でZ方向プラスにしておく
	DirectX::XMVECTOR StandardEffectAngle = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);	
	DirectX::XMVECTOR NormalizeEffectAngle = DirectX::XMVector3Normalize(StandardEffectAngle);	//エフェクトの基準方向を正規化しておく
	//外積でhitPositionからpositionへの方向への回転軸を求める
	DirectX::XMVECTOR Axis = DirectX::XMVector3Normalize(DirectX::XMVector3Cross(NormalizeEffectAngle,NormalizeAngleVec));//正規化したNormalizeEffectAngleとAngleVecで外積を求めるがそれの答えが１とは限らない。
	//なので更に正規化してあげてeffekseerのaxisで使える様にしておく
	//effekseerで使う為の引数としてのaxisはVectoer3D型なのでこのままでは使えない。なのでVECTOR型からGetを使ってそのまま参照渡しで落とし込む
	axis.X = DirectX::XMVectorGetX(Axis);
	axis.Y = DirectX::XMVectorGetY(Axis);
	axis.Z = DirectX::XMVectorGetZ(Axis);
	
	//ここからは角度を求める。
	//方向を求める為に必要なアークコサインΘの計算をする為に必要なcosΘを求めたい。
	// なのでcosΘが計算結果となる内積を使用する為に必要な情報がエフェクト基準の正規化した方向ベクトルと対象2つの正規化した方向ベクトルを
	// 内積で求める事で出てきた計算結果はcosΘであると同時にスカラーなのでそこから計算をするためにGetYで取得したcosΘを求めていきます
	float TempDot = DirectX::XMVectorGetY(DirectX::XMVector3Dot(NormalizeEffectAngle, NormalizeAngleVec));
	angle = acosf(TempDot);//最後にアークコサインΘを使ってcosΘからΘだけを求める。
}

