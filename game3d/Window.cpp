/* **********************************************************************************************

	Window.cpp
		アプリケーション(ウィンドウ)の実装

	メモ・コマンドラインパラメータに/fをつけるとフルスクリーン表示
 ********************************************************************************************* */

 // --- 必要なヘッダーをインクルード
#include <windows.h>

#include "Renderer.h"
#include "Scene.h"
// remodel(S)
#include "Cube_Block.h"
// remodel(E)

#define CLIENT_WIDTH	600	// --- クライアント領域のデフォルトの幅, フルスクリーンの場合は水平方向解像度
#define	CLIENT_HEIGHT	600	// --- クライアント領域のデフォルトの高さ, フルスクリーンの場合は垂直方向解像度
#define WINDOW_NAME		"Cube"	// ウィンドウ名
//#define WINDOW_NAME		L"Cube"	// ウィンドウ名

// --- メッセージ処理関数プロトタイプ宣言
LRESULT CALLBACK WindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// --- クラス or 構造体宣言
Renderer        renderer;	        // --- レンダラーオブジェクト
Scene	        scene;              // --- シーンオブジェクト

// remodel(S)
tCube_Block     cube;               // --- キューブ
// remodel(E)

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|
|   WinMain
|       アプリケーションのエントリポイント
+ -------------------------------------------------------------------------------------------------
|	IN --->	hInstance     --> 現在のインスタンスのハンドル
|		    hPrevInstance --> 以前のインスタンスのハンドル
|		    lpCmdLine	  --> コマンドラインパラメータ
|		    nCmdShow	  --> ウィンドウの表示状態
|
|   OUT --> int 成功したら0以外の値
|
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
	int i;

	// --- フルスクリーンにするかどうかの判定
	// --- コマンドラインに/fか/Fが設定されていたらフルスクリーンにする
	BOOL isFullScreen = FALSE;

	for (i = 0; i < nCmdShow; i++)
	{
		if (_stricmp((char*)&lpCmdLine[i], "/f") == 0) // --- コマンドラインに/fを発見
		{
			isFullScreen = TRUE;	 // --- フラグをTRUEに設定
			break;
		}
	}

	char    clsName[] = "Cube";	// --- ウィンドウクラス名
