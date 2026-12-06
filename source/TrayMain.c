/* Windows 11 x64, native Win32, no injection. */
#ifdef _WIN32
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <shellapi.h>
#include <appmodel.h>
#else
typedef unsigned long long U64;
typedef void *HANDLE;
typedef HANDLE HWND; typedef HANDLE HINSTANCE; typedef HANDLE HICON; typedef HANDLE HMENU; typedef HANDLE HHOOK; typedef HANDLE HKEY;
typedef unsigned int UINT; typedef unsigned int DWORD; typedef int BOOL; typedef long long LPARAM; typedef U64 WPARAM; typedef long long LRESULT; typedef unsigned short WCHAR; typedef const WCHAR *LPCWSTR;
#define WINAPI __attribute__((ms_abi))
#define CALLBACK WINAPI
typedef struct { int x,y; } POINT;
typedef struct { int left,top,right,bottom; } RECT;
typedef struct { DWORD cbSize; HWND hWnd; UINT uID; unsigned char guidItem[16]; } NOTIFYICONIDENTIFIER;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD private_; } MSG;
typedef struct { UINT cbSize,style; LRESULT(CALLBACK *lpfnWndProc)(HWND,UINT,WPARAM,LPARAM); int cbClsExtra,cbWndExtra; HINSTANCE hInstance; HICON hIcon; HANDLE hCursor,hbrBackground; LPCWSTR lpszMenuName,lpszClassName; HICON hIconSm; } WNDCLASSEXW;
typedef struct { DWORD cbSize; HWND hWnd; UINT uID,uFlags,uCallbackMessage; HICON hIcon; WCHAR szTip[128]; DWORD dwState,dwStateMask; WCHAR szInfo[256]; UINT uVersion; WCHAR szInfoTitle[64]; DWORD dwInfoFlags; unsigned char guidItem[16]; HICON hBalloonIcon; } NOTIFYICONDATAW;
typedef struct { POINT pt; DWORD mouseData,flags,time; U64 dwExtraInfo; } MSLLHOOKSTRUCT;
#define DECL(ret,name,args) extern ret WINAPI name args;
DECL(HANDLE,GetModuleHandleW,(LPCWSTR))
DECL(HANDLE,CreateMutexW,(void*,BOOL,LPCWSTR))
DECL(DWORD,GetLastError,(void))
DECL(BOOL,CloseHandle,(HANDLE))
DECL(void,ExitProcess,(UINT))
DECL(DWORD,GetModuleFileNameW,(HINSTANCE,WCHAR*,DWORD))
DECL(HANDLE,OpenProcess,(DWORD,BOOL,DWORD))
DECL(int,GetPackageFamilyName,(HANDLE,UINT*,WCHAR*))
DECL(BOOL,QueryFullProcessImageNameW,(HANDLE,DWORD,WCHAR*,DWORD*))
DECL(int,lstrcmpiW,(LPCWSTR,LPCWSTR))
DECL(BOOL,SetProcessDpiAwarenessContext,(HANDLE))
DECL(BOOL,EnumWindows,(BOOL(CALLBACK*)(HWND,LPARAM),LPARAM))
DECL(DWORD,GetWindowThreadProcessId,(HWND,DWORD*))
DECL(BOOL,IsWindow,(HWND))
DECL(BOOL,IsWindowVisible,(HWND))
DECL(BOOL,SetPropW,(HWND,LPCWSTR,HANDLE))
DECL(HANDLE,GetPropW,(HWND,LPCWSTR))
DECL(HANDLE,RemovePropW,(HWND,LPCWSTR))
DECL(BOOL,IsIconic,(HWND))
DECL(HWND,GetWindow,(HWND,UINT))
DECL(BOOL,ShowWindowAsync,(HWND,int))
DECL(BOOL,SetForegroundWindow,(HWND))
DECL(HWND,GetForegroundWindow,(void))
DECL(HWND,WindowFromPoint,(POINT))
DECL(HWND,GetAncestor,(HWND,UINT))
DECL(LRESULT,SendMessageTimeoutW,(HWND,UINT,WPARAM,LPARAM,UINT,UINT,U64*))
DECL(BOOL,PostMessageW,(HWND,UINT,WPARAM,LPARAM))
DECL(HHOOK,SetWindowsHookExW,(int,LRESULT(CALLBACK*)(int,WPARAM,LPARAM),HINSTANCE,DWORD))
DECL(BOOL,UnhookWindowsHookEx,(HHOOK))
DECL(LRESULT,CallNextHookEx,(HHOOK,int,WPARAM,LPARAM))
DECL(unsigned short,RegisterClassExW,(const WNDCLASSEXW*))
DECL(HWND,CreateWindowExW,(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*))
DECL(LRESULT,DefWindowProcW,(HWND,UINT,WPARAM,LPARAM))
DECL(BOOL,DestroyWindow,(HWND))
DECL(void,PostQuitMessage,(int))
DECL(int,GetMessageW,(MSG*,HWND,UINT,UINT))
DECL(BOOL,TranslateMessage,(const MSG*))
DECL(LRESULT,DispatchMessageW,(const MSG*))
DECL(U64,SetTimer,(HWND,U64,UINT,void*))
DECL(BOOL,KillTimer,(HWND,U64))
DECL(HANDLE,LoadCursorW,(HINSTANCE,LPCWSTR))
DECL(HANDLE,SetCursor,(HANDLE))
DECL(BOOL,SetLayeredWindowAttributes,(HWND,DWORD,unsigned char,DWORD))
DECL(long,RegCreateKeyExW,(HKEY,LPCWSTR,DWORD,WCHAR*,DWORD,DWORD,void*,HKEY*,DWORD*))
DECL(long long,GetWindowLongPtrW,(HWND,int))
DECL(long long,SetWindowLongPtrW,(HWND,int,long long))
DECL(HANDLE,LoadImageW,(HINSTANCE,LPCWSTR,UINT,int,int,UINT))
DECL(UINT,GetDpiForWindow,(HWND))
DECL(int,GetSystemMetricsForDpi,(int,UINT))
DECL(HICON,LoadIconW,(HINSTANCE,LPCWSTR))
DECL(HICON,CopyIcon,(HICON))
DECL(BOOL,DestroyIcon,(HICON))
DECL(UINT,ExtractIconExW,(LPCWSTR,int,HICON*,HICON*,UINT))
DECL(UINT,RegisterWindowMessageW,(LPCWSTR))
DECL(HMENU,CreatePopupMenu,(void))
DECL(BOOL,AppendMenuW,(HMENU,UINT,U64,LPCWSTR))
DECL(UINT,TrackPopupMenu,(HMENU,UINT,int,int,int,HWND,void*))
DECL(BOOL,DestroyMenu,(HMENU))
DECL(BOOL,GetCursorPos,(POINT*))
DECL(int,Shell_NotifyIconGetRect,(const NOTIFYICONIDENTIFIER*,RECT*))
DECL(BOOL,SetWindowTextW,(HWND,LPCWSTR))
DECL(BOOL,SetWindowPos,(HWND,HWND,int,int,int,int,UINT))
DECL(BOOL,SystemParametersInfoW,(UINT,UINT,void*,UINT))
DECL(U64,GetTickCount64,(void))
DECL(void,GetSystemTimeAsFileTime,(void*))
DECL(HANDLE,MonitorFromPoint,(POINT,DWORD))
typedef struct { DWORD cbSize; RECT rcMonitor,rcWork; DWORD dwFlags; } MONITORINFO;
DECL(BOOL,GetMonitorInfoW,(HANDLE,MONITORINFO*))
DECL(int,MessageBoxW,(HWND,LPCWSTR,LPCWSTR,UINT))
DECL(HINSTANCE,ShellExecuteW,(HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,int))
DECL(BOOL,Shell_NotifyIconW,(DWORD,NOTIFYICONDATAW*))
DECL(long long,RegOpenKeyExW,(HKEY,LPCWSTR,DWORD,DWORD,HKEY*))
DECL(long long,RegQueryValueExW,(HKEY,LPCWSTR,DWORD*,DWORD*,unsigned char*,DWORD*))
DECL(long long,RegSetValueExW,(HKEY,LPCWSTR,DWORD,DWORD,const unsigned char*,DWORD))
DECL(long long,RegDeleteValueW,(HKEY,LPCWSTR))
DECL(long long,RegCloseKey,(HKEY))
#endif
#ifdef _WIN32
typedef unsigned long long U64;
#endif
#define W(s) ((LPCWSTR)L##s)
#define P(x) ((void*)(U64)(x))
#define TRAYMSG 0x8001
#define HIDEMSG 0x8002
#define WM_CLOSE_ 0x10
static HWND host,hidden,target,pressed;
static DWORD hiddenPid,targetPid;
static HHOOK mouseHook;
static UINT taskbar;
static int closeEnabled=1, minimizeEnabled=1, trayReady=0, cooldown=0, pending=0;
#define MARK W("AppleMusicTrayHelper.Hidden.v1")
static NOTIFYICONDATAW nid;
static HICON musicIcon;
static unsigned iconRetry, launchPending;
static int exitPending;
static HWND closingWindow;
static DWORD closingPid;
static unsigned closingTicks;
static LPCWSTR lastStatus=W("No hide request yet.");
static void zero(void *p, unsigned n){ unsigned char *q=p; while(n--) *q++=0; }
static unsigned len(LPCWSTR s){unsigned n=0;while(s[n])n++;return n;}
static void copy(WCHAR *d,LPCWSTR s,unsigned cap){unsigned i=0;while(i+1<cap&&s[i]){d[i]=s[i];i++;}d[i]=0;}
#include "HoverMedia.h"
#include "HoverCard.h"
static HWND hoverCard;
static U64 hoverSince,hoverRefresh,hoverPaint;
static int hoverActive,hoverShown,hoverAbandoned,menuOpen,menuSuppress,queuedCommand;
static int cardX,cardY,cardH;
static RECT hoverAnchor;
static int emptyReads;
static int fadeAlpha,fadeFrom,fadeTarget;
static U64 fadeStart;
static void fadeTick(void){
 if(!hoverCard)return;U64 elapsed=GetTickCount64()-fadeStart;int t=elapsed>=180?180:(int)elapsed;
 fadeAlpha=fadeFrom+(fadeTarget-fadeFrom)*t/180;SetLayeredWindowAttributes(hoverCard,0,(unsigned char)fadeAlpha,2);
 if(t==180){KillTimer(host,3);if(!fadeTarget)ShowWindowAsync(hoverCard,0);}
}
static void fadeTo(int alpha){if(!hoverCard)return;fadeFrom=fadeAlpha;fadeTarget=alpha;fadeStart=GetTickCount64();SetTimer(host,3,15,0);}
static void openMini(void);
static void restore(void);
static void hide(HWND);
static HWND find(void);
static int onIcon(RECT *r){
 NOTIFYICONIDENTIFIER id; POINT pt;zero(&id,sizeof(id));id.cbSize=sizeof(id);id.hWnd=host;id.uID=1;
 return Shell_NotifyIconGetRect(&id,r)>=0&&GetCursorPos(&pt)&&pt.x>=r->left&&pt.x<r->right&&pt.y>=r->top&&pt.y<r->bottom;
}
static void hideHover(void){
 resetCardButtons();titleScroll=0;hoverActive=hoverShown=0;hoverRefresh=0;
 if(mediaThread)hoverAbandoned=1;
 if(hoverCard&&fadeTarget!=0)fadeTo(0);
 KillTimer(host,2);
}
static void showHover(RECT r,int pending){
 (void)pending;
 if(hoverShown&&!mediaResult.available&&displayMedia.available&&++emptyReads<3)return;
 if(mediaResult.available)emptyReads=0;
 if(!hoverShown||lstrcmpiW(displayMedia.title,mediaResult.title)!=0)titleSince=GetTickCount64();
 unsigned char *d=(unsigned char*)&displayMedia,*src=(unsigned char*)&mediaResult;for(unsigned i=0;i<sizeof(displayMedia);i++)d[i]=src[i];
 if(hoverShown){InvalidateRect(hoverCard,0,0);return;}
 if(!hoverCard){
  WNDCLASSEXW wc;zero(&wc,sizeof(wc));wc.cbSize=sizeof(wc);wc.lpfnWndProc=cardWnd;wc.hCursor=LoadCursorW(0,(LPCWSTR)P(32512));wc.hInstance=GetModuleHandleW(0);wc.lpszClassName=W("AppleMusicTrayCard");
  RegisterClassExW(&wc);
  hoverCard=CreateWindowExW(0x08080088,wc.lpszClassName,W("Apple Music Tray"),0x80000000,0,0,CARD_W,CARD_H,0,0,wc.hInstance,0);
  if(hoverCard){HANDLE region=CreateRoundRectRgn(0,0,CARD_W+1,CARD_H+1,18,18);if(region&&!SetWindowRgn(hoverCard,region,0))DeleteObject(region);}
 }
 if(!hoverCard)return;
 int width=CARD_W,height=CARD_H;
 POINT pt={r.left,r.top}; MONITORINFO mi;zero(&mi,sizeof(mi));mi.cbSize=sizeof(mi);
 RECT bounds={0,0,1920,1080};
 if(GetMonitorInfoW(MonitorFromPoint(pt,2),&mi))bounds=mi.rcWork;
 int x=r.right+8,y=r.top-height-8;
 if(y<bounds.top)y=r.bottom+8;
 if(x<bounds.left)x=bounds.left;if(x+width>bounds.right)x=bounds.right-width;
 if(y+height>bounds.bottom)y=bounds.bottom-height;
 cardX=x;cardY=y;cardH=height;
 HANDLE rr=CreateRoundRectRgn(0,0,width+1,height+1,18,18);if(rr&&!SetWindowRgn(hoverCard,rr,0))DeleteObject(rr);
 SetLayeredWindowAttributes(hoverCard,0,(unsigned char)fadeAlpha,2);
 SetWindowPos(hoverCard,(HWND)P(-1),x,y,width,height,0x50);fadeTo(255);
 InvalidateRect(hoverCard,0,0);
 hoverShown=1;hoverPaint=GetTickCount64();
}
/* Fetch while the 500 ms hover threshold is counting down. Never show
   an intermediate loading/default-color frame for a pending request. */
