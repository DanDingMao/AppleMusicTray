/* Native keyboard shortcut + documented taskbar COM. No injection. */
#ifndef _WIN32
DECL(int,GetWindowTextW,(HWND,WCHAR*,int))
DECL(int,CoInitializeEx,(void*,DWORD))
DECL(void,CoUninitialize,(void))
typedef struct { DWORD type,pad; unsigned short vk,scan; DWORD flags,time,padding; U64 extra; unsigned char tail[8]; } MiniInput;
DECL(UINT,SendInput,(UINT,MiniInput*,int))
#else
typedef INPUT MiniInput;
#endif
#ifndef _WIN32
DECL(void,SysFreeString,(WCHAR*))
#endif
static int miniAlwaysTop=1;
static void loadMiniTop(void){
 HKEY k;DWORD v=1,n=4,type=0;
 if(!RegOpenKeyExW((HKEY)(U64)0xffffffff80000001ULL,W("Software\\AppleMusicTray"),0,1,&k)){
  if(!RegQueryValueExW(k,W("MiniAlwaysTop"),0,&type,(unsigned char*)&v,&n)&&type==4&&n==4)miniAlwaysTop=v!=0;
  RegCloseKey(k);
 }
}
static void saveMiniTop(void){
 HKEY k;DWORD v=miniAlwaysTop;
 if(!RegCreateKeyExW((HKEY)(U64)0xffffffff80000001ULL,W("Software\\AppleMusicTray"),0,0,0,2,0,&k,0)){
  RegSetValueExW(k,W("MiniAlwaysTop"),0,4,(unsigned char*)&v,4);RegCloseKey(k);
 }
}
static HWND miniWindow;
static DWORD miniPid;
static int miniTabHidden,miniWait,miniKeySent,miniTopOwned;
static int miniMasked,miniWasHidden,miniHideRequested;
static HWND miniMain;
static DWORD miniMainPid;
static const MediaGuid taskbarClass={0x56fdf344,0xfd6d,0x11d0,{0x95,0x8a,0x00,0x60,0x97,0xc9,0xa0,0x90}};
static const MediaGuid taskbarId={0x56fdf342,0xfd6d,0x11d0,{0x95,0x8a,0x00,0x60,0x97,0xc9,0xa0,0x90}};
typedef int (WINAPI *TabFn)(void*,HWND);
typedef int (WINAPI *InitFn)(void*);
static int isMini(HWND w){
 WCHAR text[128]={0};if(!w||!GetWindowTextW(w,text,128))return 0;
 return !lstrcmpiW(text,W("MiniPlayer"))||!lstrcmpiW(text,W("Mini Player"))||!lstrcmpiW(text,W("\x8ff7\x4f60\x64ad\x653e\x7a0b\x5e8f"))||!lstrcmpiW(text,W("\x8ff7\x4f60\x64ad\x653e\x5668"))||!lstrcmpiW(text,W("\x8ff7\x4f60\x64ad\x653e\x7a0b\x5f0f"));
}
static int miniValid(void){return miniWindow&&IsWindow(miniWindow)&&pidof(miniWindow)==miniPid&&apple(miniWindow)&&isMini(miniWindow);}
static int taskbarTab(HWND w,int remove){
 void* obj=0;int ok=0;int hr=CoInitializeEx(0,2);
 if(hr<0)return 0;
 if(CoCreateInstance((const void*)&taskbarClass,0,1,(const void*)&taskbarId,&obj)>=0&&obj){
  if(SLOT(obj,3,InitFn)(obj)>=0)ok=SLOT(obj,remove?5:4,TabFn)(obj,w)>=0;
  releaseMedia(obj);
 }CoUninitialize();return ok;
}
static BOOL CALLBACK scanMini(HWND w,LPARAM ignored){
 (void)ignored;if(IsWindowVisible(w)&&apple(w)&&isMini(w)){miniWindow=w;miniPid=pidof(w);return 0;}return 1;
}
static void ensureMiniTop(void){
 if(miniAlwaysTop&&miniValid()&&IsWindowVisible(miniWindow)&&!(GetWindowLongPtrW(miniWindow,-20)&8)){
  if(SetWindowPos(miniWindow,(HWND)P(-1),0,0,0,0,0x13))miniTopOwned=1;
 }
}
static void restoreMiniTop(void){
 if(miniTopOwned&&miniValid())SetWindowPos(miniWindow,(HWND)P(-2),0,0,0,0,0x13);
 miniTopOwned=0;
}
static void restoreMiniTab(void){if(miniTabHidden&&miniValid())taskbarTab(miniWindow,0);miniTabHidden=0;}
/* Single shortcut path; temporarily mask only a previously hidden main window.
   No UIA traversal or synthetic background key messages. */
