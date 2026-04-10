// --- 必要ヘッダインクルード
#include <windows.h>    // 標準ヘッダー
#include <d3d9.h>       // DirectX関係のヘッダー
#include <d3dx9.h>      // DirectX関係のヘッダー
#include "Common.h"     // コモンヘッダー
#include "Cube_Block.h" // キューブブロックヘッダー

// --- コンストラクタ
tCube_Block::tCube_Block()
{
    // --- 頂点バッファへのポインタ初期化
    for (int i = 0; i < CUBE_MAX; i++) {
        m_pVB[i] = 0;
    }
    m_create_flg = 0;
}
// --- デストラクタ
tCube_Block::~tCube_Block()
{
    Destroy();
}

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|   Cube_Create
|       キューブ生成
+ -------------------------------------------------------------------------------------------------
|	IN --->	pD3DDevice IDirect3DDevice9 インターフェイスへのポインタ
|   OUT --> int TRUE or FALSE
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
int tCube_Block::Cube_Create(LPDIRECT3DDEVICE9 pD3DDevice)
{
    CUBE_VERTEX* v;

    Destroy();

    // --- デバイスが生成されていなかったら終了
    if (pD3DDevice == 0) { return (FALSE); }

    // --- オブジェクトのVertexBufferを生成
    pD3DDevice->CreateVertexBuffer(
        3 * sizeof(CUBE_VERTEX),
        D3DUSAGE_WRITEONLY,
        CUBE_VERTEX_FVF,
        D3DPOOL_MANAGED,
        &m_pVB[0],
        NULL);

    // --- VertexBufferの中身を埋める (真上から見た状態
    m_pVB[0]->Lock(0, 0, (void**)&v, 0);

    //頂点の位置
    //v[ 0 ].p  = D3DXVECTOR3( -1.0f, 0.0f, -1.0f );
    //v[ 1 ].p  = D3DXVECTOR3(  0.0f,	0.0f,  1.0f );
    //v[ 2 ].p  = D3DXVECTOR3(  1.0f,	0.0f, -1.0f );
    v[0].p = D3DXVECTOR3(-1.0f, 0.0f, -1.0f);
    v[1].p = D3DXVECTOR3(0.0f, 0.0f, 1.0f);
    v[2].p = D3DXVECTOR3(1.0f, 0.0f, -1.0f);
    // 各頂点の色 
    //v[ 0 ].color = D3DXCOLOR( 1.0f, 0.0f, 0.0f, 1.0f );
    //v[ 1 ].color = D3DXCOLOR( 0.0f, 1.0f, 0.0f, 1.0f );
    //v[ 2 ].color = D3DXCOLOR( 0.0f, 0.0f, 1.0f, 1.0f );
    v[0].color = D3DXCOLOR(1.0f, 0.0f, 0.0f, 1.0f);
    v[1].color = D3DXCOLOR(0.0f, 1.0f, 0.0f, 1.0f);
    v[2].color = D3DXCOLOR(0.0f, 0.0f, 1.0f, 1.0f);

    m_pVB[0]->Unlock();

    m_create_flg = 1;	// --- 生成フラグ

    return (TRUE);
}

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|   Cube_Draw
|       キューブ描画
+ -------------------------------------------------------------------------------------------------
|	IN --->	pD3DDevice IDirect3DDevice9 インターフェイスへのポインタ
|   OUT --> NON
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
void tCube_Block::Cube_Draw(LPDIRECT3DDEVICE9 pD3DDevice)
{
    if (pD3DDevice == 0) { return; }
    if (m_create_flg == 0) { return; }

    // --- マトリックス処理
    D3DXMatrixIdentity(&m_world);                   // 何もしないマトリックスの生成
    pD3DDevice->SetTransform(D3DTS_WORLD, &m_world);// マトリックスをレンダリングパイプラインにセット

    pD3DDevice->SetStreamSource(0, m_pVB[0], 0, sizeof(CUBE_VERTEX));// 頂点バッファの設定
    pD3DDevice->SetFVF(CUBE_VERTEX_FVF);                 // 頂点バッファのフォーマットの設定
    pD3DDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 1);// 頂点バッファの描画
}

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|   Destroy
|       初期化、破棄等の処理
+ -------------------------------------------------------------------------------------------------
|	IN --->	NON
|   OUT --> NON
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
void tCube_Block::Destroy()
{
    // --- 頂点バッファの解放
    for (int i = 0; i < CUBE_MAX; i++) {
        SAFE_RELEASE(m_pVB[i]);
    }
}
