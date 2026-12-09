//========================================================
// 
// Player処理[player.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "player.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "model.h"
#include "shadow.h"
#include "shadowST.h"
#include "meshfield.h"
#include "scene.h"
#include "title.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "particle.h"
#include "sound.h"
#include "field.h"
#include "deadzone.h"
#include "block.h"
#include "monkybar.h"
#include "monkybarevent.h"
#include "pendulum.h"
#include "wallrun.h"
#include "goal.h"
#include "effect.h"

//=============================
// マクロ定義
//=============================
#define NUM_DIVMOTION		(7)		// 分割時のモデル数
#define BLEND_FRAME			(10)	// ブレンドモーションのフレーム数
#define SHADOW_RADIUS		(2.0f)	// 影の拡大率
#define SPEED				(3.0f)	// 移動速度
#define JUMP				(30.0f)	// ジャンプ
#define CHANGE_X			(50.0f)	// X方向切り替え
#define RADIUS				(15.0f)		// 半径
#define HEIGHT				(117.0f)	// 身長
#define FOOT_HEIGHT			(12.0f)		// 足の高さ
#define MARGINE				(0.1f)		// 余白
#define SHADOW_POS			(D3DXVECTOR3(m_pos.x, m_pos.y + 1.0f, m_pos.z))	// 影の位置
#define SLOWWALK_FRAME		(40)	// 遅く歩く際のフレーム数
#define FASTWALK_FRAME		(30)	// 早く歩く際のフレーム数
#define SLOWRUN_FRAME		(20)	// 遅く走る際のフレーム数
#define FASTRUN_FRAME		(10)	// 早く走る際のフレーム数
#define FASTEST_RUN			(5)		// 最速で走る際のフレーム数
#define FIELD_POSX			(400.0f)	// 行動ラインを指定
#define KNOCKBACK_Y			(10.0f)		// 跳ね返り高度
#define KNOCKBACK_Z			(-10.0f)	// 跳ね返り速度
#define END_KNOCKBACK		(-0.1f)		// 跳ね返り終了
#define MOVE_RANGE			(10.0f)		// 自動移動管理
#define PLAYER_HEIGHT		(120.0f)	// プレイヤーの身長
#define MOVE_WALLRUN		(10.0f)	// 走る壁に移動
#define GRAVITY_WALLRUN		(0.0f)	// 壁走り時の重量変更値
#define LAND_POSXCHANGE		(0.5f)	// 接地時のX方向管理

#define ENABLE_CHANGEFRAME	// フレーム切り替え
//#undef	ENABLE_CHANGEFRAME	// ENABLE_CHANGEFRAMEの無効化
#define ENABLE_KNOCKBACK	// 跳ね返り
//#undef	ENABLE_KNOCKBACK	// ENABLE_KNOCKBACKの無効化
#define ENABLE_MOVE			// 移動管理
#undef	ENABLE_MOVE		// ENABLE_MOVEを無効化

// ファイルパス
#define SETTING_PATH		("data\\SCRIPTS\\player_setting.txt")	// プレイヤー設定情報
#define UPPERMOTION_PATH	("data\\SCRIPTS\\player_uppermotion.txt")	// 上半身モーション
#define UNDERMOTION_PATH	("data\\SCRIPTS\\player_undermotion.txt")	// 下半身モーション

//=============================
// コンストラクタ
//=============================
CPlayer::CPlayer(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;		// モデルの位置
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rot = INIT_D3DVEC3;		// モデルの向き
	m_rotDest = INIT_D3DVEC3;	// モデルの目的の向き
	memset(&m_apModel[0], NULL, sizeof m_apModel);	// モデルのポインタ
	m_nNumModel = 0;			// モデル総数
	for (int nCntDiv = 0; nCntDiv < DIV_MOTION_MAX; nCntDiv++)
	{
		m_apMotion[nCntDiv] = NULL;			// モーション情報
	}
	m_pShadowST = NULL;		// 影情報
	for (int nCntModel = 0; nCntModel < MODEL_MAX; nCntModel++)
	{
		memset(&m_aFileName[nCntModel][0], 0, sizeof m_aFileName[nCntModel]);
	}
	m_fSpeed = 0.0f;	// 速度
	m_nLine = LINE_CENTER;		// 移動しているライン
	m_bJump = false;	// ジャンプフラグ
	m_bJumpOld = false;	// ジャンプフラグ
	m_fRadius = 0.0f;	// 当たり判定半径
	m_speed = SPEED_SLOWWALK;	// 移動速度管理
	m_bKockback = false;	// 跳ね返り管理
	m_bKockbackOld = false;	// 跳ね返り管理
	m_bOnBlock = false;	// ブロック上にいる
	m_bOnBlockOld = false;	// ブロック上にいる
	m_moveState = MOVESTATE_NONE;	// 雲梯状態を管理
	m_moveStateOld = m_moveState;	// 雲梯状態を管理
	m_posOldLeft = INIT_D3DVEC3;	// 左腕の過去位置
	m_posOldRight = INIT_D3DVEC3;	// 右腕の過去位置
	m_bStick = false;			// 壁に貼りついているかを判定
	m_damageState = DAMAGESTATE_NONE;	// ダメージ状態
}

//=============================
// デストラクタ
//=============================
CPlayer::~CPlayer()
{

}

