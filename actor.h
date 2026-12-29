//========================================================
// 
// Actor処理[actor.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _ACTOR_H_
#define	_ACTOR_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "motion.h"
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================
#define MOTIONTYPE_MAX	(16)	// モーション情報

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス
class CShadowST;	// 影クラス
class CField;	// フィールドクラス

//=============================
// プレイヤークラス
//=============================
class CActor : public CObject
{
public:
	// モード管理
	typedef enum
	{
		MODE_OFFSET = 0,	// オフセット設定

		MODE_MAX
	}MODE;

	// 操作タイプ指定
	typedef enum
	{
		OPERATE_POS = 0,	// POS
		OPERATE_ROT,		// ROT
		OPERATE_SCL,		// SCL
		OPERATE_MAX
	}OPERATE;

	CActor(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CActor();
	static CActor* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	static CActor* Create(const char* pFileName);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	HRESULT Init(const char* pFileName);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	void SetDelta(float fPos, float fRot, float fScl);
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	bool LoadActorSet(const char* pFilePath);

private:
	void ModeManager(void);
	void ChangeModel(void);
	void ChangeOperate(void);
	void ModeUpdate(void);
	void OffsetUpdate(void);
	void PosOffsetUpdate(void);
	void RotOffsetUpdate(void);
	void SclOffsetUpdate(void);
	void DrawDebugOffset(void);
	//外部ファイル読み込み==========================
	bool SetActorOffset(const char* pFilePath);

	MODE m_mode;				// モード管理
	D3DXVECTOR3	m_pos;			// 位置
	D3DXVECTOR3	m_posOld;		// 1フレーム前の位置
	D3DXVECTOR3	m_move;			// 移動量
	D3DXVECTOR3	m_rot;			// 向き
	D3DXVECTOR3	m_rotDest;		// 目的の向き
	D3DXMATRIX m_mtxWorld;		// ワールドマトリックス
	int m_nNumModel;			// モデル総数
	CModel** m_ppModel;			// モデルのポインタ
	char** m_ppFileName;		// ファイル名
	CMotion* m_pMotion;			// モーション情報
	CShadowST* m_pShadowST;		// 影情報
	float m_fSpeed;				// 移動速度
	bool m_bJump;				// ジャンプ
	CModel* m_pOperate;			// 操作ガイド
	OPERATE m_operate;			// 操作タイプ
	float m_fDeltaPos;			// 位置変更値
	float m_fDeltaRot;			// 角度変更値
	float m_fDeltaScl;			// 拡大率変更値
	int m_aOperateIdx[OPERATE_MAX];	// 操作モデルのインデックス
	//オフセット設定用メンバ変数==========================
	int m_nOffsetIdx;	// 現在操作中のモデルインデックス
	
	static const char* m_apModelName[OPERATE_MAX];	// モデル名
};

#endif