static void startHoverRead(void){
 if(mediaThread)return;
 hoverAbandoned=0;workerCommand=queuedCommand;queuedCommand=0;
 mediaThread=CreateThread(0,0,readMedia,0,0,0);
}
static void hoverMove(void){
 RECT r;if(menuOpen||menuSuppress||!onIcon(&r))return;
 if(!hoverActive){hoverAnchor=r;emptyReads=0;hoverActive=1;hoverSince=GetTickCount64();hoverRefresh=0;SetTimer(host,2,50,0);startHoverRead();}
}
static void hoverTick(void){
 RECT r=hoverAnchor;POINT pt;GetCursorPos(&pt);
 if(menuOpen||menuSuppress||!hoverActive){hideHover();return;}
 if(!onIcon(&r)){
  r=hoverAnchor;
  /* Keep alive over the popup and the short gap connecting icon to popup. */
  if(!hoverShown||pt.x<(r.left<cardX?r.left:cardX)-12||pt.x>(r.right>cardX+CARD_W?r.right:cardX+CARD_W)+12||pt.y<cardY-12||pt.y>r.bottom+12){hideHover();return;}
 }
 U64 now=GetTickCount64();
 if(mediaThread&&hoverAbandoned&&WaitForSingleObject(mediaThread,0)==0){CloseHandle(mediaThread);mediaThread=0;startHoverRead();}
 if(now-hoverSince<500)return;
 if(mediaThread&&WaitForSingleObject(mediaThread,0)==0){
  CloseHandle(mediaThread);mediaThread=0;
  if(!hoverAbandoned){showHover(r,0);hoverRefresh=now;}
 }
 if(hoverShown){
  int hit=buttonAt(pt.x-cardX,pt.y-cardY);
  if(hit!=hotButton){hotButton=hit; if(hit<0)pressedButton=-1;InvalidateRect(hoverCard,0,0);}
  if(flashButton>=0){if(now-flashAt>=180)flashButton=-1;InvalidateRect(hoverCard,0,0);}
 }
 if(hoverShown&&titleScroll)InvalidateRect(hoverCard,0,0);
 if(hoverShown&&displayMedia.status==4&&now-hoverPaint>=200){InvalidateRect(hoverCard,0,0);hoverPaint=now;}
 if(!mediaThread&&(queuedCommand||!hoverRefresh||now-hoverRefresh>=1500)){
  startHoverRead();
  if(!mediaThread){if(!hoverShown){zero(&mediaResult,sizeof(mediaResult));showHover(r,0);}hoverRefresh=now;}
 }
}
static void cardAction(int action){
 if(menuOpen||!hoverShown||!displayMedia.available)return;

 if(action==99){hideHover();openMini();return;}
 queuedCommand=action;if(!mediaThread)startHoverRead();
}
static DWORD pidof(HWND w){DWORD p=0;GetWindowThreadProcessId(w,&p);return p;}
static int apple(HWND w){
 DWORD p=pidof(w),n=256,m=1024; WCHAR family[256],path[1024]; unsigned i;
 if(!p||!IsWindow(w)||GetWindow(w,4))return 0;
 HANDLE h=OpenProcess(0x1000,0,p); if(!h)return 0;
 int ok=0;
 if(GetPackageFamilyName(h,&n,family)==0 && lstrcmpiW(family,W("AppleInc.AppleMusicWin_nzyj5cx40ttqa"))==0
 && QueryFullProcessImageNameW(h,0,path,&m)){
 i=m;while(i&&path[i-1]!='\\')i--;
 ok=lstrcmpiW(path+i,W("AppleMusic.exe"))==0;
 }
 CloseHandle(h);return ok;
}
#include "MiniPlayer.h"
static BOOL CALLBACK scan(HWND w,LPARAM unused){
 (void)unused;
 if((IsWindowVisible(w)||GetPropW(w,MARK))&&apple(w)&&!isMini(w)){target=w;targetPid=pidof(w);return 0;}return 1;
}
static HWND find(void){
 if(hidden&&IsWindow(hidden)&&pidof(hidden)==hiddenPid&&apple(hidden))return hidden;
 hidden=0; hiddenPid=0;
 if(target&&IsWindow(target)&&pidof(target)==targetPid&&IsWindowVisible(target)&&apple(target))return target;
 target=0; targetPid=0;
 HWND f=GetForegroundWindow(); if(f&&apple(f)&&!isMini(f)){target=f;targetPid=pidof(f);return f;}
 EnumWindows(scan,0);if(target&&GetPropW(target,MARK)){hidden=target;hiddenPid=targetPid;}return target;
}
static void hide(HWND w){
 if(!trayReady){lastStatus=W("Tray icon unavailable.");return;}
 if(!w||!apple(w)){lastStatus=W("No matching Apple Music window.");return;}
 if(!IsWindowVisible(w)){lastStatus=W("Window already hidden.");return;}
 if(hidden&&hidden!=w)return;
 if(!SetPropW(w,MARK,P(1))){lastStatus=W("SetPropW failed; window not hidden for recovery safety.");return;}
 hidden=w;hiddenPid=pidof(w);pending=4;
 if(!ShowWindowAsync(w,0)){RemovePropW(w,MARK);hidden=0;hiddenPid=0;lastStatus=W("ShowWindowAsync failed.");}else lastStatus=W("Hide requested; waiting for window visibility update.");
}
static void restore(void){
 HWND w=find(); if(!w)return;
 hidden=0;hiddenPid=0;pending=0;cooldown=5;
 if(ShowWindowAsync(w,9))RemovePropW(w,MARK);
 SetForegroundWindow(w);
}
static void launchmusic(void){
 if(find()||launchPending)return;
 HINSTANCE result=ShellExecuteW(host,W("open"),W("explorer.exe"),
   W("shell:AppsFolder\\AppleInc.AppleMusicWin_nzyj5cx40ttqa!App"),0,1);
 if((U64)result>32){launchPending=45;lastStatus=W("Apple Music launch requested.");}
 else{lastStatus=W("Apple Music launch failed.");MessageBoxW(host,W("Cannot launch Apple Music. Check that the Microsoft Store app is installed."),W("Apple Music Tray"),0x30);}
}
static void toggle(void){
 HWND w=find();
 if(!w){launchmusic();return;}
 if(w==hidden||!IsWindowVisible(w)||IsIconic(w))restore();
 else hide(w);
}
static int exitmusic(void){
 HWND w=find(); if(!w){if(!miniValid())EnumWindows(scanMini,0);w=miniValid()?miniWindow:0;} if(!w)return 1;
 if(!isMini(w))restore();
 if(PostMessageW(w,WM_CLOSE_,0,0))return 1;
 MessageBoxW(host,W("Apple Music could not be closed. Please close it manually."),W("Apple Music Tray"),0x30);
 return 0;
}
static void exitboth(void){
 unmaskMain(0);
 if(!find()&&launchPending){exitPending=1;return;}
 if(closingWindow)return;
 restoreMiniTop();restoreMiniTab();
 HWND w=find();
 if(!w){if(!miniValid())EnumWindows(scanMini,0);w=miniValid()?miniWindow:0;}
 if(!w){DestroyWindow(host);return;}
 launchPending=0;exitPending=0;
 if(exitmusic()){closingWindow=w;closingPid=pidof(w);closingTicks=30;}
}
static int hitclose(HWND w,POINT pt){
 U64 result=0;LPARAM lp=(LPARAM)((unsigned short)pt.x|((DWORD)(unsigned short)pt.y<<16));
 return SendMessageTimeoutW(w,0x84,0,lp,2,25,&result)&&result==20;
}
static LRESULT CALLBACK mouse(int code,WPARAM msg,LPARAM lp){
 if(code==0&&closeEnabled&&trayReady){
 MSLLHOOKSTRUCT *s=(MSLLHOOKSTRUCT*)lp;
 if(msg==0x201){
   pressed=0;
   HWND w=GetAncestor(WindowFromPoint(s->pt),2);
   if(w&&w==target&&!isMini(w)&&pidof(w)==targetPid&&hitclose(w,s->pt)){pressed=w;return 1;}
 } else if(msg==0x202&&pressed){
   HWND w=pressed;pressed=0;
   if(IsWindow(w)&&w==GetAncestor(WindowFromPoint(s->pt),2)&&hitclose(w,s->pt))PostMessageW(host,HIDEMSG,(WPARAM)w,0);
   return 1;
 }
 }
 return CallNextHookEx(mouseHook,code,msg,lp);
}
static int startup(int set){
 HKEY k; LPCWSTR key=W("Software\\Microsoft\\Windows\\CurrentVersion\\Run"), name=W("AppleMusicTray");
 if(RegOpenKeyExW((HKEY)(U64)0xffffffff80000001ULL,key,0,set<0?1:3,&k)!=0)return -1;
 WCHAR path[512],quoted[516],old[516];DWORD typ=0,n=sizeof(old);
 DWORD l=GetModuleFileNameW(0,path,512);int r=-1;
 if(l&&l<512){
 quoted[0]='"';copy(quoted+1,path,513);quoted[l+1]='"';quoted[l+2]=0;
 if(set<0)r=RegQueryValueExW(k,name,0,&typ,(unsigned char*)old,&n)==0&&typ==1&&n>=2&&n<=sizeof(old)&&old[n/2-1]==0&&lstrcmpiW(old,quoted)==0;
 else if(set)r=RegSetValueExW(k,name,0,1,(unsigned char*)quoted,(l+3)*2)==0?1:-1;
 else r=RegDeleteValueW(k,name)==0?0:-1;
 }
 RegCloseKey(k);return r;
}
/* Acquire the installed application's own icon without copying or modifying its files. */
static HICON ownedTrayIcon;
static void addtray(void){
 HICON old=ownedTrayIcon;UINT dpi=GetDpiForWindow(host);if(!dpi)dpi=96;int sz=GetSystemMetricsForDpi(49,dpi);if(sz<16)sz=16;
 ownedTrayIcon=(HICON)LoadImageW(GetModuleHandleW(0),(LPCWSTR)P(1),1,sz,sz,0);
 zero(&nid,sizeof(nid));nid.cbSize=sizeof(nid);nid.hWnd=host;nid.uID=1;nid.uFlags=3;nid.uCallbackMessage=TRAYMSG;nid.hIcon=ownedTrayIcon;if(!nid.hIcon)nid.hIcon=LoadIconW(GetModuleHandleW(0),(LPCWSTR)P(1));if(!nid.hIcon)nid.hIcon=LoadIconW(0,(LPCWSTR)P(32512));copy(nid.szTip,W("Apple Music Tray"),128);
 trayReady=Shell_NotifyIconW(0,&nid);if(old)DestroyIcon(old);
 if(!trayReady&&hidden)restore();
}
static void menu(void){
 menuOpen=menuSuppress=1;hideHover();HMENU m=CreatePopupMenu();POINT pt;GetCursorPos(&pt);
 AppendMenuW(m,0,1,W("Restore Apple Music"));
 AppendMenuW(m,0,2,W("Hide Apple Music"));
 AppendMenuW(m,0x800,0,0);
 AppendMenuW(m,minimizeEnabled?8:0,3,W("Minimize to tray"));
 AppendMenuW(m,(closeEnabled?8:0)|(mouseHook?0:1),4,W("Close button to tray"));
 AppendMenuW(m,0x800,0,0);
 AppendMenuW(m,startup(-1)==1?8:0,5,W("Start with Windows"));
 AppendMenuW(m,miniAlwaysTop?8:0,6,W("MiniPlayer Always on Top"));
 AppendMenuW(m,0x800,0,0);
 AppendMenuW(m,0,7,W("Exit Apple Music"));
 SetForegroundWindow(host);UINT c=TrackPopupMenu(m,0x102,pt.x,pt.y,0,host,0);DestroyMenu(m);menuOpen=0;PostMessageW(host,0,0,0);
 switch(c){case 1:restore();break;case 2:hide(find());break;case 3:minimizeEnabled=!minimizeEnabled;break;case 4:closeEnabled=!closeEnabled;break;case 5:if(startup(startup(-1)!=1)<0)MessageBoxW(host,W("Unable to update startup setting."),W("Apple Music Tray"),0x30);break;case 6:miniAlwaysTop=!miniAlwaysTop;saveMiniTop();if(miniAlwaysTop)ensureMiniTop();else restoreMiniTop();break;case 7:exitboth();break;}
}
static LRESULT CALLBACK wnd(HWND w,UINT msg,WPARAM wp,LPARAM lp){
 (void)wp;
 if(taskbar&&msg==taskbar){miniTabHidden=0;hideHover();addtray();return 0;}
 switch(msg){
 case TRAYMSG: if(lp==0x200)hoverMove();else if(lp==0x203){hideHover();toggle();}else if(lp==0x204){menuSuppress=1;hideHover();}else if(lp==0x205||lp==0x7b){hideHover();menu();}return 0;
 case 0x8003:DestroyWindow(host);return 0;
 case HIDEMSG:hide((HWND)wp);return 0;
 case 0x113:if(wp==4){miniTick();return 0;}if(wp==3){fadeTick();return 0;}if(wp==1&&!hoverActive){if(mediaThread&&WaitForSingleObject(mediaThread,0)==0){CloseHandle(mediaThread);mediaThread=0;}if(!mediaThread&&queuedCommand)startHoverRead();}
 if(wp==1&&!miniWait&&!closingWindow)miniTick();
 if(wp==1&&menuSuppress&&!menuOpen){RECT rr;if(!onIcon(&rr))menuSuppress=0;}if(wp==2){hoverTick();return 0;}if(closingWindow){
 if(!IsWindow(closingWindow)||pidof(closingWindow)!=closingPid){closingWindow=0;exitboth();return 0;}
 if(closingTicks&&!--closingTicks){closingWindow=0;MessageBoxW(host,W("Apple Music is still open. Close it normally, then choose Exit again."),W("Apple Music Tray"),0x30);}
 return 0;
 }if(launchPending){if(find())launchPending=0;else launchPending--;}if(exitPending&&(!launchPending||find())){exitPending=0;exitboth();return 0;}if(!trayReady){addtray();return 0;}if(cooldown)cooldown--;if(pending)pending--;if(!pending&&hidden&&IsWindow(hidden)&&pidof(hidden)==hiddenPid){if(IsWindowVisible(hidden)){lastStatus=W("Window still visible after hide request.");RemovePropW(hidden,MARK);hidden=0;hiddenPid=0;}else lastStatus=W("Window successfully hidden.");} { HWND a=find();if(a&&!cooldown&&minimizeEnabled&&IsIconic(a)&&IsWindowVisible(a))hide(a); }return 0;
 case WM_CLOSE_:exitboth();return 0;
 case 2:unmaskMain(0);restoreMiniTop();restoreMiniTab();hideHover();KillTimer(w,3);if(hoverCard)DestroyWindow(hoverCard);if(mediaThread)CloseHandle(mediaThread);KillTimer(w,1);if(hidden)restore();if(mouseHook)UnhookWindowsHookEx(mouseHook);if(trayReady)Shell_NotifyIconW(2,&nid);if(ownedTrayIcon)DestroyIcon(ownedTrayIcon);PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(w,msg,wp,lp);
}
#ifdef _WIN32
int WINAPI WinMain(HINSTANCE instance,HINSTANCE previous,LPSTR command,int show){
 (void)instance;(void)previous;(void)command;(void)show;
#else
void WINAPI mainCRTStartup(void){
#endif
 SetProcessDpiAwarenessContext(P(0xfffffffffffffffcULL));
 HANDLE mutex=CreateMutexW(0,0,W("Local\\AppleMusicTray-v1"));
 if(!mutex||GetLastError()==183){if(mutex)CloseHandle(mutex);ExitProcess(0);}
 HINSTANCE h=GetModuleHandleW(0);WNDCLASSEXW wc;MSG msg;
 zero(&wc,sizeof(wc));wc.cbSize=sizeof(wc);wc.lpfnWndProc=wnd;wc.hInstance=h;wc.lpszClassName=W("AppleMusicTrayHelper");
 taskbar=RegisterWindowMessageW(W("TaskbarCreated"));
 if(!RegisterClassExW(&wc))ExitProcess(1);
 host=CreateWindowExW(0x80,wc.lpszClassName,W("Apple Music Tray"),0,0,0,0,0,0,0,h,0);
 if(!host)ExitProcess(2);
 loadMiniTop();addtray();if(!trayReady){MessageBoxW(0,W("Could not create tray icon."),W("Apple Music Tray"),0x10);ExitProcess(3);}
 mouseHook=SetWindowsHookExW(14,mouse,h,0);
 if(!mouseHook)closeEnabled=0;
 if(!SetTimer(host,1,350,0)){DestroyWindow(host);ExitProcess(4);}
 launchmusic();
 while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 CloseHandle(mutex);ExitProcess(0);
}