//=============================
// Player生成処理
//=============================
CPlayer* CPlayer::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	CPlayer* pPlayer = NULL;	// オブジェクトへのポインタを用意
	if (pPlayer == NULL)
	{ // NULLが設定できている場合
		pPlayer = new CPlayer;
		if (pPlayer != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pPlayer->Init(pos, rot);

			// 種類設定
			pPlayer->SetType(TYPE_PLAYER);

			return pPlayer;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CPlayer::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	// 初期化
	m_pos = pos;
	m_posOld = pos;
	m_fSpeed = SPEED;
	m_move = D3DXVECTOR3(0.0f, 0.0f, m_fSpeed);
	m_rot = rot;
	m_rotDest = rot;
	m_fRadius = RADIUS;
	m_speed = SPEED_FASTRUN;
	// モデル読み込み
	LoadScripts();

	if (m_apMotion[DIV_MOTION_UNDER] != NULL)
	{
		m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_RUN, false, 0);
	}
	if (m_apMotion[DIV_MOTION_UPPER] != NULL)
	{
		m_apMotion[DIV_MOTION_UPPER]->Set(MOTIONUPPER_NUTORAL, false, 0);
	}
	m_apMotion[DIV_MOTION_UNDER]->SetFrame(MOTIONUNDER_RUN, FASTRUN_FRAME);

	// 基本速度管理
	SpeedManager();

	// ステンシルシャドウの生成
	if (m_pShadowST != NULL) return E_FAIL;
	m_pShadowST = CShadowST::Create(SHADOW_POS, SHADOW_RADIUS, INIT_SCALE, CShadowST::TYPE_CYLINDER);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CPlayer::Uninit(void)
{
	// モデルの終了処理
	for (int nCntModel = 0; nCntModel < m_nNumModel; nCntModel++)
	{
		SAFE_UNINIT(m_apModel[nCntModel]);
	}

	// モーションの破棄
	for (int nCntDiv = 0; nCntDiv < DIV_MOTION_MAX; nCntDiv++)
	{
		if (m_apMotion[nCntDiv] == NULL) continue;
		// モーションが用意されていた場合
		SAFE_DELETE_SINGULAR(m_apMotion[nCntDiv]);
		
	}
	// 影の破棄
	m_pShadowST = NULL;
}

//=============================
// 更新処理
//=============================
void CPlayer::Update(void)
{
	if (m_damageState == DAMAGESTATE_FRAGMENT)
	{ // 破壊中のみの処理
		UpdateFragment();
		return;
	}

	// シーン情報
	CScene::MODE mode = CManager::GetMode();

	// 過去の位置を保存
	m_posOld = m_pos;
	m_bJumpOld = m_bJump;
	m_bKockbackOld = m_bKockback;
	m_bOnBlockOld = m_bOnBlock;
	m_moveStateOld = m_moveState;
	int nKeyOld = m_apMotion[DIV_MOTION_UPPER]->GetKey();

	m_posOldLeft = GetArmPos(MODEL_11LEFTARM);	// 左腕の位置
	m_posOldRight = GetArmPos(MODEL_13RIGHTARM);	// 右腕の位置

	// モーションの更新
	for (int nCntDiv = 0; nCntDiv < DIV_MOTION_MAX; nCntDiv++)
	{
		if (m_apMotion[nCntDiv] == NULL) continue;
		m_apMotion[nCntDiv]->Update();
	}

	// シーンごとに処理を分割
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル
		// タイトル処理
		UpdateTitle();
		break;

	case CScene::MODE_GAME:		// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		break;

	case CScene::MODE_RANKING:	// ランキング
		break;
	}

	// 雲梯管理
	UpdateMonkyBar(nKeyOld);

	// 振り子処理
	CollisionPendulum();

	// 走れる壁処理
	UpdateWallRun();

	// X方向の管理処理[地上制御]
	LandPosXManager();

	// 影の更新
	if (m_pShadowST != NULL)
	{
		m_pShadowST->SetPosition(SHADOW_POS);
	}

	if (CManager::GetInputKeyboard()->GetTrigger(DIK_EQUALS) == true)
	{
		CEffect::Create(m_pos, INIT_D3DVEC3, COLOR_MAGENTA, CEffect::TYPE_000, 1);
	}

	if (CManager::GetInputKeyboard()->GetDouble(DIK_W) == true)
	{
		ChangeSpeed(true);
	}
	else if (CManager::GetInputKeyboard()->GetTrigger(DIK_S) == true)
	{
		ChangeSpeed(false);
	}

	// デッドゾーンとの判定
	if (CManager::GetMode() == CScene::MODE_GAME)
	{
		CollisionDeadZone(static_cast<CGame*>(CManager::GetScene())->GetDeadZone());
	}

	if (CManager::GetInputKeyboard()->GetTrigger(DIK_6) == true)
	{
		CParticle::Create(m_pos, CParticle::TYPE_FIRE, COLOR_RED, 30, false);
	}

	// デバック表示=================================================================================
	CDebugProc* pDebugProc = CManager::GetDebugProc();
	pDebugProc->Print("Playerの位置 : (%.2f, %.2f, %.2f)\n", m_pos.x, m_pos.y, m_pos.z);
	pDebugProc->Print("Player向き : (%.2f, %.2f, %.2f)\n", m_rot.x, m_rot.y, m_rot.z);
	pDebugProc->Print("Player移動量 : (%.2f, %.2f, %.2f)\n", m_move.x, m_move.y, m_move.z);
	pDebugProc->Print("Player存在ライン : %d\n", m_nLine);
	pDebugProc->Print("Player速度 : %f\n", m_fSpeed);
	pDebugProc->Print("Playerブロック状態 : %d\n", m_bOnBlock);
	pDebugProc->Print("Playerジャンプ状態 : %d\n", m_bJump);
	pDebugProc->Print("Player移動状態 %d\n", m_moveState);
	pDebugProc->Print("Playerダメージ状態 %d\n", m_damageState);
}

