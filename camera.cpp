//========================================================
// 
// カメラ処理[camera.cpp]
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "camera.h"
#include "input.h"
#include "manager.h"
#include "debugproc.h"
#include "renderer.h"

//=============================
// マクロ定義
//=============================
#define ENEBLE_FOLLOW	// 追従
//#undef	ENEBLE_FOLLOW	// ENEBLE_FOLLOWを無効化
#define MAX_R			(350.0f)	// 注視点Yの制限
#define MAX_V			(1200.0f)	// 視点Yの制限
#define MOVE			(5.5f)		// 移動量
#define ROTATE			(0.005f)	// 回転量
#define DISTANCE		(550.0f)	// 視点と注視点の距離
#define PLAYER_HEIGHT	(100.0f)	// プレイヤー高度
#define FORWARD			(150.0f)	// プレイヤーの少し前に注視点置く
#define CORRECTION		(0.05f)		// カメラの位置補正
#define SPEED			(1.0f)		// 停止カメラになる速度の基準
#define CAMERA_ROLL		(120)		// カメラの回り込み間隔
#define CAMERA_ROLL_MIN	(0)			// カメラの回り込み間隔(最小)
#define CAMERA_ROLL_MAX	(360)		// カメラの回り込み間隔(最大)
#define	GAME_HEIGHT		(100.0f)	// カメラ高度
#define	RESULT_HEIGHT	(100.0f)	// カメラ高度
#define CORRECTION_CAMERAROT	(0.035f)	// カメラの回り込み補正
#define CAMERA_POS		(D3DXVECTOR3(0.0f, GAME_HEIGHT, -DISTANCE))	// カメラの位置
#define DEFAULT			(D3DXVECTOR3(0.0f, 50.0f, 0.0f))			// デフォルトの座標値
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))			// カメラの向き
#define DEFAULT_POSR	(D3DXVECTOR3(0.0f, 0.0f, -143.0f))		// デフォルトのPOSR

//=============================
// コンストラクタ
//=============================
CCamera::CCamera()
{
	m_posV = INIT_D3DVEC3;			// 視点
	m_posR = INIT_D3DVEC3;			// 注視点
	m_vecU = INIT_D3DVEC3;			// 上方向ベクトル
	m_rot = INIT_D3DVEC3;			// 向き
	m_posVDest = INIT_D3DVEC3;		// 目的の視点
	m_posRDest = INIT_D3DVEC3;		// 目的の注視点
	m_rotDest = INIT_D3DVEC3;		// 目的の向き
	m_fDistance = 0.0f;			// 距離
	m_nCntCameraRoll = 0;			// カメラの回り込み間隔を設定
	m_bCameraType = false;			// カメラの操作方法を管理[trueで追従カメラ、falseで操作カメラ]
#ifdef ENABLE_MOUSECAMERA
	m_mousePos = INIT_D3DVEC3;		// マウスカーソル位置
	m_mousePosOld = INIT_D3DVEC3;	// 過去のマウスカーソル位置
#endif // ENABLE_MOUSECAMERA
}

//=============================
// デストラクタ
//=============================
CCamera::~CCamera()
{

}