static int mainValid(void){return miniMain&&IsWindow(miniMain)&&pidof(miniMain)==miniMainPid&&apple(miniMain);}
static void unmaskMain(int success){
 if(miniMasked&&mainValid()){
  (void)success;
  SetLayeredWindowAttributes(miniMain,0,255,2);
  SetWindowLongPtrW(miniMain,-20,GetWindowLongPtrW(miniMain,-20)&~0x80000LL);
 }
 miniMasked=0;miniWait=0;KillTimer(host,4);
}
static void miniTick(void){
 if(miniWindow&&!miniValid()){miniWindow=0;miniTabHidden=0;miniTopOwned=0;}
 if(!miniWindow)EnumWindows(scanMini,0);
 if(miniWindow&&IsWindowVisible(miniWindow)&&!miniTabHidden)miniTabHidden=taskbarTab(miniWindow,1);
 ensureMiniTop();
 if(!miniWait)return;
 if(miniWindow&&IsWindowVisible(miniWindow)){
  if(miniWasHidden&&mainValid()&&IsWindowVisible(miniMain)){
   if(!miniHideRequested){hide(miniMain);miniHideRequested=1;}
   if(--miniWait>0)return;
  }
  unmaskMain(1);return;
 }
 if(!mainValid()){unmaskMain(0);return;}
 if(!miniKeySent&&GetForegroundWindow()==miniMain){
  MiniInput in[6];zero(in,sizeof(in));unsigned short keys[6]={0x11,0x10,0x4d,0x4d,0x10,0x11};
  for(int i=0;i<6;i++){
#ifdef _WIN32
   in[i].type=1;in[i].ki.wVk=keys[i];in[i].ki.dwFlags=i>=3?2:0;
#else
   in[i].type=1;in[i].vk=keys[i];in[i].flags=i>=3?2:0;
#endif
  }
  miniKeySent=1; if(SendInput(6,in,sizeof(MiniInput))!=6){unmaskMain(0);return;}
 }
 if(!--miniWait){unmaskMain(0);MessageBoxW(host,W("Could not confirm MiniPlayer. Open it in Apple Music using Ctrl+Shift+M."),W("Apple Music Tray"),0x30);}
}
static void openMini(void){
 if(miniWait)return;
 if(!miniValid()){miniWindow=0;EnumWindows(scanMini,0);}
 if(miniWindow){ShowWindowAsync(miniWindow,9);SetForegroundWindow(miniWindow);miniTabHidden=taskbarTab(miniWindow,1);ensureMiniTop();return;}
 miniMain=find();if(!miniMain)return;miniMainPid=pidof(miniMain);
 miniWait=60;miniKeySent=0;miniHideRequested=0;miniWasHidden=!IsWindowVisible(miniMain);
 if(miniWasHidden){
  long long ex=GetWindowLongPtrW(miniMain,-20);
  if(!(ex&0x80000)){
   SetWindowLongPtrW(miniMain,-20,ex|0x80000);
   if(GetWindowLongPtrW(miniMain,-20)&0x80000){
    miniMasked=1;
    if(!SetLayeredWindowAttributes(miniMain,0,0,2)){SetWindowLongPtrW(miniMain,-20,ex);miniMasked=0;}
   }
  }
 }
 if(!SetTimer(host,4,50,0)){unmaskMain(0);return;}
 restore();miniTick();
}