//=============================
// 描画処理
//=============================
void CPlayer::Draw(void)
{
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
		if (m_apModel[nCntModel] == NULL)continue;
		 // 使用されていた場合、モデルを描画
		m_apModel[nCntModel]->Draw();
		
	}
}

//=============================
// 速度設定処理
// bChangeUP == true : 加速
// bChangeUP == false : 減速
//=============================
void CPlayer::ChangeSpeed(bool bChangeUP)
{
	if (bChangeUP == true)
	{ // 加速処理
		SpeedUp();
	}
	else
	{ // 減速処理
		SpeedDown();
	}

	// 基本速度管理
	SpeedManager();
}

//=============================
// アクション保持マトリックス処理
//=============================
D3DXMATRIX CPlayer::GetRightarmMtx(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX matrix;
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&matrix);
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
		if (m_apModel[nCntModel] == NULL)continue;
	   // モデルのマトリックス取得
		matrix = m_apModel[nCntModel]->GetMtxToPos();

		if (nCntModel == MODEL_13RIGHTARM)
		{ // 右腕のマトリックス取得
			return matrix;
		}
	}
	return matrix;
}

//=============================
// タイトル処理
//=============================
void CPlayer::UpdateTitle(void)
{

}

//=============================
// チュートリアル処理
//=============================
void CPlayer::UpdateTutorial(void)
{
	
}

//=============================
// ゲーム処理
//=============================
void CPlayer::UpdateGame(void)
{
	if (m_moveState == MOVESTATE_FALLCORD || m_moveState == MOVESTATE_WALLRUN_LEFT || m_moveState == MOVESTATE_WALLRUN_RIGHT) return;

	if (m_moveState == MOVESTATE_NONE || m_moveState == MOVESTATE_READY)
	{ // 雲梯にぶら下がっていない場合の処理
		// 移動処理
		Move();
	}

	// X方向の移動処理[空中]
	AirPosXManager();

	// ブロックとの判定
	bool bOn = CollisionBlock();

	// 地面との判定
	CollisionField(bOn);

	// ゴール判定
	//CollisionGoal(static_cast<CGame*>(CManager::GetScene())->GetGoal());
}

//=============================
// リザルト処理
//=============================
void CPlayer::UpdateResult(void)
{
	
}

//=============================
// 雲梯処理
//=============================
void CPlayer::UpdateMonkyBar(int nKeyOld)
{
	// 雲梯状態処理
	MonkyStateManager(nKeyOld);

	// 雲梯イベント開始判定処理
	CMonkyBarEvent* pMonkyEvent = CollisionArea();
	if (pMonkyEvent != NULL)
	{ // 雲梯処理
		CollisionMonkyBar(pMonkyEvent, nKeyOld);
	}
	else if (m_moveState == MOVESTATE_MONKY_LEFT && m_moveState != MOVESTATE_MONKY_RIGHT)
	{
		m_moveState = MOVESTATE_NONE;
		m_apMotion[DIV_MOTION_UPPER]->Set(MOTIONUPPER_NUTORAL, true, BLEND_FRAME);
	}
}

//=============================
// 走れる壁処理
//=============================
void CPlayer::UpdateWallRun(void)
{
	if (m_moveState != MOVESTATE_READY && m_moveState != MOVESTATE_WALLRUN_LEFT && m_moveState != MOVESTATE_WALLRUN_RIGHT) return;

	// 壁走り開始判定処理
	if (CrushWallRun() == true)return;

	// 移動処理
	bool bSide = false;
	if (MoveWallRun(&bSide) == true)
	{ // 壁走りコマンドを成功
		// 走る壁面を変更
		ChangeWallRun(bSide);
	}

	// 壁面との衝突判定
	CollisionSideWallRun();

	// 地面との判定処理
	CollisionField(false);
}

//=============================
// 破壊処理
//=============================
void CPlayer::UpdateFragment(void)
{
	// フィールドとの判定処理
	CollisionField(false);
}

//=============================
// 移動処理
//=============================
void CPlayer::Move(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	int nChangeDir = 0;	// 移動方向設定
	bool bMove = false;
#ifndef ENABLE_MOVE
	if ((pKeyboard->GetTrigger(DIK_D) == true
		|| pKeyboard->GetTrigger(DIK_RIGHTARROW) == true
		|| pJoypad->GetTrigger(CInputJoypad::JOYKEY_RIGHT) == true
		|| pJoypad->GetLeftStickTrigger(CInputJoypad::JOYKEY_LSTICK_RIGHT) == true)
		&& m_bJump == false)
	{ // 右のラインに移動
		if (m_nLine == LINE_RIGHT)
		{
			nChangeDir = 0;
		}
		else
		{
			nChangeDir = 1;
		}
		bMove = true;
	}
	else if ((pKeyboard->GetTrigger(DIK_A) == true
		|| pKeyboard->GetTrigger(DIK_LEFTARROW) == true
		|| pJoypad->GetTrigger(CInputJoypad::JOYKEY_LEFT) == true
		|| pJoypad->GetLeftStickTrigger(CInputJoypad::JOYKEY_LSTICK_LEFT) == true)
		&& m_bJump == false)
	{ // 左のラインに移動
		if (m_nLine == LINE_LEFT)
		{
			nChangeDir = 0;
		}
		else
		{
			nChangeDir = -1;
		}
		bMove = true;
	}

	// 列切り替え処理
	if (bMove == true)
	{
		if (CollisionWallRunArea(nChangeDir) == true)
		{
			nChangeDir = 0;
		}

		m_nLineOld = m_nLine;
		m_nLine += nChangeDir;

		// 列変更
		ChangeLine(nChangeDir);
	}

	// 重力
	m_move.y -= GRAVITY;

	// 移動量更新
	m_pos.y += m_move.y;
	m_pos.z += m_move.z;

#else
	float fMove = MOVE_RANGE;
	if (pKeyboard->GetPress(DIK_W) == true)
	{
		m_pos.z += fMove;
	}
	if (pKeyboard->GetPress(DIK_S) == true)
	{
		m_pos.z -= fMove;
	}
	if (pKeyboard->GetPress(DIK_D) == true)
	{
		m_pos.x += fMove;
	}
	if (pKeyboard->GetPress(DIK_A) == true)
	{
		m_pos.x -= fMove;
	}
#endif // !ENABLE_MOVE

	// 移動量の更新
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;

#ifdef ENABLE_KNOCKBACK
	if (m_bKockback == true)
	{
		m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;
		if (m_move.z >= END_KNOCKBACK)
		{
			m_bKockback = false;
		}
	}
#endif
}

