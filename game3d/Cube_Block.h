
// --- キューブクラスの定義

#ifndef _Cube_Block_H_
#define _Cube_Block_H_

#define CUBE_MAX 6     // --- 立方体は全6面

// --- 頂点バッファの構造体
typedef struct
{
    D3DXVECTOR3 p;		// 位置
    DWORD		color;	// 色
}CUBE_VERTEX;

// 頂点バッファーのフォーマットの定義
#define CUBE_VERTEX_FVF ( D3DFVF_XYZ | D3DFVF_DIFFUSE )

// --- キューブブロッククラス
class tCube_Block
{
public:
    // --- メンバ変数
    LPDIRECT3DVERTEXBUFFER9	m_pVB[CUBE_MAX];		// 頂点バッファへのポインタ
    D3DXMATRIX	            m_world;	                // モデルの配置
    int						m_create_flg;				// 生成フラグ

    // --- メンバ関数
    tCube_Block();         // コンストラクタ
    ~tCube_Block();        // デストラクタ

    int		Cube_Create(LPDIRECT3DDEVICE9 pD3DDevice);       // --- キューブ生成
    void    Cube_Draw(LPDIRECT3DDEVICE9 pD3DDevice);       // --- キューブ描画
    void    Destroy();                                    // --- 初期化、破棄等の処理
};

#endif //_Cube_Block_H_
