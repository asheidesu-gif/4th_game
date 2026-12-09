#include "System/Input.h"
#include "CameraController.h"
#include "Camera.h"


CameraController::CameraController()
{
	p = new Player;
}

DirectX::XMFLOAT3 eye;
//更新処理
void CameraController::Update(float elapsedTime)
{
	GamePad& gamePad = Input::Instance().GetGamePad();
	float ax = gamePad.GetAxisRX();//右スティックの左右入力の取得
	float ay = gamePad.GetAxisRY();//右スティックの上下入力の取得
	//カメラの回転速度
	float speed = rollSpeed * elapsedTime;

	//スティックの入力値に合わせてX軸とY軸を回転
	angle.x += speed * ay;
	angle.y += speed * ax;

	//カメラの可動域を制限
	if (angle.x < minAngleX)
	{
		angle.x = minAngleX;
	}
	if (angle.x > maxAngleX)
	{
		angle.x = maxAngleX;
	}

	//Y軸の回転を‐３．１４～３．１４に収まるようにする
	if (angle.y < DirectX::XM_PI)
	{
		angle.y += DirectX::XM_2PI;
	}
	if (angle.y > DirectX::XM_PI)
	{
		angle.y -= DirectX::XM_2PI;
	}

	//カメラ回転値を回転行列に変換
	DirectX::XMMATRIX Transform = DirectX::XMMatrixRotationRollPitchYaw(angle.x, angle.y, angle.z);

	//回転行列から前方向ベクトルを取り出す
	DirectX::XMVECTOR Front = Transform.r[2];
	DirectX::XMFLOAT3 front;
	DirectX::XMStoreFloat3(&front, Front);

	//一人称にする←xに+0.01fしないとなぜかクラッシュする

	eye.x = target.x + 0.01f;
	eye.y = target.y;
	eye.z = target.z;
	if (GetAsyncKeyState('P') & 0x8000)
	{
		eye.x = target.x - front.x * range;//フロントはただの向いてる方向
		eye.y = target.y - front.y * range;
		eye.z = target.z - front.z * range;//targetから後ろ方向にrange分離す
	}
	
	

	


	//カメラの視点と注視点を設定
	Camera::Instance().SetLookAt(eye, target, DirectX::XMFLOAT3(0, 1, 0));
}