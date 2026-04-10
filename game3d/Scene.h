
// --- シーンクラスの定義

#ifndef _Scene_h_
#define _Scene_h_

#include <d3d9.h>
#include <d3dx9.h>
#include "Common.h"


// --- シーンクラス
class Scene
{
public:
    // --- メンバ変数
    D3DXMATRIX m_proj;		// 射影行列
    D3DXMATRIX m_view;		// ビューイング行列

    // --- メンバ関数
    Scene();    // コンストラクタ
    ~Scene();   // デストラクタ

    HRESULT Create(LPDIRECT3DDEVICE9 pD3DDevice);    // --- シーンの生成
    void    Transform(LPDIRECT3DDEVICE9 pD3DDevice);    // --- 座標変換を行う
    void	Draw(LPDIRECT3DDEVICE9 pD3DDevice);    // --- 描画関係   
};

#endif // _Scene_h_
// --- シーンクラスの定義

#ifndef _Scene_h_
#define _Scene_h_

#include <d3d9.h>
#include <d3dx9.h>
#include "Common.h"


// --- シーンクラス
class Scene
{
public:
    // --- メンバ変数
    D3DXMATRIX m_proj;		// 射影行列
    D3DXMATRIX m_view;		// ビューイング行列

    // --- メンバ関数
    Scene();    // コンストラクタ
    ~Scene();   // デストラクタ

    HRESULT Create(LPDIRECT3DDEVICE9 pD3DDevice);    // --- シーンの生成
    void    Transform(LPDIRECT3DDEVICE9 pD3DDevice);    // --- 座標変換を行う
    void	Draw(LPDIRECT3DDEVICE9 pD3DDevice);    // --- 描画関係   
};

#endif // _Scene_h_