//=============================
// X方向の管理処理[空中制御]
//=============================
void CPlayer::AirPosXManager(void)
{
#ifndef ENABLE_MOVE
	bool bFall = false;	// X方向の移動管理
	// X方向管理
	switch (m_nLine)
	{
	case LINE_LEFT:	// 左のラインに向かう
		if (m_nLineOld == LINE_CENTER && m_pos.x < -FIELD_POSX)
		{ // 位置補正
			m_pos.x = -FIELD_POSX;
			bFall = true;
		}
		break;

	case LINE_CENTER:	// 中央のラインに向かう
		if (m_nLineOld == LINE_LEFT && m_pos.x > 0.0f)
		{ // 位置補正
			m_pos.x = 0.0f;
			bFall = true;
		}
		else if (m_nLineOld == LINE_RIGHT && m_pos.x < 0.0f)
		{ // 位置補正
			m_pos.x = 0.0f;
			bFall = true;
		}
		break;

	case LINE_RIGHT:	// 右のラインに向かう
		if (m_nLineOld == LINE_CENTER && m_pos.x > FIELD_POSX)
		{ // 位置補正
			m_pos.x = FIELD_POSX;
			bFall = true;
		}
		break;
	}

	if ((m_apMotion[DIV_MOTION_UNDER]->GetBlendType() != MOTIONUNDER_FALLX && m_bOnBlock == false) && bFall == true && m_bJump == true)
	{ // 落下モーションでない
		m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_FALLX, true, BLEND_FRAME);
	}

	m_pos.x += m_move.x;
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
#endif
}

//=============================
// X方向の管理処理[地上制御]
//=============================
void CPlayer::LandPosXManager(void)
{
#ifndef ENABLE_MOVE
	if (m_bJump == true) return;
	switch (m_nLine)
	{
	case LINE_LEFT:	// 左側
		XChanger(-FIELD_POSX);
		break;

	case LINE_CENTER:	// 中央
		XChanger(0.0f);
		break;

	case LINE_RIGHT:	// 右側
		XChanger(FIELD_POSX);
		break;
	}
#endif
}

//=============================
// X方向の管理処理[関数分け]
//=============================
void CPlayer::XChanger(float fDest)
{
	if (m_pos.x < fDest)
	{
		m_pos.x += LAND_POSXCHANGE;
		if (m_pos.x >= fDest)
		{
			m_pos.x = fDest;
		}
	}
	else if (m_pos.x > fDest)
	{
		m_pos.x -= LAND_POSXCHANGE;
		if (m_pos.x <= fDest)
		{
			m_pos.x = fDest;
		}
	}
}

//=============================
// 列切り替え処理
//=============================
void CPlayer::ChangeLine(int nChangeDir)
{
	m_move.x = CHANGE_X * nChangeDir;
	m_move.y = JUMP;
	m_bJump = true;
	m_moveState = MOVESTATE_READY;

	// 下半身でジャンプモーションを設定
	m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_JUMP, true, BLEND_FRAME);
}

//=============================
// フィールド判定処理
//=============================
void CPlayer::CollisionField(bool bBlock)
{
	if (bBlock == true) return;	// ブロックの上にいる場合早期リターン

	CField* pField = NULL;
	bool bOnField = false;

	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_FIELD)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// アイテムの場合
			pField = static_cast<CField*>(pObject);

			// ゲーム画面での管理
			if (CManager::GetMode() == CScene::MODE_GAME)
			{ // 表示インデックスと異なる場合描画処理を無効化
				if (pField->GetDisp() == false)
				{
					pObject = pObjectNext;	// NULL判定を行う
					pField = NULL;
					continue;
				}
			}

			// 当たり判定処理を実行
			if (pField->OnField(m_pos, RADIUS) == false || pField->GetIndex() == -1)
			{
				pObject = pObjectNext;	// NULL判定を行う
				pField = NULL;
				continue;
			}
			else
			{
				bOnField = true;
				break;
			}
			pObject = pObjectNext;	// NULL判定を行う
		}

		if (bOnField == true)break;
	}

	if (pField == NULL) return;

	
	if (m_pos.y > pField->GetHeight(m_pos) || m_pos.y <= -pField->GetHeight(m_pos)*2)return;
