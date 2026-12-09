//========================================================
// 
// オブジェクトX処理[modelX.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _MODELX_H_
#define	_MODELX_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// マクロ定義
//=============================
#define MAX_MAT	(16)	// マテリアルの最大数

//=============================
// オブジェクトXクラス
//=============================
class CModelX
{
public:
	// モデルの色状態
	typedef enum
	{
		COLORTYPE_DEFAULT = 0,	// デフォルトの色を使用
		COLORTYPE_CHANGE,		// 色が変更されている
		COLORTYPE_ALPHA,		// アルファ値のみ変更
		COLORTYPE_MAX
	}COLORTYPE;

	CModelX();
	~CModelX();
	static CModelX* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, const char* pFileName, bool bScale = false, D3DXVECTOR3 scl = D3DXVECTOR3(1.0f, 1.0f, 1.0f));
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, const char* pFileName, bool bScale = false, D3DXVECTOR3 scl = D3DXVECTOR3(1.0f, 1.0f, 1.0f));
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void Draw(D3DXMATRIX mtx);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	void SetRotation(D3DXVECTOR3 rot) { m_rot = rot; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	D3DXVECTOR3 GetVtxMin(void) { return m_vtxMin; }
	D3DXVECTOR3 GetVtxMax(void) { return m_vtxMax; }
	void SetScale(D3DXVECTOR3 scl) { m_scl = scl; m_bScale = true; }
	D3DXVECTOR3 GetScale(void) { return m_scl; }
	bool GetEnableScale(void) { return m_bScale; }
	D3DXMATRIX GetMtxWorld(void) { return m_mtxWorld; }
	static int GetNumAll(void) { return m_nNumAll; }
	void SetColor(COLORTYPE colType, D3DXCOLOR col = COLOR_WHITE) { m_colType = colType; m_col = col; }
	D3DXCOLOR GetColor(void) { return m_col; }

private:
	static int m_nNumAll;	// 総数
	int m_nIdx;	// Xファイルインデックス
	COLORTYPE m_colType;	// モデルの色状態
	D3DXMATRIX	m_mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3	m_pos;		// モデルの位置
	D3DXVECTOR3	m_rot;		// モデルの向き
	D3DXCOLOR m_col;		// モデルの色
	D3DXVECTOR3	m_vtxMin;	// モデルの大きさ(最小)
	D3DXVECTOR3	m_vtxMax;	// モデルの大きさ(最大)
	bool m_bScale;	// スケール変更を行うかを管理
	D3DXVECTOR3 m_scl;	// 拡大率
};

#endif