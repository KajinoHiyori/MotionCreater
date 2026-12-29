//========================================================
// 
// Actor処理[actor.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "actor.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "model.h"
#include "shadowST.h"
#include "fileX.h"

//=============================
// マクロ定義
//=============================
#define SPEED			(2.0f)	// デフォルトの速度
#define RADIUS			(15.0f)	// 半径
#define GUIDE_SCALE		(0.5f)	// 操作ガイド拡大率
#define OPERATE_VEC3	(D3DXVECTOR3(GUIDE_SCALE, GUIDE_SCALE, GUIDE_SCALE))	// 操作ガイド拡大率[Vecto3型]
#define SHADOW_RADIUS	(2.0f)	// 影の拡大率
#define SHADOW_POS		(D3DXVECTOR3(m_pos.x, m_pos.y + 1.0f, m_pos.z))	// 影の位置
// 値の操作値=============================

//=============================
// 静的メンバ変数宣言
//=============================
const char* CActor::m_apModelName[OPERATE_MAX]
{
	"data\\MODEL\\operate\\position.x",	// POSのモデルパス
	"data\\MODEL\\operate\\rotation.x",	// ROTのモデルパス
	"data\\MODEL\\operate\\scale.x",	// SCLのモデルパス
};

//=============================
// コンストラクタ
//=============================
CActor::CActor(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_mode = MODE_OFFSET;				// モード管理
	m_pos = INIT_D3DVEC3;			// 位置
	m_posOld = INIT_D3DVEC3;		// 1フレーム前の位置
	m_move = INIT_D3DVEC3;			// 移動量
	m_rot = INIT_D3DVEC3;			// 向き
	m_rotDest = INIT_D3DVEC3;		// 目的の向き
	m_nNumModel = 0;			// モデル総数
	m_ppModel = NULL;			// モデルのポインタ
	m_ppFileName = NULL;		// ファイル名
	m_pMotion = NULL;			// モーション情報
	m_pShadowST = NULL;		// 影情報
	m_fSpeed = 0.0f;				// 移動速度
	m_bJump = false;				// ジャンプ
	m_pOperate = NULL;			// 操作ガイド
	m_operate = OPERATE_POS;			// 操作タイプ
	m_fDeltaPos = 0.0f;			// 位置変更値
	m_fDeltaRot = 0.0f;			// 角度変更値
	m_fDeltaScl = 0.0f;			// 拡大率変更値
	//オフセット設定用メンバ変数==========================
	m_nOffsetIdx = 0;	// 現在操作中のモデルインデックス
	for (int nCntOperate = 0; nCntOperate < OPERATE_MAX; nCntOperate++)
	{ // 操作モデルのインデックス格納
		m_aOperateIdx[nCntOperate] = 0;
	}
}

//=============================
// デストラクタ
//=============================
CActor::~CActor()
{

}

