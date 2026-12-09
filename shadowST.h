//==========================================
// 
// ステンシルシャドウ処理[shadowST.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _SHADOWST_H_
#define _SHADOWST_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPolygon2D;	// ポリゴン2Dクラス

//=============================
// ステンシルシャドウクラス
//=============================
class CShadowST : public CObjectX
{
public:
	// 影の種類
	typedef enum
	{
		TYPE_CYLINDER = 0,	// 円柱
		TYPE_BOX,			// 箱
		TYPE_MAX
	}TYPE;
	CShadowST(CObject::PRIORITY priority = CObject::PRIORITY_STENCIL);
	~CShadowST();
	static CShadowST* Create(D3DXVECTOR3 pos, float fRadius, D3DXVECTOR3 scale, TYPE type);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, float fRadius, D3DXVECTOR3 scale, TYPE type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	void SetScale(void) { CObjectX::SetScale(D3DXVECTOR3(m_fRadius, m_fHeight, m_fRadius)); }
	void SetScale(D3DXVECTOR3 scale) { CObjectX::SetScale(scale); }
	static void UninitPolygon(void);
	static void DrawStencil(void);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	TYPE m_type;		// 種類
	float m_fRadius;	// 半径[拡大率]
	float m_fHeight;	// 高さ[拡大率]
	static CPolygon2D* m_pShadow;	// 画面全体に貼るポリゴン情報
	static int m_nNumAll;	// 総数
	static const char* m_apModelName[TYPE_MAX];	// モデル名
};

#endif