//
// Common.h
// 共通で使用するマクロや定数の定義
//

#ifndef _Common_h_
#define _Common_h_

#include <windows.h>
#include <stdio.h> //for sprintf

// メモリの解放
#define SAFE_DELETE(p)  { if(p) { delete (p);     (p)=NULL; } }

// 参照カウンタのデクリメント
#define SAFE_RELEASE(p) { if(p) { (p)->Release(); (p)=NULL; } }


#endif // _Common_h_