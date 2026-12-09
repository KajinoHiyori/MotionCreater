//========================================================
// 
// Player処理[player.h]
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
class CShadow;	// 影クラス
class CShadowST;	// 影クラス
class CField;	// フィールドクラス
class CDeadZone;	// デッドゾーンクラス
class CGoal;	// ゴールクラス
class CMonkyBar;	// 雲梯
class CMonkyBarEvent;	// 雲梯一括管理
class CWallRun;		// 走れる壁クラス

//=============================
// プレイヤークラス
//=============================
class CPlayer : public CObject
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

	// モーションの分割数
	typedef enum
	{
		DIV_MOTION_UNDER = 0,	// 下半身モーション
		DIV_MOTION_UPPER,		// 上半身モーション
		DIV_MOTION_MAX
	}DIV_MOTION;

	// モーションの種類
	typedef enum
	{
		MOTIONUNDER_WALK = 0,		// 歩き
		MOTIONUNDER_RUN,			// 走る
		MOTIONUNDER_JUMP,			// ジャンプ
		MOTIONUNDER_FALLX,			// X方向管理落下
		MOTIONUNDER_MAX
	}MOTIONUNDER;

	// モーションの種類
	typedef enum
	{
		MOTIONUPPER_NUTORAL = 0,	// 待機
		MOTIONUPPER_MONKYBAR,	// 待機
		MOTIONUPPER_MAX
	}MOTIONUPPER;

	// 移動しているラインを選択
	typedef enum
	{
		LINE_LEFT = 0,	// 移動ライン[左]
		LINE_CENTER,	// 移動ライン[中央]
		LINE_RIGHT,		// 移動ライン[右]
		LINE_MAX
	}LINE;

	// 速度管理
	typedef enum
	{
		SPEED_SLOWWALK = 1,		// 遅く歩く
		SPEED_FASTWALK,			// 早く歩く
		SPEED_SLOWRUN = 4,		// 遅く走る
		SPEED_FASTRUN = 7,		// 早く走る
		SPEED_FASTESTRUN = 10,	// 最速で走る
	}SPEED;

	// 移動状態を管理
	typedef enum
	{
		MOVESTATE_NONE = 0,			// 通常
		MOVESTATE_READY,			// 他アクションへの判定アリ
		MOVESTATE_MONKY_LEFT,		// [雲梯]左手を基準にぶら下がる
		MOVESTATE_MONKY_RIGHT,		// [雲梯]右手を基準にぶら下がる
		MOVESTATE_FALLCORD,			// [振り子]紐を下っている
		MOVESTATE_PENDULUM,			// [振り子]乗っている
		MOVESTATE_WALLRUN_LEFT,		// [走れる壁]左側の毛紅貼りついて走る
		MOVESTATE_WALLRUN_RIGHT,	// [走れる壁]右側の毛紅貼りついて走る
		MOVESTATE_MAX
	}MOVESTATE;

	// ダメージ状態を管理
	typedef enum
	{
		DAMAGESTATE_NONE = 0,	// 通常状態
		DAMAGESTATE_FRAGMENT,	// バラバラに崩れる
		DAMAGESTATE_MAX
	}DAMAGESTATE;

	CPlayer(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CPlayer();
	static CPlayer* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	void SetRotationDest(D3DXVECTOR3 rot) { m_rotDest = rot; }
	void SetMove(D3DXVECTOR3 move) { m_move = move; }
	D3DXVECTOR3 GetMove(void) { return m_move; }
	MOTIONUNDER GetUnderMotionType(void) { return static_cast<MOTIONUNDER>(m_apMotion[DIV_MOTION_UNDER]->GetType()); }
	MOTIONUPPER GetUpperMotionType(void) { return static_cast<MOTIONUPPER>(m_apMotion[DIV_MOTION_UPPER]->GetType()); }
	D3DXMATRIX GetMatrix(void) { return m_mtxWorld; }
	float GetRadius(void) { return m_fRadius; }
	SPEED GetSpeed(void) { return m_speed; }
	bool GetJump(void) { return m_bJump; }
	void SetMoveState(MOVESTATE state) { m_moveState = state; }
	MOVESTATE GetMoveState(void) { return m_moveState; }
	void ChangeSpeed(bool bChangeUP);
	D3DXMATRIX GetRightarmMtx(void);

private:
	void UpdateTitle(void);
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateResult(void);
	void UpdateMonkyBar(int nKeyOld);
	void UpdateWallRun(void);
	void UpdateFragment(void);
	void Move(void);
	void AirPosXManager(void);
	void LandPosXManager(void);
	void XChanger(float fDest);
	void ChangeLine(int nChangeDir);
	void CollisionField(bool bBlock);
	void CollisionDeadZone(CDeadZone* pDeadZone);
	bool CollisionBlock(void);
	CMonkyBarEvent* CollisionArea(void);
	void CollisionMonkyBar(CMonkyBarEvent* pEvent, int nKeyOld);
	void CollisionPendulum(void);
	bool MoveWallRun(bool* pSide);
	bool CollisionWallRunArea(int nChangeDir);
	bool CrushWallRun(void);
	void CollisionSideWallRun(void);
	void ChangeWallRun(bool bSide);

	void CollisionGoal(CGoal* pGoal);
	void SpeedUp(void);
	void SpeedDown(void);
	void SpeedManager(void);
	void MonkyStateManager(int nKeyOld);
	void SetMoveMotion(void);
	void SetLandMotion(void);
	void SetBlockMotion(void);
	void SetPosFromArm(CMonkyBar* pBar, D3DXVECTOR3 posArm);
	D3DXVECTOR3 GetModelPos(MODEL model);
	D3DXVECTOR3 GetArmPos(MODEL model);
	HRESULT LoadScripts(void);
	bool LoadCharactor(void);
	bool LoadModelFile(void);
	bool LoadModelSetting(void);
	bool LoadMotion(void);
	bool LoadMotion(int nNumModel, int nModelStart, const char* pFileName, DIV_MOTION div, int nNumMotion);
	void SetBlock(void);
	D3DXVECTOR3	m_pos;			// 位置
	D3DXVECTOR3	m_posOld;		// 1フレーム前の位置
	D3DXVECTOR3	m_move;			// 移動量
	D3DXVECTOR3	m_rot;			// 向き
	D3DXVECTOR3	m_rotDest;		// 目的の向き
	D3DXMATRIX m_mtxWorld;		// ワールドマトリックス
	CModel* m_apModel[MODEL_MAX];	// モデルのポインタ
	int m_nNumModel;		// モデル総数
	CMotion* m_apMotion[DIV_MOTION_MAX];		// モーション情報
	CShadowST* m_pShadowST;		// 影情報
	char m_aFileName[MODEL_MAX][MAX_STRING];	// ローカルで文字列を格納[コピー]
	SPEED m_speed;	// 速度管理
	float m_fSpeed;	// 移動速度
	bool m_bJump;	// ジャンプ
	bool m_bJumpOld;	// ジャンプ
	bool m_bOnBlock;	// ブロック上にいる
	bool m_bOnBlockOld;	// ブロック上にいる
	float m_fRadius;	// 当たり判定半径
	int m_nLine;	// 移動しているラインを取得
	int m_nLineOld;	// 移動しているラインを取得
	bool m_bKockback;	// 跳ね返り管理
	bool m_bKockbackOld;	// 跳ね返り管理
	bool m_bStick;			// 壁に貼りついているかを判定
	MOVESTATE m_moveState;	// 雲梯状態を管理
	MOVESTATE m_moveStateOld;	// 雲梯状態を管理
	D3DXVECTOR3 m_posOldLeft;	// 左腕の過去位置
	D3DXVECTOR3 m_posOldRight;	// 右腕の過去位置
	DAMAGESTATE m_damageState;	// ダメージ状態
};

#endif