//=============================
// Actor生成処理
//=============================
CActor* CActor::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	CActor* pActor = NULL;	// オブジェクトへのポインタを用意
	if (pActor == NULL)
	{ // NULLが設定できている場合
		pActor = new CActor;
		if (pActor != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pActor->Init(pos, rot);

			// 種類設定
			pActor->SetType(TYPE_ACTOR);

			return pActor;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// Actor生成処理
//=============================
CActor* CActor::Create(const char* pFileName)
{
	CActor* pActor = NULL;	// オブジェクトへのポインタを用意
	if (pActor == NULL)
	{ // NULLが設定できている場合
		pActor = new CActor;
		if (pActor != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pActor->Init(pFileName);

			// 種類設定
			pActor->SetType(TYPE_ACTOR);

			return pActor;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CActor::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	// 初期化
	m_pos = pos;
	m_posOld = pos;
	m_fSpeed = SPEED;
	m_move = INIT_D3DVEC3;
	m_rot = rot;
	m_rotDest = rot;
	m_operate = OPERATE_POS;
	
	CFileX* pFileX = CManager::GetFileX();
	// モデルの情報を設定
	for (int nCnt = 0; nCnt < OPERATE_MAX; nCnt++)
	{
		m_aOperateIdx[nCnt] = pFileX->Register(m_apModelName[nCnt]);
	}

	// 操作タイプの生成
	m_pOperate = CModel::Create(INIT_D3DVEC3, INIT_D3DVEC3, m_aOperateIdx[m_operate]);
	m_pOperate->SetScale(OPERATE_VEC3);

	// ステンシルシャドウの生成
	if (m_pShadowST != NULL) return E_FAIL;
	m_pShadowST = CShadowST::Create(SHADOW_POS, SHADOW_RADIUS, INIT_SCALE, CShadowST::TYPE_CYLINDER);

	return S_OK;
}

//=============================
// 初期化処理
//=============================
HRESULT CActor::Init(const char* pFileName)
{
	// 初期化
	m_pos = INIT_D3DVEC3;
	m_posOld = m_pos;
	m_fSpeed = SPEED;
	m_move = INIT_D3DVEC3;
	m_rot = INIT_D3DVEC3;
	m_rotDest = m_rot;
	m_operate = OPERATE_POS;

	CFileX* pFileX = CManager::GetFileX();
	// モデルの情報を設定
	for (int nCnt = 0; nCnt < OPERATE_MAX; nCnt++)
	{
		m_aOperateIdx[nCnt] = pFileX->Register(m_apModelName[nCnt]);
	}

	// 操作タイプの生成
	m_pOperate = CModel::Create(INIT_D3DVEC3, INIT_D3DVEC3, m_aOperateIdx[m_operate]);
	m_pOperate->SetScale(OPERATE_VEC3);

	// ステンシルシャドウの生成
	if (m_pShadowST != NULL) return E_FAIL;
	m_pShadowST = CShadowST::Create(SHADOW_POS, SHADOW_RADIUS, INIT_SCALE, CShadowST::TYPE_CYLINDER);

	// 情報読み込み
	LoadActorSet(pFileName);
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CActor::Uninit(void)
{
	// モデルの終了処理
	if (m_ppModel != NULL)
	{
		for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
		{
			SAFE_UNINIT(m_ppModel[nCntModel]);
		}
	}
	SAFE_DELETE_PLURAL(m_ppModel);

	// 矢印の破棄
	SAFE_UNINIT(m_pOperate);

	// ファイル名の破棄
	if (m_ppFileName != NULL)
	{
		for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
		{
			SAFE_DELETE_PLURAL(m_ppFileName[nCntModel]);
		}
	}
	SAFE_DELETE_PLURAL(m_ppFileName);

	// モーションの破棄
	SAFE_DELETE_SINGULAR(m_pMotion);
		
	// 影の破棄
	m_pShadowST = NULL;
}

//=============================
// 更新処理
//=============================
void CActor::Update(void)
{
	// モード管理
	ModeManager();

	// 操作モデルの変更
	ChangeModel();

	// 操作タイプの変更
	ChangeOperate();

	// モードごとの更新処理
	ModeUpdate();

	// 影の位置更新
	if (m_pShadowST == NULL)return;
	m_pShadowST->SetPosition(SHADOW_POS);
}

//=============================
// 描画処理
//=============================
void CActor::Draw(void)
{
	if (m_ppModel == NULL)return;

	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DXMATRIX mtxGauge;	// ゲージ用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// モデルごとに描画
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		// 使用されていた場合、モデルを描画
		SAFE_DRAW(m_ppModel[nCntModel]);
	}

	SAFE_DRAW(m_pOperate);
}


//=============================
// delta値指定
//=============================
void CActor::SetDelta(float fPos, float fRot, float fScl)
{
	m_fDeltaPos = fPos; 
	m_fDeltaRot = fRot; 
	m_fDeltaScl = fScl; 
}


//=============================
// Actorの情報設定処理
//=============================
bool CActor::LoadActorSet(const char* pFilePath)
{
	FILE* pFile = fopen(pFilePath, "r");
	if (pFile == NULL)
	{
		SetMessageBox("ERROR\nUnable to open this file");
		return false;
	}

	// 外部ファイル読み取り処理を生成
	CLoadScripts* pLoadScripts = new CLoadScripts();

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	int nCntModel = 0;	// モデルの読み込み数を格納

	// モデルファイル名取得
	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], NUM_MODEL) != NULL)
		{ // NUM_MODELを読み込んだ
			m_nNumModel = pLoadScripts->LoadInt(&aStringCopy[0]);
			m_ppFileName = new char* [m_nNumModel];
			m_ppModel = new CModel* [m_nNumModel];
		}

		if (strstr(&aStringCopy[0], MODEL_FILENAME) != NULL)
		{ // MODEL_FILENAMEを読み込んだ
			pLoadScripts->LoadFileName(&aStringCopy[0]);
			m_ppFileName[nCntModel] = new char[sizeof(aStringCopy) + 1];
			strcpy(m_ppFileName[nCntModel], &aStringCopy[0]);

			nCntModel++;
			if (nCntModel == m_nNumModel)
			{
				bLoadEnd = true;
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// 外部ファイル読み取り処理を破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	// Actorのオフセット設定処理
	SetActorOffset(pFilePath);

	return true;
}

//=============================
// モード管理処理
//=============================
void CActor::ModeManager(void)
{
	CInputKeyboard* pKeyboard =  CManager::GetInputKeyboard();
	if (pKeyboard->GetTrigger(DIK_F1) == true)
	{
		m_mode = MODE_OFFSET;
	}
}

//=============================
// モード更新処理
//=============================
void CActor::ModeUpdate(void)
{
	switch (m_mode)
	{
	case MODE_OFFSET:	// オフセット設定
		// オフセット更新処理
		OffsetUpdate();
		break;
	}
}

//=============================
// 選択されているモデルの変更
//=============================
void CActor::ChangeModel(void)
{
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	bool bChange = false;
	if (pKeyboard->GetTrigger(DIK_DOWNARROW) == true)
	{
		m_nOffsetIdx++;
		bChange = true;
		if (m_nOffsetIdx >= m_nNumModel)
		{
			m_nOffsetIdx = 0;
		}
	}
	else if (pKeyboard->GetTrigger(DIK_UPARROW) == true)
	{
		m_nOffsetIdx--;
		bChange = true;
		if (m_nOffsetIdx <= 0)
		{
			m_nOffsetIdx = m_nNumModel - 1;
		}
	}
	if (bChange == false) return;

	m_pOperate->SetParent(m_ppModel[m_nOffsetIdx]);

}

//=============================
// 選択されている操作タイプの変更
//=============================
void CActor::ChangeOperate(void)
{
	if (m_pOperate == NULL) return;
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	if (pKeyboard->GetTrigger(DIK_1) == true)
	{
		m_operate = OPERATE_POS;
	}
	if (pKeyboard->GetTrigger(DIK_2) == true)
	{
		m_operate = OPERATE_ROT;
	}
	if (pKeyboard->GetTrigger(DIK_3) == true)
	{
		m_operate = OPERATE_SCL;
	}

	m_pOperate->SetModelIdx(m_aOperateIdx[m_operate]);

}

//=============================
// オフセット更新処理
//=============================
void CActor::OffsetUpdate(void)
{
	switch (m_operate)
	{
	case OPERATE_POS:
		PosOffsetUpdate();
		break;

	case OPERATE_ROT:
		RotOffsetUpdate();
		break;

	case OPERATE_SCL:
		SclOffsetUpdate();
		break;
	}

	//デバッグ表示設定
	DrawDebugOffset();
}

//=============================
// オフセット更新処理
//=============================
void CActor::PosOffsetUpdate(void)
{

}

//=============================
// オフセット更新処理
//=============================
void CActor::RotOffsetUpdate(void)
{
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	D3DXVECTOR3 posOffset = m_ppModel[m_nOffsetIdx]->GetPosition();
	D3DXVECTOR3 rotOffset = m_ppModel[m_nOffsetIdx]->GetRotation();
	// fRotX
	if (pKeyboard->GetPress(DIK_T) == true)
	{
		rotOffset.x += m_fDeltaRot;
	}
	else if (pKeyboard->GetPress(DIK_G) == true)
	{
		rotOffset.x -= m_fDeltaRot;
	}
	else if (pKeyboard->GetPress(DIK_B) == true)
	{
		rotOffset.x = 0.0f;
	}
	
	// fRotY
	if (pKeyboard->GetPress(DIK_Y) == true)
	{
		rotOffset.y += m_fDeltaRot;
	}
	else if (pKeyboard->GetPress(DIK_H) == true)
	{
		rotOffset.y -= m_fDeltaRot;
	}
	else if (pKeyboard->GetPress(DIK_N) == true)
	{
		rotOffset.y = 0.0f;
	}

	// fRotZ
	if (pKeyboard->GetPress(DIK_U) == true)
	{
		rotOffset.z += m_fDeltaRot;
	}
	else if (pKeyboard->GetPress(DIK_J) == true)
	{
		rotOffset.z -= m_fDeltaRot;
	}
	else if (pKeyboard->GetPress(DIK_M) == true)
	{
		rotOffset.z = 0.0f;
	}

	rotOffset.x = CMath::AngleNormalize(rotOffset.x);
	rotOffset.y = CMath::AngleNormalize(rotOffset.y);
	rotOffset.z = CMath::AngleNormalize(rotOffset.z);
	m_ppModel[m_nOffsetIdx]->SetRotation(rotOffset);
	m_ppModel[m_nOffsetIdx]->SetRotOffset(rotOffset);
}

//=============================
// オフセット更新処理
//=============================
void CActor::SclOffsetUpdate(void)
{

}

//=============================
// デバッグ設定
//=============================
void CActor::DrawDebugOffset(void)
{
	CDebugProc* pDebug = CManager::GetDebugProc();
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		D3DXVECTOR3 vec3 = INIT_D3DVEC3;

		switch (m_operate)
		{
		case OPERATE_POS:
			vec3 = m_ppModel[nCntModel]->GetPosition();
			if (nCntModel == m_nOffsetIdx)
			{
				pDebug->Print("◆[%2d]PosOffset", nCntModel);
			}
			else
			{
				pDebug->Print("  [%2d]PosOffset", nCntModel);
			}
			break;

		case OPERATE_ROT:
			vec3 = m_ppModel[nCntModel]->GetRotation();
			if (nCntModel == m_nOffsetIdx)
			{
				pDebug->Print("◆[%2d]RotOffset", nCntModel);
			}
			else
			{
				pDebug->Print("  [%2d]RotOffset", nCntModel);
			}
			break;

		case OPERATE_SCL:
			vec3 = m_ppModel[nCntModel]->GetScale();
			if (nCntModel == m_nOffsetIdx)
			{
				pDebug->Print("◆[%2d]SclOffset", nCntModel);
			}
			else
			{
				pDebug->Print("  [%2d]SclOffset", nCntModel);
			}
			break;
		}
		pDebug->Print(" (%.3f, %.3f, %.3f)\n", vec3.x, vec3.y, vec3.z);
	}
}

//=============================
// Actorのオフセット設定処理
//=============================
bool CActor::SetActorOffset(const char* pFilePath)
{
	FILE* pFile = fopen(pFilePath, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return false;
	}

	// 外部ファイル読み取り処理を生成
	CLoadScripts* pLoadScripts = new CLoadScripts();

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	int nIdx = 0;
	int* pParentIdx = new int[m_nNumModel];	// 親を指定
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		pParentIdx[nCntModel] = -1;
	}

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], CHARACTERSET) != NULL)
		{ // CHARACTERSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUM_PARTS) != NULL)
				{ // NUM_PARTSを読み込んだ
					int nNumParts = pLoadScripts->LoadInt(&aStringCopy[0]);
					if (m_nNumModel != nNumParts)
					{ // モデル数とパーツ数が合わない場合早期リターン
						// ファイルを閉じる
						fclose(pFile);
						// 外部ファイル読み取り処理を破棄
						SAFE_DELETE_SINGULAR(pLoadScripts);
						SAFE_DELETE_PLURAL(pParentIdx);
						return false;
					}
				}

				if (strstr(&aStringCopy[0], PARTSSET) != NULL)
				{ // PARTSSETを読み込んだ
					int nParent = -1;
					D3DXVECTOR3 pos = INIT_D3DVEC3;
					D3DXVECTOR3 rot = INIT_D3DVEC3;

					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
						pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], INDEX) != NULL)
						{ // INDEXを読み込んだ
							nIdx = pLoadScripts->LoadInt(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], PARENT) != NULL)
						{ // PARENTを読み込んだ
							pParentIdx[nIdx] = pLoadScripts->LoadInt(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], POS) != NULL)
						{ // POSを読み込んだ
							pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], ROT) != NULL)
						{ // ROTを読み込んだ
							rot = pLoadScripts->LoadVector3(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], END_PARTSSET) != NULL)
						{ // END_PARTSSETを読み込んだ
							m_ppModel[nIdx] = CModel::Create(pos, rot, m_ppFileName[nIdx]);
							break;
						}
					}
				}

				if (strstr(&aStringCopy[0], END_CHARACTERSET) != NULL)
				{ // END_CHARACTERSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// 外部ファイル読み取り処理を破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	// モデルの親を指定
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		if (pParentIdx[nCntModel] == -1)
		{
			m_ppModel[nCntModel]->SetParent(NULL);
			continue;
		}
		m_ppModel[nCntModel]->SetParent(m_ppModel[pParentIdx[nCntModel]]);
	}

	SAFE_DELETE_PLURAL(pParentIdx);

	// 矢印の親を設定
	m_pOperate->SetParent(m_ppModel[m_nOffsetIdx]);

	return true;
}

