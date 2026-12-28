//========================================================
// 
// ツール情報処理[toolmanager.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _TOOL_MANAGER_H_
#define	_TOOL_MANAGER_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CActor;			// アクタクラス
class CField;			// フィールドクラス

//=============================
// ツール情報クラス
//=============================
class CToolManager
{
public:
	CToolManager();
	~CToolManager();
	HRESULT Init(const char* pFileName);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static CActor* m_pActor;	// アクタ情報
	static CField* m_pField;	// フィールド情報
};
#endif