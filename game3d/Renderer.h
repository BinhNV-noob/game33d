
// --- レンダラークラスの定義

#ifndef _Renderer_h_
#define _Renderer_h_

#include <d3d9.h>
#include <d3dx9.h>

#include "Common.h"

// --- 依存するクラス
class Scene;
// remodel(S)
class tCube_Block;
// remodel(E)

// --- 外部参照
extern Scene			scene;              // --- シーンオブジェクト
// remodel(S)
extern tCube_Block      cube;               // --- キューブ
// remodel(E)

// --- レンダラークラス
class Renderer
{
public:
	LPDIRECT3D9				m_pD3D;			// IDirect3D9インターフェイスへのポインタ
	LPDIRECT3DDEVICE9		m_pD3DDevice;	// IDirect3DDevice9インターフェイスへのポインタ
	D3DPRESENT_PARAMETERS	m_D3DPP;		// デバイスのプレゼンテーションパラメータ

	Renderer();    // --- デフォルトコンストラクタ
	~Renderer();   // --- デフォルトコンストラクタ

	HRESULT Initialize(HWND hWnd, BOOL isFullScreen, int clientWidth, int clientHeight); // --- レンダラーの初期化
	LPDIRECT3DDEVICE9 GetDevice();                                                         // --- デバイスの提供
	void RenderScene();                                                                    // --- シーンの描画

	void Finalize();   // --- 終了処理
};

#endif //_Renderer_h_