#ifdef ENABLE_KNOCKBACK
	if (m_bKockbackOld == false && m_bKockback == true)return;
#endif
	
	// 設置処理
	m_move.y = 0.0f;
	m_bJump = false;
	m_pos.y = pField->GetHeight(m_pos);
	m_moveState = MOVESTATE_NONE;

	// 角度補正
	float fRotDiffKey = AngleNormalize(m_rotDest.x - m_rot.x);	// 差分を計算
	m_rot.x += (fRotDiffKey)*CORRECTION_ROT;
	m_rot.x = AngleNormalize(m_rot.x);

	// 接地時のモーション管理
	SetMoveMotion();
}

//=============================
// デッドゾーン判定処理
//=============================
void CPlayer::CollisionDeadZone(CDeadZone* pDeadZone)
{
	if (pDeadZone->GetHeight(m_pos) < m_pos.y + PLAYER_HEIGHT) return;
	// 自身を破棄
	Release();
	if (m_pShadowST != NULL)
	{ // ステンシルシャドウを破棄
		m_pShadowST->Release();
	}

	// 死亡情報を渡す
	switch (CManager::GetMode())
	{
	case CScene::MODE_GAME:	// ゲーム中
		static_cast<CGame*>(CManager::GetScene())->DeletePlayer();
		CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_GAME);
		break;
	}
}

//=============================
// ブロック判定処理
//=============================
bool CPlayer::CollisionBlock(void)
{
	bool bColl = false;
	bool bHeight = false;
	bool bHeightAll = false;
	float fHeight = 0.0f;
	bool bHead = false;
	float fHead = 0.0f;
	bool bLeft = false;
	bool bRight = false;

	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_BLOCK)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// ブロックの場合
			CBlock* pBlock = static_cast<CBlock*>(pObject);
			if (pBlock->GetDisp() == false)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}

			D3DXVECTOR3 posBlock = pBlock->GetPosition();
			D3DXVECTOR3 vtxMax = pBlock->GetVtxMax();
			D3DXVECTOR3 vtxMin = pBlock->GetVtxMin();
			int nType = pBlock->GetType();
			// 当たり判定処理を実行
			D3DXVECTOR3 pos = m_pos;

			if (pBlock->Collision(&pos, m_posOld, m_fRadius, MARGINE))
			{
				bHeight = pBlock->CollisionHeight(m_pos, m_posOld, HEIGHT, MARGINE, false);
				
				if (bHeight == true && pBlock->CollisionHeight(D3DXVECTOR3(m_pos.x, m_pos.y + FOOT_HEIGHT, m_pos.z), D3DXVECTOR3(m_posOld.x, m_posOld.y + FOOT_HEIGHT, m_posOld.z), HEIGHT, MARGINE, false) == false)
				{ // ブロックに乗り上げる
					fHeight = posBlock.y + vtxMax.y;
					// 種類に応じて処理を変化
					switch (nType)
					{
					case BLOCKIDX_BOUND:	// バウンドブロック
						m_move.y = BOUND_HEIGHT;
						pBlock->SetBound();
						m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_JUMP, true, BLEND_FRAME);
						break;

					case BLOCKIDX_TOLEFT:	// 左に移動
						bLeft = true;
						pBlock->SetBound();
						break;

					case BLOCKIDX_TORIGHT:	// 右に移動
						bRight = true;
						pBlock->SetBound();
						break;

					default:	// 通常
						m_bJump = false;
						m_bOnBlock = true;
						m_moveState = MOVESTATE_NONE;
						bHeightAll = true;
						break;
					}
				}
				else if (m_pos.y + HEIGHT >= posBlock.y + vtxMin.y && m_pos.y + FOOT_HEIGHT < posBlock.y + vtxMin.y && m_pos.y >= m_posOld.y)
				{ // ブロックの下端に頭をぶつける
					if (nType == BLOCKIDX_FALL)
					{
						m_damageState = DAMAGESTATE_FRAGMENT;
						return true;
					}
					fHead= posBlock.y + vtxMin.y - HEIGHT;
				}
				else if (m_pos.y + HEIGHT <= posBlock.y + vtxMin.y || bHeight == false && m_pos.y >= posBlock.y + vtxMax.y)
				{ // ブロックに潜り込む || ブロックの上端より上にいる
				
				}
				else
				{ // 側面で接触
					m_move.z = 0.0f;
					bColl = true;
					m_pos.x = pos.x;
				}
			}
			
			pObject = pObjectNext;	// NULL判定を行う
		}
	}

	// 座標を更新
	if (bHeightAll == true)
	{ // ブロック状にいる
		m_pos.y = fHeight;
		// 設置時のモーション管理
		SetBlockMotion();
		m_bOnBlock = true;
		return true;
	}
	else if (bHead == true)
	{ // ブロックに頭をぶつける
		m_pos.y = fHead;
		return false;
	}

	// ライン切り替え
	int nChangeDir = 0;	// 移動方向
	if (bLeft == true)
	{
		if (m_nLine == LINE_LEFT)
		{
			nChangeDir = 0;
		}
		else
		{
			m_nLineOld = m_nLine;
			m_nLine--;
			nChangeDir = -1;
		}
		// 列切り替え処理
		ChangeLine(nChangeDir);
	}
	else if (bRight == true)
	{
		if (m_nLine == LINE_RIGHT)
		{
			nChangeDir = 0;
		}
		else
		{
			m_nLineOld = m_nLine;
			m_nLine++;
			nChangeDir = 1;
		}

		// 列切り替え処理
		ChangeLine(nChangeDir);
	}


