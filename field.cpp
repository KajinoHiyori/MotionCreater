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
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================
#define FIELD_WIDTH		(1000.0f)	// フィールド幅
#define FIELD_HEIGHT	(500.0f)	// フィールド高さ
#define FIELD_DEPTH		(1000.0f)	// フィールド奥行き
#define FIELD_TEXSIZE	(20.0f)		// フィールドのテクスチャサイズ
#define FIELDSET		("FIELDSET")		// FIELDSET
#define END_FIELDSET	("END_FIELDSET")	// END_FIELDSET
#define WIDTH			("WIDTH")			// WIDTH
#define DEPTH			("DEPTH")			// DEPTH
#define HEIGHT			("HEIGHT")			// HEIGHT
#define GROUNDSET		("GROUNDSET")		// GROUNDSET
#define END_GROUNDSET	("END_GROUNDSET")	// END_GROUNDSET
#define WALLSET			("WALLSET")			// WALLSET
#define END_WALLSET		("END_WALLSET")		// END_WALLSET
#define TEXTURE			("TEXTURE")			// TEXTURE
#define FIELD_TEXTURE	("data\\TEXTURE\\field.jpg")	// テクスチャ情報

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
// Field生成処理
//=============================
CField* CField::Create(const char* pFilePath)
{
	CField* pField = NULL;	// オブジェクトへのポインタを用意
	if (pField == NULL)
	{ // NULLが設定できている場合
		pField = new CField;
		if (pField != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			if (FAILED(pField->Init(pFilePath))) return NULL;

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
HRESULT CField::Init(void)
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
// 初期化処理
//=============================
HRESULT CField::Init(const char* pFilePath)
{
	FILE* pFile = fopen(pFilePath, "r");
	if (pFile == NULL) return E_FAIL;

	// 外部ファイル読み取り処理を生成
	CLoadScripts* pLoadScripts = new CLoadScripts();
	CTexture* pTexture = CManager::GetTexture();

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], FIELDSET) != NULL)
		{ // FIELDSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], WIDTH) != NULL)
				{ // WIDTHを読み込んだ
					m_fWidth = pLoadScripts->LoadFloat(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], DEPTH) != NULL)
				{ // DEPTHを読み込んだ
					m_fDepth = pLoadScripts->LoadFloat(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], HEIGHT) != NULL)
				{ // HEIGHTを読み込んだ
					m_fHeight = pLoadScripts->LoadFloat(&aStringCopy[0]);
				}

				// 地面情報の設定
				if (strstr(&aStringCopy[0], GROUNDSET) != NULL)
				{ // GROUNDSETを読み込んだ
					char* pTextureGround = NULL;	// テクスチャ名
					float fTexWGround = 1.0f;		// テクスチャ読み込み幅
					float fTexHGround = 1.0f;		// テクスチャ読み込み幅
					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
						pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], TEXTURE) != NULL)
						{ // TEXTUREを読み込んだ
							pLoadScripts->LoadFileName(&aStringCopy[0]);	// 有効文字抜き取り
							pTextureGround = new char[sizeof(aStringCopy) + 1];
							strcpy(pTextureGround, &aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], WIDTH) != NULL)
						{ // WIDTHを読み込んだ
							fTexWGround = pLoadScripts->LoadFloat(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], DEPTH) != NULL)
						{ // DEPTHを読み込んだ
							fTexHGround = pLoadScripts->LoadFloat(&aStringCopy[0]);
						}
						
						if (strstr(&aStringCopy[0], END_GROUNDSET) != NULL)
						{ // END_GROUNDSETを読み込んだ
							// 地面のポリゴンを生成
							m_pField = CPolygonField::Create(INIT_D3DVEC3, INIT_D3DVEC3, COLOR_WHITE, m_fWidth, m_fDepth);
							m_pField->SetTextureIdx(pTexture->Register(pTextureGround));
							m_pField->SetTexMaxX(fTexWGround);
							m_pField->SetTexMaxY(fTexHGround);

							// ポインタの破棄
							SAFE_DELETE_PLURAL(pTextureGround);
							break;
						}
					}
				}

				// 壁情報の設定
				if (strstr(&aStringCopy[0], WALLSET) != NULL)
				{ // WALLSETを読み込んだ
					char* pTextureWall = NULL;	// テクスチャ名
					float fTexWGround = 1.0f;		// テクスチャ読み込み幅
					float fTexHGround = 1.0f;		// テクスチャ読み込み幅
					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
						pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], TEXTURE) != NULL)
						{ // TEXTUREを読み込んだ
							pLoadScripts->LoadFileName(&aStringCopy[0]);	// 有効文字抜き取り
							pTextureWall = new char[sizeof(aStringCopy) + 1];
							strcpy(pTextureWall, &aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], WIDTH) != NULL)
						{ // WIDTHを読み込んだ
							fTexWGround = pLoadScripts->LoadFloat(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], DEPTH) != NULL)
						{ // DEPTHを読み込んだ
							fTexHGround = pLoadScripts->LoadFloat(&aStringCopy[0]);
						}

						if (strstr(&aStringCopy[0], END_WALLSET) != NULL)
						{ // END_WALLSETを読み込んだ
							// 壁のポリゴンを生成
							m_apWall[0] = CPolygon3D::Create(D3DXVECTOR3(0.0f, 0.0f, m_fDepth), INIT_D3DVEC3, COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
							m_apWall[1] = CPolygon3D::Create(D3DXVECTOR3(0.0f, 0.0f, -m_fDepth), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
							m_apWall[2] = CPolygon3D::Create(D3DXVECTOR3(m_fWidth, 0.0f, 0.0f), D3DXVECTOR3(0.0f, HALF_D3DXPI, 0.0f), COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
							m_apWall[3] = CPolygon3D::Create(D3DXVECTOR3(-m_fWidth, 0.0f, 0.0f), D3DXVECTOR3(0.0f, -HALF_D3DXPI, 0.0f), COLOR_WHITE, m_fWidth, m_fHeight, CPolygon3D::CENTER_BUTTON);
							for (int nCntWall = 0; nCntWall < NUM_FIELDWALL; nCntWall++)
							{
								if (m_apWall[nCntWall] == NULL) continue;
								m_apWall[nCntWall]->SetTextureIdx(pTexture->Register(pTextureWall));
								m_apWall[nCntWall]->SetTexMaxX(fTexWGround);
								m_apWall[nCntWall]->SetTexMaxY(fTexHGround);
							}

							// ポインタの破棄
							SAFE_DELETE_PLURAL(pTextureWall);
							break;
						}
					}
				}

				if (strstr(&aStringCopy[0], END_FIELDSET) != NULL)
				{ // END_FIELDSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}


	} while (bLoadEnd == false);

	SAFE_DELETE_SINGULAR(pLoadScripts);
	// ファイルを閉じる
	fclose(pFile);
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
		SAFE_DRAW(m_pField);
	}
	for (int nCntWall = 0; nCntWall < NUM_FIELDWALL; nCntWall++)
	{
		SAFE_DRAW(m_apWall[nCntWall]);
	}
}