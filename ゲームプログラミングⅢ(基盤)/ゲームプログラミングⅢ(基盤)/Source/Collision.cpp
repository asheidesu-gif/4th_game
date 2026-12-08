#include "Collision.h"
#include <DirectXCollision.h>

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

		//レイをメッシュのローカル空間に変換する
		DirectX::XMMATRIX InverseWorldTransform = DirectX::XMMatrixInverse(nullptr, WorldTransform);
		DirectX::XMVECTOR LocalRayStart = DirectX::XMVector3Transform(RayStart, InverseWorldTransform);
		DirectX::XMVECTOR LocalRayEnd = DirectX::XMVector3Transform(RayEnd, InverseWorldTransform);
		DirectX::XMVECTOR LocalRayVec = DirectX::XMVectorSubtract(LocalRayEnd, LocalRayStart);
		DirectX::XMVECTOR LocalRayDirection = DirectX::XMVector3Normalize(LocalRayVec);
		float distance = DirectX::XMVectorGetX(DirectX::XMVector3Length(LocalRayVec));

		//メッシュ内全ての三角形と交差判定を行う
		for (size_t i = 0; i < mesh.indices.size(); i += 3)
		{
			//三角形の頂点座標を取得
			const ModelResource::Vertex& a = mesh.vertices.at(mesh.indices.at(i + 0));
			const ModelResource::Vertex& b = mesh.vertices.at(mesh.indices.at(i + 1));
			const ModelResource::Vertex& c = mesh.vertices.at(mesh.indices.at(i + 2));

			DirectX::XMVECTOR A = DirectX::XMLoadFloat3(&a.position);
			DirectX::XMVECTOR B = DirectX::XMLoadFloat3(&b.position);
			DirectX::XMVECTOR C = DirectX::XMLoadFloat3(&c.position);

			//三角形の交差判定
			if (DirectX::TriangleTests::Intersects(LocalRayStart, LocalRayDirection, A, B, C, distance))
			{
				//メッシュのローカル空間での交点を求める
				DirectX::XMVECTOR LocalHitVec = DirectX::XMVectorScale(LocalRayDirection, distance);
				DirectX::XMVECTOR LocalHitPosition = DirectX::XMVectorAdd(LocalRayStart, LocalHitVec);

				//メッシュのローカル空間での交点をワールド空間に変換する
				DirectX::XMVECTOR WorldHitPosition = DirectX::XMVector3Transform(LocalHitPosition, WorldTransform);

				//ワールド空間でのレイの始点から交点までの距離を求める
				DirectX::XMVECTOR WorldHitVec = DirectX::XMVectorSubtract(WorldHitPosition, RayStart);
				DirectX::XMVECTOR WorldHitDist = DirectX::XMVector3Length(WorldHitVec);
				float WorldHitDistance = DirectX::XMVectorGetX(WorldHitDist);

				//交点までの距離が今までに計算した交点より近い場合は交差したと判定する
				if (WorldHitDistance <= NearestDist)
				{
					//メッシュのローカル空間上の法線ベクトルを算出する
					DirectX::XMVECTOR AB = DirectX::XMVectorSubtract(B, A);
					DirectX::XMVECTOR BC = DirectX::XMVectorSubtract(C, B);
					DirectX::XMVECTOR LocalHitNormal = DirectX::XMVector3Cross(AB, BC);

					//メッシュのローカル空間での法線ベクトルをワールド空間に変換する←またいつもの
					DirectX::XMVECTOR WorldHitNormal = DirectX::XMVector3TransformNormal(LocalHitNormal, WorldTransform);

					//三角形のの表裏判定(内積値がマイナスなら表向きということになるなぁ！)
					DirectX::XMVECTOR Dot = DirectX::XMVector3Dot(LocalRayDirection, LocalHitNormal);
					float dot = DirectX::XMVectorGetX(Dot);
					if (dot < 0)
					{
						//ヒット情報を格納
						DirectX::XMStoreFloat3(&hitNormal, DirectX::XMVector3Normalize(WorldHitNormal));
						DirectX::XMStoreFloat3(&hitPosition, WorldHitPosition);

						//交点までの距離を更新する
						NearestDist = WorldHitDistance;
						hit = true;
					}
				}
			}
		}
		return hit;
	}
}
