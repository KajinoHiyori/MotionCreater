//==========================================
// 
// 汎用計算処理[math.cpp]
// Author : Kajino Hiyori
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "math.h"

//=============================
// 角度計算
//=============================
float CMath::AngleNormalize(float fAngle)
{
	if (fAngle > D3DX_PI)
	{
		fAngle -= D3DX_PI * 2;
	}
	if (fAngle < -D3DX_PI)
	{
		fAngle += D3DX_PI * 2;
	}
	return fAngle;
}

//=============================
// 外積計算
//=============================
bool CMath::CrossCollisionLeft(D3DXVECTOR3 pos, D3DXVECTOR3 posPoint, D3DXVECTOR3 vecLine)
{
	bool bCollision = false;	// 衝突判定

	D3DXVECTOR3 vecToPos = pos - posPoint;
	if (((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z)) > 0.0f)
	{
		bCollision = true;
	}
	return bCollision;
}

//=============================
// 外積判定
//=============================
bool CMath::CrossCollisionRight(D3DXVECTOR3 pos, D3DXVECTOR3 posPoint, D3DXVECTOR3 vecLine)
{
	bool bCollision = false;	// 衝突判定

	D3DXVECTOR3 vecToPos = pos - posPoint;
	if (((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z)) < 0.0f)
	{ // モデルの左奥基点
		bCollision = true;
	}
	return bCollision;
}

//=============================
// 平方根判定
//=============================
float CMath::SquareRoot(float f1, float f2)
{
	return sqrtf(f1 * f1 + f2 * f2);
}