//	wchar_t    clsName[] = L"Cube";	// --- ウィンドウクラス名
	HWND	hWnd;
	MSG		msg;

	// --- ウィンドウクラスの初期化
	WNDCLASSEX	wcex =
	{
		sizeof(WNDCLASSEX),			// --- この構造体のサイズ
		NULL,							// --- ウインドウのスタイル(default)
		WindowProc,						// --- メッセージ処理関数の登録
		0,								// --- 通常は使わないので常に0
		0,								// --- 通常は使わないので常に0
		hInstance,						// --- インスタンスへのハンドル
		NULL,							// --- アイコン（なし）
		LoadCursor(NULL, IDC_ARROW),	// --- カーソルの形
		NULL, NULL,						// --- 背景なし、メニューなし
		clsName,						// --- クラス名の指定
		NULL							// --- 小アイコン（なし）
	};

	// --- ウィンドウクラスの登録
	if (RegisterClassEx(&wcex) == 0) { return (0); }	// 登録失敗 

	// --- ウィンドウの作成
	if (isFullScreen) // --- フルスクリーン
	{
		int sw;
		int sh;
		// --- 画面全体の幅と高さを取得
		sw = GetSystemMetrics(SM_CXSCREEN);
		sh = GetSystemMetrics(SM_CYSCREEN);

		hWnd = CreateWindow(
			clsName, 				// --- 登録されているクラス名
			WINDOW_NAME, 			// --- ウインドウ名
			WS_POPUP,				// --- ウインドウスタイル（ポップアップウインドウを作成）
			0, 						// --- ウインドウの横方向の位置
			0, 						// --- ウインドウの縦方向の位置
			CLIENT_WIDTH, 			// --- ウインドウの幅
			CLIENT_HEIGHT,			// --- ウインドウの高さ
			NULL,					// --- 親ウインドウのハンドル（省略）
			NULL,					// --- メニューや子ウインドウのハンドル
			hInstance, 				// --- アプリケーションインスタンスのハンドル
			NULL					// --- ウインドウの作成データ
		);
	}
	else   // --- ウィンドウモード
	{
		hWnd = CreateWindow(clsName,
			WINDOW_NAME,
			WS_OVERLAPPEDWINDOW,
			300, 256,                       // --- 見やすい位置に変えておく 
			CW_USEDEFAULT, CW_USEDEFAULT,
			NULL, NULL, hInstance, NULL);

		// --- ウィンドウサイズを再設定する
		RECT rect;
		int ww, wh;
		int cw, ch;

		// --- クライアント領域の外の幅を計算
		GetClientRect(hWnd, &rect);	// --- クライアント部分のサイズの取得
		cw = rect.right - rect.left;	// --- クライアント領域外の横幅を計算
		ch = rect.bottom - rect.top;	// --- クライアント領域外の縦幅を計算

		// --- ウインドウ全体の横幅の幅を計算
		GetWindowRect(hWnd, &rect);		// --- ウインドウ全体のサイズ取得
		ww = rect.right - rect.left;	// --- ウインドウ全体の幅の横幅を計算
		wh = rect.bottom - rect.top;	// --- ウインドウ全体の幅の縦幅を計算
		ww = ww - cw;					// --- クライアント領域以外に必要な幅
		wh = wh - ch;					// --- クライアント領域以外に必要な高さ

		// --- ウィンドウサイズの再計算
		ww = CLIENT_WIDTH + ww;			// --- 必要なウインドウの幅
		wh = CLIENT_HEIGHT + wh;		// --- 必要なウインドウの高さ

		// --- ウインドウサイズの再設定
		SetWindowPos(hWnd, HWND_TOP, 0, 0, ww, wh, SWP_NOMOVE);
	}

	// --- ウィンドウの表示
	ShowWindow(hWnd, nCmdShow);

	// --- WM_PAINTが呼ばれないようにする
	ValidateRect(hWnd, 0);

	// --- レンダラーの初期化
	HRESULT hr = renderer.Initialize(hWnd, isFullScreen, CLIENT_WIDTH, CLIENT_HEIGHT);
	if (FAILED(hr)) { return 0; } // 初期化失敗

	// --- シーン生成
	if (FAILED(scene.Create(renderer.GetDevice()))) { return 0; } // シーンの生成

	// remodel(S)
	// --- キューブの生成
	cube.Cube_Create(renderer.GetDevice());
	// remodel(E)

	// --- メッセージ処理および描画ループ
	while (TRUE) {
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) {    // --- PostQuitMessage( )が呼ばれた
				break;	// --- ループの終了
			}
			else {
				// --- メッセージの翻訳とディスパッチ
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else { 	// --- 処理するメッセージが無いときは描画を行う
			// --- ウィンドウが見えている時だけ描画するための処理
			WINDOWPLACEMENT wndpl;
			wndpl.length = sizeof(WINDOWPLACEMENT);
			GetWindowPlacement(hWnd, &wndpl);	// --- ウインドウの状態を取得
			if ((wndpl.showCmd != SW_HIDE) &&
				(wndpl.showCmd != SW_MINIMIZE) &&
				(wndpl.showCmd != SW_SHOWMINIMIZED) &&
				(wndpl.showCmd != SW_SHOWMINNOACTIVE)) {
				// --- ここに独自の処理を記述

				// --- 描画処理の実行
				renderer.RenderScene();
			}
		}

		// --- OSに制御を明け渡すためのスリープ
		Sleep(1);
	}

	return ((int)msg.wParam);
}

/* _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
|
|   WindowProc
|       メッセージ処理用コールバック関数
+ -------------------------------------------------------------------------------------------------
|	IN ---> hWnd	: ウィンドウハンドル
|		    msg		: メッセージ
|		    wParam	: メッセージの最初のパラメータ
|		    lParam	: メッセージの2番目のパラメータ
|
|   OUT --> メッセージ処理結果
|
+ _/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/ */
LRESULT CALLBACK WindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	/* -----------------------------------------
	|   メッセージ分岐
	+ --------------------------------------- */
	switch (msg)
	{
		/* -----------------------------------------
		|   ウィンドウクローズメッセージ処理
		+ --------------------------------------- */
	case WM_CLOSE:
		PostQuitMessage(0);		                            // アプリケーションを終了する
		break;

		/* -----------------------------------------
		|   キーメッセージ処理
		+ --------------------------------------- */
	case WM_KEYDOWN:
		if (wParam == VK_ESCAPE) { PostQuitMessage(0); }	// エスケープが押されたら終了
		break;


		/* -----------------------------------------
		|   デフォルト処理
		+ --------------------------------------- */
	default:
		return (DefWindowProc(hWnd, msg, wParam, lParam));
	}

	return (0);
}
