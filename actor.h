//========================================================
// 
// Actor処理[actor.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _PLAYER_H_
#define	_PLAYER_H_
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
	// モデルの種類
	typedef enum
	{
		MODEL_00LOWERBACK,		// [00] 腰		# 下半身モーション
		MODEL_01LEFTFOOT,		// [01] 左腿
		MODEL_02LEFTFOOT,		// [02] 左脛
		MODEL_03LEFTFOOT,		// [03] 左足
		MODEL_04RIGHTFOOT,		// [04] 右腿
		MODEL_05RIGHTFOOT,		// [05] 右脛
		MODEL_06RIGHTFOOT,		// [06] 右足
		MODEL_07BODY,			// [07] 胴体		# 上半身モーション
		MODEL_08HEAD,			// [08] 顎
		MODEL_09HEAD,			// [09] 頭
		MODEL_10LEFTARM,		// [10] 左上腕
		MODEL_11LEFTARM,		// [11] 左下腕
		MODEL_12RIGHTARM,		// [12] 右上腕
		MODEL_13RIGHTARM,		// [13] 右下腕
		MODEL_MAX
	}MODEL;

	// モーションの種類
	typedef enum
	{
		MOTIONUNDER_WALK = 0,		// 歩き
		MOTIONUNDER_RUN,			// 走る
		MOTIONUNDER_JUMP,			// ジャンプ
		MOTIONUNDER_FALLX,			// X方向管理落下
		MOTIONUNDER_MAX
	}MOTIONTYPE;

	CActor(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CActor();
	static CActor* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }

private:
	HRESULT LoadScripts(void);
	bool LoadCharactor(void);
	bool LoadModelFile(void);
	bool LoadModelSetting(void);
	bool LoadMotion(void);
	void SetBlock(void);
	D3DXVECTOR3	m_pos;			// 位置
	D3DXVECTOR3	m_posOld;		// 1フレーム前の位置
	D3DXVECTOR3	m_move;			// 移動量
	D3DXVECTOR3	m_rot;			// 向き
	D3DXVECTOR3	m_rotDest;		// 目的の向き
	D3DXMATRIX m_mtxWorld;		// ワールドマトリックス
	CModel* m_apModel[MODEL_MAX];	// モデルのポインタ
	int m_nNumModel;		// モデル総数
	CMotion* m_pMotion;		// モーション情報
	CShadowST* m_pShadowST;		// 影情報
	float m_fSpeed;	// 移動速度
	bool m_bJump;	// ジャンプ
};

#endif