//=============================
// 初期化処理
//=============================
HRESULT CCamera::Init(void)
{
	m_posR = DEFAULT;
	m_posRDest = m_posR;
	m_vecU = VEC_U;
	m_rot = D3DXVECTOR3(0.0f, D3DX_PI, 0.0f);
	m_rotDest = INIT_D3DVEC3;
	m_nCntCameraRoll = CAMERA_ROLL;
	m_fDistance = DISTANCE;
	m_posV.x = m_posR.x + m_fDistance * cosf(m_rot.x) * sinf(m_rot.y);
	m_posV.y = m_posR.y + m_fDistance * sinf(m_rot.x);
	m_posV.z = m_posR.z + m_fDistance * cosf(m_rot.x) * cosf(m_rot.y);
	m_posVDest = m_posV;
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CCamera::Uninit(void)
{

}

//=============================
// 更新処理
//=============================
void CCamera::Update(void)
{
	if (m_bCameraType == false)
	{ // カメラの管理(キーボード)
		UpdateOperate();
	}

	// デフォルトのカメラか操作カメラかを指定
	if (CManager::GetInputKeyboard()->GetTrigger(DIK_V) == true)
	{
		m_bCameraType = m_bCameraType ^ 1;
	}

	// デバッグ表示
	CDebugProc* pDebugProc = CManager::GetDebugProc();
	pDebugProc->Print("posV : (%.2f, %.2f, %.2f)\n", m_posV.x, m_posV.y, m_posV.z);
	pDebugProc->Print("posR : (%.2f, %.2f, %.2f)\n", m_posR.x, m_posR.y, m_posR.z);
	pDebugProc->Print("rot  : (%.2f, %.2f, %.2f)\n", m_rot.x, m_rot.y, m_rot.z);
}

//=============================
// カメラの設定
//=============================
void CCamera::SetCamera(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();	// デバイスの取得

	// プロジェクションマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxProjection);

#ifdef CAMERATYPE_ORTHO	// 投影方法
	// プロジェクションマトリックスの作成[左手座標系の平行投影]
	D3DXMatrixOrthoLH(&m_mtxProjection,
		(float)SCREEN_WIDTH,	// ビューボリュームの幅
		(float)SCREEN_HEIGHT,	// ビューボリュームの高さ
		CAMERA_CLOSEST,			// ビューボリュームの近平面までの距離
		CAMERA_FARTHEST);		// ビューボリュームの遠平面までの距離
#else
	// プロジェクションマトリックスの作成[左手座標系の透視投影]
	D3DXMatrixPerspectiveFovLH(&m_mtxProjection,
		D3DXToRadian(FOV_DEFAULT),					// 視野角
		(float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,	// アスペクト比
		CAMERA_CLOSEST,								// カメラから描画できる距離(カメラに近い場合)
		CAMERA_FARTHEST);							// カメラから描画できる距離(カメラから離れている場合)
#endif

	// プロジェクションマトリックスの設定
	pDevice->SetTransform(D3DTS_PROJECTION, &m_mtxProjection);

	// ビューマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxView);

	// ビューマトリックスを作成
	D3DXMatrixLookAtLH(&m_mtxView,
						&m_posV,		// 視点
						&m_posR,		// 注視点
						&m_vecU);	// 上方向ベクトル

	// ビューマトリックスの設定
	pDevice->SetTransform(D3DTS_VIEW, &m_mtxView);
}

#define DISTANCE_CHANGE	(10.0f)	// 距離変更値
#define DISTANCE_MIN	(20.0f)	// 距離最短値
#define MAX_PICH		(HALF_D3DXPI - 0.01f)	// 真上/真下を向いた際の描画管理
#define ROT_CHANGE		(0.03f)	// 角度変更値
//=============================
// 操作カメラの更新処理
//=============================
void CCamera::UpdateOperate(void)
{
#ifdef ENABLE_MOUSECAMERA
	CInputMouse* pMouse = CManager::GetInputMouse();
	CDebugProc* pDebug = CManager::GetDebugProc();

#ifdef ENABLE_MOUSECAMERA
	m_mousePosOld = m_mousePos;
	m_mousePos = CManager::GetInputMouse()->GetClientPos();	// 現在位置を指定
#endif

	// カメラとの距離を変更
	if (pMouse->GetWheel() == 1)
	{ // ズームアップ
		m_fDistance -= DISTANCE_CHANGE;
		if (m_fDistance <= DISTANCE_MIN)
		{
			m_fDistance = DISTANCE_MIN;
		}
	}
	else if (pMouse->GetWheel() == -1)
	{ // ズームアウト
		m_fDistance += DISTANCE_CHANGE;
	}

	if (pMouse->GetPress(CInputMouse::BUTTON_LEFT) == true)
	{ // 注視点を注視点として回転
		D3DXVECTOR3 dir = m_mousePos - m_mousePosOld;
		D3DXVec3Normalize(&dir, &dir);
		pDebug->Print("dir %f, %f,%f\n", dir.x, dir.y, dir.z);
		m_rot.x += dir.y * ROT_CHANGE;
		m_rot.y += dir.x * ROT_CHANGE;
		if (m_rot.x >= MAX_PICH)
		{
			m_rot.x = MAX_PICH;
		}
		else if (m_rot.x <= -MAX_PICH)
		{
			m_rot.x = -MAX_PICH;
		}
		m_rot.y = CMath::AngleNormalize(m_rot.y);
		m_posV.x = m_posR.x + m_fDistance * cosf(m_rot.x) * sinf(m_rot.y);
		m_posV.y = m_posR.y + m_fDistance * sinf(m_rot.x);
		m_posV.z = m_posR.z + m_fDistance * cosf(m_rot.x) * cosf(m_rot.y);
	}

#else
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	// 平行移動
	if (pKeyboard->GetPress(DIK_LEFTARROW) == true)	// 右に移動
	{
		if (pKeyboard->GetPress(DIK_UPARROW) == true)	// 奥に移動
		{
			m_posV.x -= cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posV.z += sinf(m_rot.y + D3DX_PI / 4) * MOVE;

			m_posR.x -= cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posR.z += sinf(m_rot.y + D3DX_PI / 4) * MOVE;
		}
		else if (pKeyboard->GetPress(DIK_DOWNARROW) == true)	// 手前に移動
		{
			m_posV.x -= cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posV.z += sinf(m_rot.y - D3DX_PI / 4) * MOVE;

			m_posR.x -= cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posR.z += sinf(m_rot.y - D3DX_PI / 4) * MOVE;
		}
		else
		{
			m_posV.x -= cosf(m_rot.y) * MOVE;
			m_posV.z += sinf(m_rot.y) * MOVE;

			m_posR.x -= cosf(m_rot.y) * MOVE;
			m_posR.z += sinf(m_rot.y) * MOVE;
		}
	}
	else if (pKeyboard->GetPress(DIK_RIGHTARROW) == true)	// 左に移動
	{
		if (pKeyboard->GetPress(DIK_UPARROW) == true)	// 奥に移動
		{
			m_posV.x += cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posV.z -= sinf(m_rot.y - D3DX_PI / 4) * MOVE;

			m_posR.x += cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posR.z -= sinf(m_rot.y - D3DX_PI / 4) * MOVE;
		}
		else if (pKeyboard->GetPress(DIK_DOWNARROW) == true)	// 手前に移動
		{
			m_posV.x += cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posV.z -= sinf(m_rot.y + D3DX_PI / 4) * MOVE;

			m_posR.x += cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posR.z -= sinf(m_rot.y + D3DX_PI / 4) * MOVE;
		}
		else
		{
			m_posV.x += cosf(m_rot.y) * MOVE;
			m_posV.z -= sinf(m_rot.y) * MOVE;

			m_posR.x += cosf(m_rot.y) * MOVE;
			m_posR.z -= sinf(m_rot.y) * MOVE;
		}
	}
	else if (pKeyboard->GetPress(DIK_UPARROW) == true)	// 奥に移動
	{
		m_posV.x += sinf(m_rot.y) * MOVE;
		m_posV.z += cosf(m_rot.y) * MOVE;

		m_posR.x += sinf(m_rot.y) * MOVE;
		m_posR.z += cosf(m_rot.y) * MOVE;
	}
	else if (pKeyboard->GetPress(DIK_DOWNARROW) == true)	// 手前に移動
	{
		m_posV.x -= sinf(m_rot.y) * MOVE;
		m_posV.z -= cosf(m_rot.y) * MOVE;

		m_posR.x -= sinf(m_rot.y) * MOVE;
		m_posR.z -= cosf(m_rot.y) * MOVE;
	}

	// 注視点を中心としたカメラ移動
	if (pKeyboard->GetPress(DIK_Z) == true || pJoypad->GetRightStick(CInputJoypad::JOYKEY_RSTICK_LEFT) == true)	// 時計回り
	{
		m_rot.y += ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
		m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;
	}
	else if (pKeyboard->GetPress(DIK_C) == true || pJoypad->GetRightStick(CInputJoypad::JOYKEY_RSTICK_RIGHT) == true)	// 反時計回り
	{
		m_rot.y -= ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
		m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;
	}
	if (pKeyboard->GetPress(DIK_Y) == true )	// 上昇
	{
		m_posV.y += ROTATE * DISTANCE;
	}
	else if (pKeyboard->GetPress(DIK_N) == true)	// 下降
	{
		m_posV.y -= ROTATE * DISTANCE;
		m_posV.y -= ROTATE * DISTANCE;
	}

	// 視点の起点としたカメラ移動(首振り)
	if (pKeyboard->GetPress(DIK_E) == true)
	{
		m_rot.y += ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posR.x = m_posV.x + sinf(m_rot.y) * DISTANCE;
		m_posR.z = m_posV.z + cosf(m_rot.y) * DISTANCE;
		}
	else if (pKeyboard->GetPress(DIK_Q) == true)
	{
		m_rot.y -= ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posR.x = m_posV.x + sinf(m_rot.y) * DISTANCE;
		m_posR.z = m_posV.z + cosf(m_rot.y) * DISTANCE;
	}
	if (pKeyboard->GetPress(DIK_T) == true || pJoypad->GetRightStick(CInputJoypad::JOYKEY_RSTICK_UP) == true)	// アオリ
	{
		m_posR.y += ROTATE * DISTANCE;
	}
	else if (pKeyboard->GetPress(DIK_B) == true || pJoypad->GetRightStick(CInputJoypad::JOYKEY_RSTICK_DOWN) == true)	// フカン
	{
		m_posR.y -= ROTATE * DISTANCE;
	}
#endif
}