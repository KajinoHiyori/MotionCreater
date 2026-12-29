//==========================================
// 
// ツール情報処理[toolmanager.h]
// Author : Kajino Hiyori
// 
//==========================================
#include "toolmanager.h"
#include "loadscripts.h"
#include "field.h"
#include "actor.h"

//=============================
// マクロ定義
//=============================
#define TOOLSET			("TOOLSET")			// TOOLSET
#define END_TOOLSET		("END_TOOLSET")		// END_TOOLSET
#define FIELDINFO		("FIELDINFO")		// FIELDINFO
#define ACTORINFO		("ACTORINFO")		// ACTORINFO
#define DELTASET		("DELTASET")		// DELTASET
#define END_DELTASET	("END_DELTASET")	// END_DELTASET
#define DELTAPOS		("DELTAPOS")		// DELTAPOS
#define DELTAROT		("DELTAROT")		// DELTAROT
#define DELTASCL		("DELTASCL")		// DELTASCL

//=============================
// 静的メンバ変数
//=============================


//=============================
// コンストラクタ
//=============================
CToolManager::CToolManager()
{
	m_pField = NULL;	// フィールド情報
	m_pActor = NULL;	// アクタ情報
}

//=============================
// デストラクタ
//=============================
CToolManager::~CToolManager()
{

}

//=============================
// 初期化処理
//=============================
HRESULT CToolManager::Init(const char* pFileName)
{
	FILE* pFile = fopen(pFileName, "r");
	if (pFile == NULL) return E_FAIL;
	CLoadScripts* pLoadScripts = new CLoadScripts();
	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	float fDeltaPos = 0.0f;
	float fDeltaRot = 0.0f;
	float fDeltaScl = 0.0f;

	// 各要素のNULLチェック
	if (m_pField != NULL || m_pActor != NULL) return E_FAIL;

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], TOOLSET) != NULL)
		{ // TOOLSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], FIELDINFO) != NULL)
				{ // FIELDINFOを読み込んだ
					pLoadScripts->LoadFileName(&aStringCopy[0]); 
					m_pField = CField::Create(&aStringCopy[0]);
					if (m_pField == NULL)
					{
						SAFE_DELETE_SINGULAR(pLoadScripts);
						return E_FAIL;
					}
				}

				if (strstr(&aStringCopy[0], ACTORINFO) != NULL)
				{ // ACTORINFOを読み込んだ
					pLoadScripts->LoadFileName(&aStringCopy[0]);
					m_pActor = CActor::Create(&aStringCopy[0]);
					if (m_pField == NULL)
					{
						SAFE_DELETE_SINGULAR(pLoadScripts);
						return E_FAIL;
					}
				}

				if (strstr(&aStringCopy[0], DELTASET) != NULL)
				{ // DELTASETを読み込んだ
					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
						pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], DELTAPOS) != NULL)
						{ // DELTAPOSを読み込んだ
							fDeltaPos = pLoadScripts->LoadFloat(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], DELTAROT) != NULL)
						{ // DELTAROTを読み込んだ
							fDeltaRot = pLoadScripts->LoadFloat(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], DELTASCL) != NULL)
						{ // DELTASCLを読み込んだ
							fDeltaScl = pLoadScripts->LoadFloat(&aStringCopy[0]);
						}
						
						if (strstr(&aStringCopy[0], END_DELTASET) != NULL)
						{ // END_DELTASETを読み込んだ
							break;
						}
					}
				}

				if (strstr(&aStringCopy[0], END_TOOLSET) != NULL)
				{ // END_TOOLSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}


	} while (bLoadEnd == false);

	if (m_pField == NULL || m_pActor == NULL) return E_FAIL;

	// delta値を設定
	m_pActor->SetDelta(fDeltaPos, fDeltaRot, fDeltaScl);
	
	SAFE_DELETE_SINGULAR(pLoadScripts);
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CToolManager::Uninit(void)
{

}

//=============================
// 更新処理
//=============================
void CToolManager::Update(void)
{

}

//=============================
// 描画処理
//=============================
void CToolManager::Draw(void)
{

}