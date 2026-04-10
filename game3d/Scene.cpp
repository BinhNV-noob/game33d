// --- 必要ヘッダーインクルード
#include <windows.h>
#include <mmsystem.h>   // for timeGetTime()

#include "Scene.h"

#ifdef _DEBUG
#include <stdio.h>      // for sprintf
#endif

// --- デフォルトコンストラクタ
Scene::Scene() {
}

// --- デストラクタ
Scene::~Scene() {
}

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|
|   Create
|       シーンの生成
+ -------------------------------------------------------------------------------------------------
|	IN --->	pD3DDevice IDirect3DDevice9 インターフェイスへのポインタ
|   OUT --> HRESULT --> 結果
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
HRESULT Scene::Create(LPDIRECT3DDEVICE9 pD3DDevice)
{
	if (pD3DDevice == 0) { return (E_FAIL); }

	//--------------------------------------
	// レンダリングステートパラメータの設定
	//--------------------------------------
	// 両面描画モードの指定
	pD3DDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	// Ｚ比較を行なう
	pD3DDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
	// ディザリングを行なう（高品質描画）
	pD3DDevice->SetRenderState(D3DRS_DITHERENABLE, TRUE);
	// ノーライティングモード 	
	pD3DDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// ビューイング行列の初期化
	D3DXMatrixIdentity(&m_view);

	D3DXVECTOR3 vEyePt(0.0f, 10.0f, 0.0f);
	D3DXVECTOR3 vLookatPt(0.0f, 0.0f, 0.0f);
	D3DXVECTOR3 vUpVec(0.0f, 1.0f, 0.0f);

	D3DXMatrixLookAtLH(&m_view, &vEyePt, &vLookatPt, &vUpVec);
	return (S_OK);
}

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|
|   Transform
|       座標変換を行う
+ -------------------------------------------------------------------------------------------------
|	IN --->	pD3DDevice IDirect3DDevice9 インターフェイスへのポインタ
|   OUT --> NON
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
void Scene::Transform(LPDIRECT3DDEVICE9 pD3DDevice)
{
	if (pD3DDevice == 0) { return; }

	// --- ビューポートの取得
	D3DVIEWPORT9    vp;
	if (FAILED(pD3DDevice->GetViewport(&vp))) { return; }

	// --- アスペクト比の計算
	float aspect;
	aspect = (float)vp.Width / (float)vp.Height;

	// --- 射影行列の初期化
	D3DXMatrixIdentity(&m_proj);
	D3DXMatrixPerspectiveFovLH(&m_proj, D3DXToRadian(45.0f), aspect, 1.0f, 1000.0f);

	// --- 射影行列の設定
	pD3DDevice->SetTransform(D3DTS_PROJECTION, &m_proj);

	// --- カメラの設定 - 真下を向いている状態
	D3DXMatrixIdentity(&m_view);

	D3DXVECTOR3 vEyePt(0.0f, 5.0f, 0.0f);
	D3DXVECTOR3 vLookatPt(0.0f, 0.0f, 0.0f);
	D3DXVECTOR3 vUpVec(0.0f, 0.0f, 1.0f);

	D3DXMatrixLookAtLH(&m_view, &vEyePt, &vLookatPt, &vUpVec);

	pD3DDevice->SetTransform(D3DTS_VIEW, &m_view);
}

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|
|   Draw
|       描画
+ -------------------------------------------------------------------------------------------------
|	IN --->	pD3DDevice IDirect3DDevice9 インターフェイスへのポインタ
|   OUT --> NON
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
void Scene::Draw(LPDIRECT3DDEVICE9 pD3DDevice)
{
	if (pD3DDevice == 0) { return; }

	// 座標変換（カメラの設定など）
	Transform(pD3DDevice);


}