#if 0
//=============================
// 情報読み取り処理
//=============================
HRESULT CActor::LoadScripts(void)
{
	// キャラクター情報読み取り
	if (LoadCharactor() == false)
	{
		return E_FAIL;
	}

	return S_OK;
}

//=============================
// キャラクター情報読み取り処理
//=============================
bool CActor::LoadCharactor(void)
{
	// モデル名取得
	if (LoadModelFile() == false) return false;

	// 設定
	if (LoadModelSetting() == false) return false;

	// モーション設定
	if (LoadMotion() == false) return false;

	return true;
}

//=============================
// モデル名取得
//=============================
bool CActor::LoadModelFile(void)
{
	FILE* pFile = fopen(SETTING_PATH, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return false;
	}

	// 外部ファイル読み取り処理を生成
	CLoadScripts* pLoadScripts = new CLoadScripts();

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	int nCntModel = 0;	// モデルの読み込み数を格納

	// モデルファイル名取得
	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], NUM_MODEL) != NULL)
		{ // NUM_MODELを読み込んだ
			m_nNumModel = pLoadScripts->LoadInt(&aStringCopy[0]);
			if (m_nNumModel != MODEL_MAX)
			{
				// ファイルを閉じる
				fclose(pFile);	
				// 外部ファイル読み取り処理を破棄
				SAFE_DELETE_SINGULAR(pLoadScripts); 
				return false;	// スクリプトと内部指定値が異なる場合早期リターン
			}
		}

		if (strstr(&aStringCopy[0], MODEL_FILENAME) != NULL)
		{ // MODEL_FILENAMEを読み込んだ
			pLoadScripts->LoadFileName(&aStringCopy[0]);
			memcpy(&m_aFileName[nCntModel][0], &aStringCopy[0], sizeof aStringCopy);
			nCntModel++;
			if (nCntModel == m_nNumModel)
			{
				bLoadEnd = true;
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// 外部ファイル読み取り処理を破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	return true;
}

//=============================
// モデル設置情報
//=============================
bool CActor::LoadModelSetting(void)
{
	FILE* pFile = fopen(SETTING_PATH, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return false;
	}

	// 外部ファイル読み取り処理を生成
	CLoadScripts* pLoadScripts = new CLoadScripts();

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	int nIdx = 0;
	int aParentIdx[MODEL_MAX] = {};	// 親を指定

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], CHARACTERSET) != NULL)
		{ // CHARACTERSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUM_PARTS) != NULL)
				{ // NUM_PARTSを読み込んだ
					int nNumParts = pLoadScripts->LoadInt(&aStringCopy[0]);
					if (m_nNumModel != nNumParts)
					{ // モデル数とパーツ数が合わない場合早期リターン
						// ファイルを閉じる
						fclose(pFile);
						// 外部ファイル読み取り処理を破棄
						SAFE_DELETE_SINGULAR(pLoadScripts);
						return false;
					}
				}

				if (strstr(&aStringCopy[0], PARTSSET) != NULL)
				{ // PARTSSETを読み込んだ
					int nParent = -1;
					D3DXVECTOR3 pos = INIT_D3DVEC3;
					D3DXVECTOR3 rot = INIT_D3DVEC3;
					
					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
						pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], INDEX) != NULL)
						{ // INDEXを読み込んだ
							nIdx = pLoadScripts->LoadInt(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], PARENT) != NULL)
						{ // PARENTを読み込んだ
							aParentIdx[nIdx] = pLoadScripts->LoadInt(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], POS) != NULL)
						{ // POSを読み込んだ
							pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], ROT) != NULL)
						{ // ROTを読み込んだ
							rot = pLoadScripts->LoadVector3(&aStringCopy[0]);
						}
						if (strstr(&aStringCopy[0], END_PARTSSET) != NULL)
						{ // END_PARTSSETを読み込んだ
							m_apModel[nIdx] = CModel::Create(pos, rot, &m_aFileName[nIdx][0]);
							break;
						}
					}
				}
				
				if (strstr(&aStringCopy[0], END_CHARACTERSET) != NULL)
				{ // END_CHARACTERSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// 外部ファイル読み取り処理を破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	// モデルの親を指定
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		if (aParentIdx[nCntModel] == -1)
		{
			m_apModel[nCntModel]->SetParent(NULL);
			continue;
		}
		m_apModel[nCntModel]->SetParent(m_apModel[aParentIdx[nCntModel]]);
	}

	return true;
}

