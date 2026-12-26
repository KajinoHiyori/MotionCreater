//========================================================
// 
// 汎用計算処理[math.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _MATH_H_
#define _MATH_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// マクロ定義
//=============================

//=============================
// 計算クラス
//=============================
class CMath
{
public:
	static float AngleNormalize(float fAngle);
	static bool CrossCollisionLeft(D3DXVECTOR3 pos, D3DXVECTOR3 posPoint, D3DXVECTOR3 vecLine);
	static bool CrossCollisionRight(D3DXVECTOR3 pos, D3DXVECTOR3 posPoint, D3DXVECTOR3 vecLine);
	static float SquareRoot(float f1, float f2);
private:
};
#endif
