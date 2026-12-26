//==========================================
// 
// マネージャー処理[manager.h]
// Author : Kajino Hiyori
// 
//==========================================
#ifndef _MANAGER_H_
#define _MANAGER_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "math.h"

//=============================
// マクロ定義
//=============================

//=============================
// クラスの前方宣言
//=============================
class CRenderer;		// レンダラークラス
class CInputKeyboard;	// キーボード入力クラス
class CInputMouse;		// マウス入力クラス
class CInputJoypad;		// ジョイパッド入力クラス
class CTexture;			// テクスチャクラス
class CFileX;			// Xファイルクラス
class CDebugProc;		// デバッグ表示クラス
class CCamera;			// カメラクラス
class CLight;			// ライトクラス
class CActor;			// アクタクラス
class CField;			// フィールドクラス

//=============================
// マネージャークラス定義
//=============================
class CManager
{
public:
	CManager();
	~CManager();
	HRESULT Init(HINSTANCE hInstance, HWND hWnd, BOOL bWindow);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static CRenderer* GetRenderer(void) { return m_pRenderer; }
	static CInputKeyboard* GetInputKeyboard(void) { return m_pKeyboard; }
	static CInputMouse* GetInputMouse(void) { return m_pMouse; }
	static CInputJoypad* GetInputJoypad(void) { return m_pJoypad; }
	static CTexture* GetTexture(void) { return m_pTexture; }
	static CFileX* GetFileX(void) { return m_pFileX; }
	static CDebugProc* GetDebugProc(void) { return m_pDebugProc; }
	static CCamera* GetCamera(void) { return m_pCamera; }
	static CLight* GetLight(void) { return m_pLight; }
	static CActor* GetActor(void) { return m_pActor; }
	static CField* GetField(void) { return m_pField; }
	static bool GetPause(void) { return m_bPause; }
	static bool GetEnableObline(void) { return m_bOnline; }

private:
	void Reload(void);
	static CRenderer* m_pRenderer;		// レンダラーへのポインタ
	static CInputKeyboard* m_pKeyboard;	// キーボード入力へのポインタ
	static CInputMouse* m_pMouse;		// マウス入力へのポインタ
	static CInputJoypad* m_pJoypad;		// ジョイパッド入力へのポインタ
	static CTexture* m_pTexture;		// テクスチャへのポインタ
	static CFileX* m_pFileX;			// Xファイルへのポインタ
	static CDebugProc* m_pDebugProc;	// デバッグ表示へのポインタ
	static CCamera* m_pCamera;			// カメラへのポインタ
	static CLight* m_pLight;			// ライトへのポインタ
	static CActor* m_pActor;			// アクタへのポインタ
	static CField* m_pField;			// フィールドへのポインタ
	static bool m_bPause;		// ポーズ状態の管理
	static bool m_bOnline;		// オンライン状態管理
};

#endif // !_MANAGER_H_

