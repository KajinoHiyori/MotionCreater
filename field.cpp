//========================================================
// 
// Field処理[field.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "field.h"
#include "color.h"
#include "debugproc.h"
#include "manager.h"
#include "texture.h"
#include "polygon3D.h"
#include "polygonField.h"

//=============================
// マクロ定義
//=============================
#define FIELD_TEXTURE	("data\\TEXTURE\\field.jpg")	// テクスチャ情報
#define FIELD_WIDTH		(1000.0f)	// フィールド幅
#define FIELD_HEIGHT	(500.0f)	// フィールド高さ
#define FIELD_DEPTH		(1000.0f)	// フィールド奥行き
#define FIELD_TEXSIZE	(20.0f)		// フィールドのテクスチャサイズ

//=============================
// コンストラクタ
//=============================
CField::CField(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	for (int nCntWall = 0; nCntWall < NUM_FIELDWALL; nCntWall++)
	{
		m_apWall[nCntWall] = NULL;
	}
	m_pField = NULL;	// 地面
	m_fWidth = 0.0f;	// 幅
	m_fHeight = 0.0f;	// 高さ
	m_fDepth = 0.0f;	// 奥行き
}

//=============================
// デストラクタ
//=============================
CField::~CField()
{

}

//=============================
// Field生成処理
//=============================
CField* CField::Create(void)
{
	CField* pField = NULL;	// オブジェクトへのポインタを用意
	if (pField == NULL)
	{ // NULLが設定できている場合
		pField = new CField;
		if (pField != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pField->Init();

			// 種類設定
			pField->SetType(TYPE_ACTOR);

			return pField;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CField::Init()
{
	CTexture* pTexture = CManager::GetTexture();
	int nTexture = pTexture->Register(FIELD_TEXTURE);
	m_fWidth = FIELD_WIDTH;	// 幅
	m_fHeight = FIELD_HEIGHT;	// 高さ
	m_fDepth = FIELD_DEPTH;	// 奥行き
	// ポリゴン生成
	m_pField = CPolygonField::Create(INIT_D3DVEC3, INIT_D3DVEC3, COLOR_WHITE, m_fWidth, m_fDepth);
	m_pField->SetTextureIdx(nTexture);
	m_pField->SetTexMaxX(FIELD_TEXSIZE);
	m_pField->SetTexMaxY(FIELD_TEXSIZE);
	m_apWall[0] = CPolygon3D::Create(D3DXVECTOR3(0.0f, 0.0f, m_fDepth), INIT_D3DVEC3, COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
	m_apWall[1] = CPolygon3D::Create(D3DXVECTOR3(0.0f, 0.0f, -m_fDepth), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
	m_apWall[2] = CPolygon3D::Create(D3DXVECTOR3(m_fWidth, 0.0f, 0.0f),  D3DXVECTOR3(0.0f, HALF_D3DXPI, 0.0f), COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
	m_apWall[3] = CPolygon3D::Create(D3DXVECTOR3(-m_fWidth, 0.0f, 0.0f),  D3DXVECTOR3(0.0f, -HALF_D3DXPI, 0.0f), COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
	for (int nCntWall = 0; nCntWall < NUM_FIELDWALL; nCntWall++)
	{
		if (m_apWall[nCntWall] == NULL) continue;
		m_apWall[nCntWall]->SetTextureIdx(nTexture);
		m_apWall[nCntWall]->SetTexMaxX(FIELD_TEXSIZE);
		m_apWall[nCntWall]->SetTexMaxY(FIELD_TEXSIZE * 0.25f);
	}
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CField::Uninit(void)
{
	// ポリゴン破棄
	for (int nCntWall = 0; nCntWall < NUM_FIELDWALL; nCntWall++)
	{
		SAFE_UNINIT(m_apWall[nCntWall]);
	}
	SAFE_UNINIT(m_pField);
}

//=============================
// 更新処理
//=============================
void CField::Update(void)
{
}

//=============================
// 描画処理
//=============================
void CField::Draw(void)
{
	if (m_pField != NULL)
	{
		m_pField->Draw();
	}
	for (int nCntWall = 0; nCntWall < NUM_FIELDWALL; nCntWall++)
	{
		if (m_apWall[nCntWall] == NULL) continue;
		m_apWall[nCntWall]->Draw();
	}
}