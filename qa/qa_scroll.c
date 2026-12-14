#include "common.h"
int WINAPI qa_message(HWND,LPCWSTR,LPCWSTR,UINT);
#define MessageBoxW qa_message
#define RegisterHotKey(...) ((void)0)
#define UnregisterHotKey(...) ((void)0)
#define SetTimer(...) (qa_timer())
#define KillTimer(...) ((void)0)
static int qa_timer(void){return 1;}
int fail_window;
static HWND qa_window(void){
    if(fail_window)return NULL;
    return CreateWindowW(L"STATIC",L"QA",WS_POPUP,0,0,100,100,NULL,NULL,GetModuleHandleW(NULL),NULL);
}
#define CreateWindowExW(...) qa_window()
#define ShowWindow(...) ((void)0)
#include "scroll.c"
extern int save_mode, warnings;
int scroll_tests(void){
    L.on=true;
    if(!stitch_start(64,64))return 50;
    L.first=false;
    for(int i=0;i<4096;i++)L.shot.px[i]=0xaabbcc;
    append(0,48);
    int before=warnings;
    save_mode=0;
    long_done(BT_SAVE);
    if(!L.on||L.rows!=48||warnings!=before+1||L.canvas[300]!=0xaabbcc)return 51;
    save_mode=-1;
    long_done(BT_SAVE);
    if(!L.on||L.rows!=48||warnings!=before+1)return 52;
    long_done(BT_OK);
    if(!L.on||L.rows!=48||warnings!=before+2)return 53;
    save_mode=2;
    long_done(BT_SAVE);
    return L.on?54:0;
}