#ifdef ENABLE_KNOCKBACK
	if (m_bKockback == true) return false;
#endif

	if (bColl == true)
	{ // 側面で接触
		m_move.z = 0.0f;
		return false;
	}
	if (bHeight == true)
	{ // 上面で接触
		m_move.z = m_fSpeed;
		m_bOnBlock = true;
	}

	m_move.z = m_fSpeed;
	m_bOnBlock = false;
	if (m_bOnBlockOld == true && m_bOnBlock == false)
	{
		m_moveState = MOVESTATE_READY;
		m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_FALLX, true, BLEND_FRAME);
		m_bJump = true;
	}
	return false;
}

//=============================
// 雲梯イベント開始判定処理
//=============================
CMonkyBarEvent* CPlayer::CollisionArea(void)
{
	D3DXVECTOR3 pos = GetArmPos(CPlayer::MODEL_11LEFTARM);

	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_MONKYBAREVENT)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// アイテムの場合
			CMonkyBarEvent* pEvent = static_cast<CMonkyBarEvent*>(pObject);

			if (pEvent->CollisionArea(pos, this) != NULL)
			{
				return pEvent;
			}

			pObject = pObjectNext;	// NULL判定を行う
		}
	}

	return NULL;
}

//=============================
// 雲梯処理
//=============================
void CPlayer::CollisionMonkyBar(CMonkyBarEvent* pEvent, int nKeyOld)
{
	if (m_moveState == MOVESTATE_NONE) return;

	if (m_apMotion[DIV_MOTION_UPPER]->GetType() != MOTIONUPPER_MONKYBAR && m_apMotion[DIV_MOTION_UPPER]->GetBlendType() != MOTIONUPPER_MONKYBAR)
	{ // モーション切り替え
		m_apMotion[DIV_MOTION_UPPER]->Set(MOTIONUPPER_MONKYBAR, false, BLEND_FRAME);
		m_moveState = MOVESTATE_MONKY_LEFT;
	}

	int nKey = m_apMotion[DIV_MOTION_UPPER]->GetKey();
	CMonkyBar* pBar = pEvent->CollisionBar(m_moveState, m_moveStateOld);
	if (pBar == NULL)
	{ // 通常状態に戻す
		if (m_moveState == MOVESTATE_MONKY_LEFT || m_moveState == MOVESTATE_MONKY_RIGHT)
		{
			m_moveState = MOVESTATE_NONE;
			m_apMotion[DIV_MOTION_UPPER]->Set(MOTIONUPPER_NUTORAL, true, BLEND_FRAME);
			m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_FALLX, true, BLEND_FRAME);
		}
		return;
	}
	D3DXVECTOR3 posArm = INIT_D3DVEC3;
	if (m_moveState == MOVESTATE_MONKY_LEFT)
	{ // 左手基準
		posArm = GetArmPos(MODEL_11LEFTARM);
	}
	else if (m_moveState == MOVESTATE_MONKY_RIGHT)
	{ // 右手基準
		posArm = GetArmPos(MODEL_13RIGHTARM);
	}

	SetPosFromArm(pBar, posArm);
}

#define SHADOWSCALE_PENDULUM	(D3DXVECTOR3(SHADOW_RADIUS, 0.2f, SHADOW_RADIUS))
//=============================
// 振り子処理
//=============================
void CPlayer::CollisionPendulum(void)
{
	D3DXVECTOR3 pos = m_pos;
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_PENDULUM)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// 振り子の場合
			CPendulum* pPendulum = static_cast<CPendulum*>(pObject);
			CPendulum::STATE statePendulum = pPendulum->GetState();

			if (pPendulum->Collision(&pos, &m_rot, m_posOld, this) == true)
			{
				if (statePendulum == CPendulum::STATE_FRONT)
				{
					m_move.y = JUMP;
					m_bJump = true;
					m_moveState = MOVESTATE_READY;
					m_rotDest.x = 0.0f;
					if (m_pShadowST != NULL)
					{
						m_pShadowST->SetScale();
					}
				}
				else
				{
					m_pos = pos;
					m_moveState = MOVESTATE_PENDULUM;
					m_bJump = false;
					if (m_pShadowST != NULL)
					{
						m_pShadowST->SetScale(SHADOWSCALE_PENDULUM);
					}
				}
				return;
			}

			pObject = pObjectNext;	// NULL判定を行う
		}
	}
}

//=============================
// 走れる壁への入力判定処理
//=============================
bool CPlayer::MoveWallRun(bool* pSide)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	D3DXVECTOR3 pos = m_pos;
	D3DXVECTOR3 move = m_move;

	if ((pKeyboard->GetDouble(DIK_D) == true || pKeyboard->GetDouble(DIK_RIGHTARROW) == true || pJoypad->GetDouble(CInputJoypad::JOYKEY_RIGHT) == true))
	{ // 右側に壁走り入力に成功
		*pSide = false;
		return true;
	}
	else if ((pKeyboard->GetDouble(DIK_A) == true || pKeyboard->GetDouble(DIK_LEFTARROW) == true || pJoypad->GetDouble(CInputJoypad::JOYKEY_LEFT) == true))
	{ // 左側に壁走り入力に成功
		*pSide = true;
		return true;
	}

	return false;
}

