//========================================================
// 
// Field処理[field.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _FIELD_H_
#define	_FIELD_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define NUM_FIELDWALL	(4)	// フィールドの壁面数
//=============================
// 前方宣言
//=============================
class CPolygon3D;
class CPolygonField;

//=============================
// プレイヤークラス
//=============================
class CField : public CObject
{
public:
	// モーションの種類
	typedef enum
	{
		MOTIONUNDER_WALK = 0,		// 歩き
		MOTIONUNDER_RUN,			// 走る
		MOTIONUNDER_JUMP,			// ジャンプ
		MOTIONUNDER_FALLX,			// X方向管理落下
		MOTIONUNDER_MAX
	}MOTIONTYPE;

	CField(CObject::PRIORITY priority = CObject::PRIORITY_FIELD);
	~CField();
	static CField* Create(void);
	static CField* Create(const char* pFilePath);
	HRESULT Init(void);
	HRESULT Init(const char* pFilePath);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	CPolygon3D* m_apWall[NUM_FIELDWALL];	// 壁
	CPolygonField* m_pField;	// 地面
	float m_fWidth;		// 幅
	float m_fHeight;	// 高さ
	float m_fDepth;		// 奥行き
};
#endif