//=============================
// モーション設置情報
//=============================
bool CActor::LoadMotion(void)
{
	// 下半身モーションを読み込み
	LoadMotion(NUM_DIVMOTION, MODEL_00LOWERBACK, UNDERMOTION_PATH, DIV_MOTION_UNDER, MOTIONUNDER_MAX);

	// 上半身モーションを読み込み
	LoadMotion(NUM_DIVMOTION, MODEL_07BODY, UPPERMOTION_PATH, DIV_MOTION_UPPER, MOTIONUPPER_MAX);

	return true;
}

//=============================
// モーション設置情報
//=============================
bool CActor::LoadMotion(int nNumModel, int nModelStart, const char* pFileName, DIV_MOTION div, int nNumMotion)
{
	FILE* pFile = fopen(pFileName, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return false;
	}

	// 外部ファイル読み取り処理を生成
	CLoadScripts* pLoadScripts = new CLoadScripts();

	m_apMotion[div] = new CMotion();

	// モーションにモデルの情報を設定
	m_apMotion[div]->SetModel(&m_apModel[nModelStart], nNumModel);

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	int nIdx = 0;
	int aParentIdx[MODEL_MAX] = {};	// 親を指定
	CMotion::INFO motionInfo[MOTIONTYPE_MAX] = {};	// モーション情報
	int nCntMotion = 0;
	int nCntKey = 0;
	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り
		if (strstr(&aStringCopy[0], MOTIONSET) != NULL)
		{ // MOTIONSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], END_MOTIONSET) != NULL)
				{ // END_MOTIONSETを読み込んだ
					m_apMotion[div]->SetInfo(motionInfo[nCntMotion]);
					nCntMotion++;
					if (nCntMotion == nNumMotion)
					{
						bLoadEnd = true;
					}
					break;
				}
				else if (strstr(&aStringCopy[0], LOOP) != NULL)
				{ // LOOPを読み込んだ
					int nLoop = pLoadScripts->LoadInt(&aStringCopy[0]);
					switch (nLoop)
					{
					case 0:	// ループなし
						motionInfo[nCntMotion].bLoop = false;
						break;

					case 1:	// ループあり
						motionInfo[nCntMotion].bLoop = true;
						break;
					}
				}
				else if (strstr(&aStringCopy[0], NUM_KEY) != NULL)
				{ // NUM_KEYを読み込んだ
					motionInfo[nCntMotion].nNumKey = pLoadScripts->LoadInt(&aStringCopy[0]);
					nCntKey = 0;
				}
				else if (strstr(&aStringCopy[0], KEYSET) != NULL)
				{ // KEYSETを読み込んだ
					int nCntModel = 0;
					while (1)
					{
						// 文字列のクリア
						memset(&aString[0], 0, sizeof aString);
						memset(&aStringCopy[0], 0, sizeof aStringCopy);

						// 読み込んだ行の文字列判定
						fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
						pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

						if (strstr(&aStringCopy[0], END_KEYSET) != NULL)
						{ // END_KEYSETを読み込んだ
							nCntKey++;	// キー数の加算
							break;
						}
						else if (strstr(&aStringCopy[0], FRAME) != NULL)
						{ // FRAMEを読み込んだ
							motionInfo[nCntMotion].aKeyInfo[nCntKey].nFrame = pLoadScripts->LoadInt(&aStringCopy[0]);
						}
						else if (strstr(&aStringCopy[0], KEY) != NULL)
						{ // KEYを読み込んだ
							while (1)
							{
								// 文字列のクリア
								memset(&aString[0], 0, sizeof aString);
								memset(&aStringCopy[0], 0, sizeof aStringCopy);

								// 読み込んだ行の文字列判定
								fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
								pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

								if (strstr(&aStringCopy[0], END_KEY) != NULL)
								{ // END_KEYを読み込んだ
									nCntModel++;
									break;
								}
								else if (strstr(&aStringCopy[0], POS) != NULL)
								{ // POSを読み込んだ
									D3DXVECTOR3 pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
									motionInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fPosX = pos.x;
									motionInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fPosY = pos.y;
									motionInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fPosZ = pos.z;
								}
								else if (strstr(&aStringCopy[0], ROT) != NULL)
								{ // ROTを読み込んだ
									D3DXVECTOR3 rot = pLoadScripts->LoadVector3(&aStringCopy[0]);
									motionInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fRotX = rot.x;
									motionInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fRotY = rot.y;
									motionInfo[nCntMotion].aKeyInfo[nCntKey].aKey[nCntModel].fRotZ = rot.z;
								}
							}

						}
					}
				}

			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// 外部ファイル読み取り処理を破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	return true;
}

//=============================
// ブロック配置処理
//=============================
void CActor::SetBlock(void) 
{
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	if (pKeyboard->GetTrigger(DIK_Q) == true)
	{ // ブロック0を配置
		CBlock::Create(m_pos, INIT_D3DVEC3, 0);
	}
	else if (pKeyboard->GetTrigger(DIK_E) == true)
	{ // ブロック1を配置
		CBlock::Create(m_pos, INIT_D3DVEC3, 1);
	}
	else if (pKeyboard->GetTrigger(DIK_S) == true)
	{ // 情報をセーブ
		CBlock::SaveSetting();
	}
}
#endif