//=============================
// 走れる壁判定処理
//=============================
bool CPlayer::CollisionWallRunArea(int nChangeDir)
{
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_WALLRUN)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// 走れる壁の場合
			CWallRun* pWallRun = static_cast<CWallRun*>(pObject);
			if (pWallRun->GetDisp() == false || pWallRun->GetLine() != m_nLine)
			{ // 非表示 || 同じライン上にない
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			
			if (pWallRun->Collision(m_pos) == true
				&& pWallRun->GetType() == nChangeDir) return true;
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	return false;
}

//=============================
// 走れる壁衝突判定処理
//=============================
bool CPlayer::CrushWallRun(void)
{
	D3DXVECTOR3 pos = m_pos;
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_WALLRUN)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// 走れる壁の場合
			CWallRun* pWallRun = static_cast<CWallRun*>(pObject);
			
			if (pWallRun->Collision(&pos, m_posOld, &m_move, RADIUS) == true)
			{
				m_pos.x = pos.x;
				return true;
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	return false;
}

//=============================
// 移動処理[壁走り]
//=============================
void CPlayer::CollisionSideWallRun(void)
{
	if (m_moveState != MOVESTATE_WALLRUN_LEFT && m_moveState != MOVESTATE_WALLRUN_RIGHT) return;

	D3DXVECTOR3 pos = m_pos;
	D3DXVECTOR3 move = m_move;
	bool bChangeGravity = false;
	bool bCollision = false;
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_WALLRUN)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// 走れる壁の場合
			CWallRun* pWallRun = static_cast<CWallRun*>(pObject);
			if (pWallRun->GetDisp() == false)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}

			// 側面との判定
			if (pWallRun->CollisionSide(&pos, m_posOld, &move, RADIUS, m_moveState) == true)
			{ // 接触
				m_bStick = true;
				m_pos.x = pos.x;
				m_move.x = 0.0f;
				m_move.y = 0.0f;
				m_pos += m_move;
				m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
				m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
				return;
			}
			else
			{
				bChangeGravity = true;
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	if (bChangeGravity == true)
	{
		if (m_bStick == true)
		{ // 過去に接地していれば元に戻す
			if (m_moveStateOld == MOVESTATE_WALLRUN_LEFT)
			{
				m_move.x = MOVE_WALLRUN;
			}
			else if (m_moveStateOld == MOVESTATE_WALLRUN_RIGHT)
			{
				m_move.x = -MOVE_WALLRUN;
			}
			m_bStick = false;
			m_bJump = true;
		}
		m_move.y -= GRAVITY;
	}
	m_pos += m_move;
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
}

//=============================
// 走る壁面を変更
//=============================
void CPlayer::ChangeWallRun(bool bSide)
{
	bool bLoop = false;
	D3DXVECTOR3 pos = m_pos;
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_WALLRUN)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// 走れる壁の場合
			CWallRun* pWallRun = static_cast<CWallRun*>(pObject);
			if (pWallRun->Collision(pos, bSide, RADIUS) == true)
			{ // 移動方向に壁がある
				if (bSide == true)
				{ // 左の壁に移動
					m_move.x -= MOVE_WALLRUN;
					m_bJump = true;
					m_bStick = false;
					m_moveState = MOVESTATE_WALLRUN_LEFT;
				}
				else
				{ // 右の壁に移動
					m_move.x = MOVE_WALLRUN;
					m_bJump = true;
					m_bStick = false;
					m_moveState = MOVESTATE_WALLRUN_RIGHT;
				}
				bLoop = true;
				break;
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
		if (bLoop == true) break;
	}
}

//=============================
// ゴール判定処理
//=============================
void CPlayer::CollisionGoal(CGoal* pGoal)
{
	CFade* pFade = CManager::GetFade();
	if (m_pos.z >= pGoal->GetLine() && pFade->GetState() == CFade::STATE_FADENONE)
	{
		pFade->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_WHITE, CScene::MODE_RESULT);
	}
}

//=============================
// 加速管理
//=============================
void CPlayer::SpeedUp(void)
{
	if (m_speed == SPEED_FASTESTRUN) return;	// これ以上加速しない

	switch (m_speed)
	{
	case SPEED_SLOWWALK:	// 遅く歩く
		m_speed = SPEED_FASTWALK;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->SetFrame(MOTIONUNDER_WALK, FASTWALK_FRAME);
#endif // ENABLE_CHANGEFRAME

		break;

	case SPEED_FASTWALK:	// 早く歩く
		m_speed = SPEED_SLOWRUN;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->ChangeFrame(MOTIONUNDER_RUN, SLOWRUN_FRAME);
		#endif
		m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_RUN, SLOWWALK_FRAME);
		break;

	case SPEED_SLOWRUN:	// 遅く走る
		m_speed = SPEED_FASTRUN;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->SetFrame(MOTIONUNDER_RUN, FASTRUN_FRAME);
#endif
		break;

	case SPEED_FASTRUN:	// 早く走る
		m_speed = SPEED_FASTESTRUN;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->SetFrame(MOTIONUNDER_RUN, FASTEST_RUN);
#endif
		break;
	}
}

//=============================
// 減速管理
//=============================
void CPlayer::SpeedDown(void)
{
	if (m_speed == SPEED_SLOWWALK) return;	// これ以上減速しない

	switch (m_speed)
	{
	case SPEED_FASTWALK:	// 早く歩く
		m_speed = SPEED_SLOWWALK;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->SetFrame(MOTIONUNDER_WALK, SLOWWALK_FRAME);
		#endif
		break;

	case SPEED_SLOWRUN:	// 遅く走る
		m_speed = SPEED_FASTWALK;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->ChangeFrame(MOTIONUNDER_WALK, FASTWALK_FRAME);
#endif
		m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_WALK, SLOWWALK_FRAME);
		break;

	case SPEED_FASTRUN:	// 早く走る
		m_speed = SPEED_SLOWRUN;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->SetFrame(MOTIONUNDER_RUN, SLOWRUN_FRAME);
#endif
		break;

	case SPEED_FASTESTRUN:	// 最速で走る
		m_speed = SPEED_FASTRUN;
#ifdef ENABLE_CHANGEFRAME
		m_apMotion[DIV_MOTION_UNDER]->SetFrame(MOTIONUNDER_RUN, FASTRUN_FRAME);
#endif
		break;
	}
}

