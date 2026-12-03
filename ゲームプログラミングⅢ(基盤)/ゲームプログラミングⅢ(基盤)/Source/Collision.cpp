#include "Collision.h"

//球と球の交差判定
bool Collision::IntersectSphereVsSphere(
	const DirectX::XMFLOAT3& positionA,
	float radiusA,
	const DirectX::XMFLOAT3& positionB,
	float radiusB,
	DirectX::XMFLOAT3& outPositionB)
{
	//A->B単位ベクトル算出
	DirectX::XMVECTOR PositionA = DirectX::XMLoadFloat3(&positionA);
	DirectX::XMVECTOR PositionB = DirectX::XMLoadFloat3(&positionB);
	DirectX::XMVECTOR Vec = DirectX::XMVectorSubtract(PositionB, PositionA);
	DirectX::XMVECTOR LengthSq = DirectX::XMVector3Length(Vec);//DirectX::XMVector3LengthSqの場合は2乗で計算
	float lengthSq;
	DirectX::XMStoreFloat(&lengthSq, LengthSq);
	DirectX::XMVECTOR tentativeVec = DirectX::XMVector3Normalize(Vec);

	//距離判定
	float range = (radiusB + radiusA);
	if (lengthSq >= range)
	{
		return false;
	}

	//AがBを押し出す
	DirectX::XMVECTOR OutPositionB = DirectX::XMLoadFloat3(&outPositionB);
	float tentativeRange = range - lengthSq;
	DirectX::XMVECTOR tentativeB = DirectX::XMVectorScale(tentativeVec, tentativeRange);
	OutPositionB = DirectX::XMVectorAdd(tentativeB, PositionB);
	DirectX::XMStoreFloat3(&outPositionB, OutPositionB);
	return true;
}

//円柱と円柱の交差判定
bool Collision::IntersectCylinderVsCylinder(
	const DirectX::XMFLOAT3& positionA,
	float radiusA,
	float heightA,
	const DirectX::XMFLOAT3& positionB,
	float radiusB,
	float heightB,
	DirectX::XMFLOAT3& outPositionB)
{
	//Aの足元がBの頭より上なら当たってない
	if (positionA.y > positionB.y + heightB)
	{
		return false;
	}
	//Aの頭がBの足元より下なら当たってない
	if (positionA.y + heightA < positionB.y)
	{
		return false;
	}
	//XZ平面での範囲チェック
	float vx = (positionB.x - positionA.x);//xの長さ
	float vz = (positionB.z - positionA.z);//zの長さ
	float range = (radiusA + radiusB);//円同士の距離
	float distXZ = sqrtf(vx * vx + vz * vz);//XZ方面で見た時の距離
	if (range < distXZ)
	{
		return false;
	}

	//単位ベクトル化
	vx /= distXZ;
	vz /= distXZ;

	//AがBを押し出す
	outPositionB.x = positionA.x + (vx * range);
	outPositionB.y = positionB.y;
	outPositionB.z = positionA.z + (vz * range);

	return true;
}

//レイキャスト
bool Collision::RayCast(
	const DirectX::XMFLOAT3& start,
	const DirectX::XMFLOAT3& end,
	const DirectX::XMFLOAT4X4& worldTransform,
	const Model* model,
	DirectX::XMFLOAT3& hitPosition,
	DirectX::XMFLOAT3& hitNormal)
{
	bool hit = false;

	//始点と終点からベクトルの長さを求める
	DirectX::XMVECTOR RayStart = DirectX::XMLoadFloat3(&start);
	DirectX::XMVECTOR RayEnd = DirectX::XMLoadFloat3(&end);
	DirectX::XMVECTOR RayVec = DirectX::XMVectorSubtract(RayEnd, RayStart);
	DirectX::XMVECTOR RayLength = DirectX::XMVector3Length(RayVec);//start endからレイの最大距離を求める

	float NearestDist = DirectX::XMVectorGetX(RayLength);//最も近いレイの交差地点までのベクトル
	if (NearestDist <= 0.0f)//レイに長さがないなら処理実行しない
	{
		return false;
	}
	DirectX::XMMATRIX ParentWorldTransform = DirectX::XMLoadFloat4x4(&worldTransform);

	//モデル内の全てのメッシュと交差判定を行う
	//メッシュのローカル空間上の情報とワールド空間の情報の相違を統合する
	const ModelResource* resource = model->GetResource();			//モデルの元データを取得する
	for (const ModelResource::Mesh& mesh : resource->GetMeshes())	//const ModelResource::Mesh& meshで取得したメッシュを1つずつ参照
	{
		//メッシュのワールド行列を求める
		const Model::Node& node = model->GetNodes().at(mesh.nodeIndex);		//メッシュに対応するノードを取得（for文で全部行うから全ノードの取得）
		DirectX::XMMATRIX GlobalTransform = DirectX::XMLoadFloat4x4(&node.globalTransform);		//ノードの変換行列を計算用にXMMATRIXに変換
		DirectX::XMMATRIX WorldTransform = DirectX::XMMatrixMultiply(GlobalTransform, ParentWorldTransform);	//ノードの変換行列とモデル全体のワールド行列を掛けてメッシュのワールド行列を作成

	}