//=============================
// 基本速度管理
//=============================
void CPlayer::SpeedManager(void)
{
	m_fSpeed = (float)m_speed;
}

//=============================
// 雲梯状態管理
//=============================
void CPlayer::MonkyStateManager(int nKeyOld)
{
	if (m_apMotion[DIV_MOTION_UPPER]->GetType() != MOTIONUPPER_MONKYBAR) return;
	int nKey = m_apMotion[DIV_MOTION_UPPER]->GetKey();

	if (nKeyOld == 3 && nKey == 0)
	{
		m_moveState = MOVESTATE_MONKY_LEFT;
	}
	else if (nKeyOld == 1 && nKey == 2)
	{
		m_moveState = MOVESTATE_MONKY_RIGHT;
	}
}

//=============================
// 移動へのモーション管理
//=============================
void CPlayer::SetMoveMotion(void)
{
	if (m_pos.y < m_posOld.y)
	{ // 移動モーションに戻す
		if (m_speed >= SPEED_SLOWRUN)
		{
			m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_RUN, true, BLEND_FRAME);
		}
		else
		{
			m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_WALK, true, BLEND_FRAME);
		}
	}
}

//=============================
// 接地へのモーション管理
//=============================
void CPlayer::SetLandMotion(void)
{
	if (m_bOnBlock == false && m_bOnBlockOld == true && m_apMotion[DIV_MOTION_UNDER]->GetBlendType() != MOTIONUNDER_JUMP)
	{
		m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_FALLX, true, BLEND_FRAME);
	}
}

//=============================
// ブロック接地へのモーション管理
//=============================
void CPlayer::SetBlockMotion(void)
{
	if (m_bOnBlock == true && m_bOnBlockOld == false)
	{ // 移動モーションに戻す
		if (m_speed >= SPEED_SLOWRUN)
		{
			m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_RUN, true, BLEND_FRAME);
		}
		else
		{
			m_apMotion[DIV_MOTION_UNDER]->Set(MOTIONUNDER_WALK, true, BLEND_FRAME);
		}
	}
}

//=============================
// モデルの座標取得
//=============================
D3DXVECTOR3 CPlayer::GetModelPos(MODEL model)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX matrix;
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&matrix);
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
		if (m_apModel[nCntModel] == NULL)continue;
		// モデルのマトリックス取得
		matrix = m_apModel[nCntModel]->GetMtxToPos();

		if (nCntModel == model)
		{ // マトリックス取得
			D3DXVECTOR3 pos = INIT_D3DVEC3;
			D3DXVECTOR3 pos1 = INIT_D3DVEC3;
			D3DXVec3TransformCoord(&pos, &pos1, &matrix);
			return pos;
		}
	}

	return INIT_D3DVEC3;
}

#define TO_BARPOSY	(10.0f)	// 腕の位置をくっつける
//=============================
// 腕の座標からモデルの座標を算出
//=============================
void CPlayer::SetPosFromArm(CMonkyBar* pBar, D3DXVECTOR3 posArm)
{
	D3DXVECTOR3 posBack = GetModelPos(MODEL_00LOWERBACK);
	D3DXVECTOR3 posBar = pBar->GetPosition();
	D3DXVECTOR3 barVtxMin = pBar->GetVtxMin();
	float fDiffY = posArm.y - m_pos.y;
	m_pos.y = (posBar.y + barVtxMin.y) - fDiffY;
	m_pos.y += TO_BARPOSY;
	float fDiffZ = posArm.z - posBack.z;
	m_pos.z = posBar.z - fDiffZ;
}

#define ARM01_LENGTH	(-20.0f)	// 下腕の長さ
//=============================
// 下腕の先端座標取得
//=============================
D3DXVECTOR3 CPlayer::GetArmPos(MODEL model)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	D3DXMATRIX matrix;
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&matrix);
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
		if (m_apModel[nCntModel] == NULL)continue;
		// モデルのマトリックス取得
		matrix = m_apModel[nCntModel]->GetMtxToPos();

		if (nCntModel == model)
		{ // マトリックス取得
			D3DXVECTOR3 pos = INIT_D3DVEC3;
			D3DXVECTOR3 posArm = m_apModel[nCntModel]->GetPosOffset();
			posArm.y += ARM01_LENGTH;
			D3DXVec3TransformCoord(&pos, &posArm, &matrix);
			return pos;
		}
	}

	return INIT_D3DVEC3;
}

//=============================
// 情報読み取り処理
//=============================
HRESULT CPlayer::LoadScripts(void)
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
bool CPlayer::LoadCharactor(void)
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
bool CPlayer::LoadModelFile(void)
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
bool CPlayer::LoadModelSetting(void)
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
bool CPlayer::LoadMotion(void)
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
bool CPlayer::LoadMotion(int nNumModel, int nModelStart, const char* pFileName, DIV_MOTION div, int nNumMotion)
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
void CPlayer::SetBlock(void) 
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