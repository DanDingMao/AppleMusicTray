/* Standalone native Windows x64 setup, embeds tray executable. */
typedef unsigned long long U64;typedef unsigned int DWORD;typedef unsigned int UINT;typedef int BOOL;typedef unsigned short WCHAR;typedef const WCHAR *LPCWSTR;typedef void *HANDLE;typedef HANDLE HWND;typedef HANDLE HINSTANCE;typedef HANDLE HKEY;typedef HANDLE HMENU;typedef long long LPARAM;typedef U64 WPARAM;typedef long long LRESULT;
#define WINAPI __attribute__((ms_abi))
#define CALLBACK WINAPI
#define W(s) ((LPCWSTR)L##s)
#define P(x) ((void*)(U64)(x))
#define D(ret,fn,args) extern ret WINAPI fn args;
typedef struct{int x,y;} POINT;
typedef struct{HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;DWORD time;POINT pt;DWORD private_;} MSG;
typedef struct{UINT cbSize,style;LRESULT(CALLBACK*lpfnWndProc)(HWND,UINT,WPARAM,LPARAM);int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HANDLE hIcon,hCursor,hbrBackground;LPCWSTR lpszMenuName,lpszClassName;HANDLE hIconSm;} WC;
typedef struct{HWND owner;void*root;WCHAR*display;LPCWSTR title;UINT flags;void*cb;LPARAM param;int image;} BROWSE;
typedef struct{DWORD cbSize,fMask; HWND hwnd; LPCWSTR verb,file,params,directory;int show;HINSTANCE inst;void*idlist;LPCWSTR cls;HKEY key;DWORD hotkey;HANDLE icon,process;} SHEX;
D(BOOL,EnumWindows,(BOOL(CALLBACK*)(HWND,LPARAM),LPARAM))
D(BOOL,IsWindowVisible,(HWND))
D(HANDLE,GetPropW,(HWND,LPCWSTR))
D(int,GetPackageFamilyName,(HANDLE,UINT*,WCHAR*))
D(HWND,FindWindowW,(LPCWSTR,LPCWSTR))
D(DWORD,GetWindowThreadProcessId,(HWND,DWORD*))
D(HANDLE,OpenProcess,(DWORD,BOOL,DWORD))
D(BOOL,QueryFullProcessImageNameW,(HANDLE,DWORD,WCHAR*,DWORD*))
D(BOOL,PostMessageW,(HWND,UINT,WPARAM,LPARAM))
D(BOOL,ShellExecuteExW,(SHEX*))
D(DWORD,WaitForSingleObject,(HANDLE,DWORD))
D(BOOL,GetExitCodeProcess,(HANDLE,DWORD*))
D(int,GetPackagesByPackageFamily,(LPCWSTR,UINT*,WCHAR**,UINT*,WCHAR*))
D(int,GetPackagePathByFullName,(LPCWSTR,UINT*,WCHAR*))
D(HANDLE,LoadIconW,(HINSTANCE,LPCWSTR))
D(HANDLE,CreateFontW,(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR))
D(BOOL,DeleteObject,(HANDLE))
D(HANDLE,CreateSolidBrush,(DWORD))
D(DWORD,SetTextColor,(HANDLE,DWORD))
D(DWORD,SetBkColor,(HANDLE,DWORD))
D(HINSTANCE,GetModuleHandleW,(LPCWSTR))
D(DWORD,GetModuleFileNameW,(HINSTANCE,WCHAR*,DWORD))
D(LPCWSTR,GetCommandLineW,(void))
D(void,ExitProcess,(UINT))
D(DWORD,GetLastError,(void))
D(HANDLE,CreateMutexW,(void*,BOOL,LPCWSTR))
D(BOOL,CloseHandle,(HANDLE))
D(DWORD,GetFileAttributesW,(LPCWSTR))
D(HANDLE,CreateFileW,(LPCWSTR,DWORD,DWORD,void*,DWORD,DWORD,HANDLE))
D(BOOL,WriteFile,(HANDLE,const void*,DWORD,DWORD*,void*))
D(BOOL,DeleteFileW,(LPCWSTR))
D(BOOL,CopyFileW,(LPCWSTR,LPCWSTR,BOOL))
D(BOOL,MoveFileW,(LPCWSTR,LPCWSTR))
D(DWORD,GetTempPathW,(DWORD,WCHAR*))
D(UINT,GetTempFileNameW,(LPCWSTR,LPCWSTR,UINT,WCHAR*))
D(void,Sleep,(DWORD))
D(BOOL,RemoveDirectoryW,(LPCWSTR))
D(DWORD,GetFullPathNameW,(LPCWSTR,DWORD,WCHAR*,WCHAR**))
D(int,lstrcmpiW,(LPCWSTR,LPCWSTR))
D(unsigned short,RegisterClassExW,(const WC*))
D(HWND,CreateWindowExW,(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*))
D(LRESULT,DefWindowProcW,(HWND,UINT,WPARAM,LPARAM))
D(BOOL,DestroyWindow,(HWND))
D(void,PostQuitMessage,(int))
D(int,GetMessageW,(MSG*,HWND,UINT,UINT))
D(BOOL,TranslateMessage,(const MSG*))
D(LRESULT,DispatchMessageW,(const MSG*))
D(BOOL,ShowWindowAsync,(HWND,int))
D(BOOL,UpdateWindow,(HWND))
D(HANDLE,GetStockObject,(int))
D(BOOL,SetWindowTextW,(HWND,LPCWSTR))
D(int,GetWindowTextW,(HWND,WCHAR*,int))
D(LRESULT,SendMessageW,(HWND,UINT,WPARAM,LPARAM))
D(HANDLE,LoadCursorW,(HINSTANCE,LPCWSTR))
D(int,MessageBoxW,(HWND,LPCWSTR,LPCWSTR,UINT))
D(HANDLE,SetWindowsHookExW,(int,LRESULT(CALLBACK*)(int,WPARAM,LPARAM),HINSTANCE,DWORD))
D(BOOL,UnhookWindowsHookEx,(HANDLE))
D(LRESULT,CallNextHookEx,(HANDLE,int,WPARAM,LPARAM))
D(DWORD,GetCurrentThreadId,(void))
D(BOOL,EnumChildWindows,(HWND,BOOL(CALLBACK*)(HWND,LPARAM),LPARAM))
D(HINSTANCE,ShellExecuteW,(HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,int))
D(int,SHGetFolderPathW,(HWND,int,HANDLE,DWORD,WCHAR*))
D(void*,SHBrowseForFolderW,(BROWSE*))
D(BOOL,SHGetPathFromIDListW,(void*,WCHAR*))
D(int,SHCreateDirectoryExW,(HWND,LPCWSTR,void*))
D(int,CoInitializeEx,(void*,DWORD))
D(void,CoUninitialize,(void))
D(void,CoTaskMemFree,(void*))
D(int,CoCreateInstance,(const void*,void*,DWORD,const void*,void**))
D(int,RegCreateKeyExW,(HKEY,LPCWSTR,DWORD,WCHAR*,DWORD,DWORD,void*,HKEY*,DWORD*))
D(int,RegOpenKeyExW,(HKEY,LPCWSTR,DWORD,DWORD,HKEY*))
D(int,RegSetValueExW,(HKEY,LPCWSTR,DWORD,DWORD,const unsigned char*,DWORD))
D(int,RegQueryValueExW,(HKEY,LPCWSTR,DWORD*,DWORD*,unsigned char*,DWORD*))
D(int,RegDeleteValueW,(HKEY,LPCWSTR))
D(int,RegDeleteKeyW,(HKEY,LPCWSTR))
D(int,RegCloseKey,(HKEY))
#include "payload.h"
#define HKCU ((HKEY)(U64)0xffffffff80000001ULL)
#define KEY W("Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\AppleMusicTray")
#define RUN W("Software\\Microsoft\\Windows\\CurrentVersion\\Run")
static HWND mainwin,edit,autoBox,launchBox,titleCtl,subtitleCtl;
static HANDLE headerFont,bodyFont,headerBrush;
static HINSTANCE instance;
static WCHAR dir[512],app[512],uninst[512],self[512],shortcut[512],old[512],quoted[540];
static int exists;
static WCHAR officialIcon[512];
static void zero(void*p,unsigned n){unsigned char*q=p;while(n--)*q++=0;}
static unsigned len(LPCWSTR s){unsigned n=0;while(s[n])n++;return n;}
static int cat(WCHAR*d,LPCWSTR s,unsigned cap){unsigned i=len(d),j=0;if(i+len(s)>=cap)return 0;while(s[j])d[i++]=s[j++];d[i]=0;return 1;}
static int cp(WCHAR*d,LPCWSTR s,unsigned cap){d[0]=0;return cat(d,s,cap);}
static int path(WCHAR*d,LPCWSTR base,LPCWSTR file){return cp(d,base,512)&&cat(d,W("\\"),512)&&cat(d,file,512);}
/* Let the native message box measure its own Segoe UI system font. */
static int setupMessage(HWND w,LPCWSTR text,LPCWSTR title,UINT flags){
 return MessageBoxW(w,text,title,flags);
}
static void error(LPCWSTR s){setupMessage(mainwin,s,W("Apple Music Tray Setup"),0x10);}
static int getreg(LPCWSTR key,LPCWSTR name,WCHAR*b,unsigned cap){
 HKEY h;DWORD type=0,n=cap*2;
 if(RegOpenKeyExW(HKCU,key,0,1,&h))return 0;
 int r=RegQueryValueExW(h,name,0,&type,(unsigned char*)b,&n);RegCloseKey(h);
 if(r||type!=1||n<2||n>cap*2||b[n/2-1]){b[0]=0;return 0;}return 1;
}
static int setreg(HKEY h,LPCWSTR n,LPCWSTR v){return !RegSetValueExW(h,n,0,1,(const unsigned char*)v,(len(v)+1)*2);}
static int openkey(LPCWSTR name,HKEY*h){return !RegCreateKeyExW(HKCU,name,0,0,0,3,0,h,0);}
static int isrunning(void){
 HANDLE m=CreateMutexW(0,0,W("Local\\AppleMusicTray-v1"));DWORD e=GetLastError();
 if(m)CloseHandle(m);return !m||e==183;
}
static int stopRunning(int both){
 if(!isrunning())return 1;
 HWND w=FindWindowW(W("AppleMusicTrayHelper"),W("Apple Music Tray"));DWORD pid=0,n=512;
 WCHAR actual[512],previous[512],expected[512];
 if(!w||!GetWindowThreadProcessId(w,&pid)||!getreg(KEY,W("InstallLocation"),previous,512)||!path(expected,previous,W("AppleMusicTray.exe")))return 0;
 HANDLE p=OpenProcess(0x101000,0,pid);if(!p)return 0;
 int ok=QueryFullProcessImageNameW(p,0,actual,&n)&&!lstrcmpiW(actual,expected);
 if(ok){
  if(both){ok=PostMessageW(w,0x10,0,0)&&WaitForSingleObject(p,20000)==0;}
  else {PostMessageW(w,0x8003,0,0);if(WaitForSingleObject(p,1500)!=0){PostMessageW(w,0x10,0,0);ok=WaitForSingleObject(p,12000)==0;}}
 }
 CloseHandle(p);return ok&&!isrunning();
}
/* Verify package and executable before closing any remaining Apple Music window.
   Never terminate a process or delete Apple Music data. */
static int musicFound;
static BOOL CALLBACK closeMusicWindow(HWND w,LPARAM send){
 if(!IsWindowVisible(w)&&!GetPropW(w,W("AppleMusicTrayHelper.Hidden.v1")))return 1;
 DWORD pid=0,n=512;UINT cap=256;WCHAR name[256],image[512];
 if(!GetWindowThreadProcessId(w,&pid)||!pid)return 1;
 HANDLE p=OpenProcess(0x1000,0,pid);if(!p)return 1;
 int valid=GetPackageFamilyName(p,&cap,name)==0&&!lstrcmpiW(name,W("AppleInc.AppleMusicWin_nzyj5cx40ttqa"))&&QueryFullProcessImageNameW(p,0,image,&n);
 CloseHandle(p);
 if(!valid||n>=512)return 1;
 unsigned i=n;while(i&&image[i-1]!=92)i--;
 if(lstrcmpiW(image+i,W("AppleMusic.exe")))return 1;
 musicFound=1;
 if(send)PostMessageW(w,0x10,0,0);
 return 1;
}
static int stopMusic(void){
 musicFound=0;if(!EnumWindows(closeMusicWindow,1))return 0;
 for(int i=0;musicFound&&i<60;i++){
  Sleep(250);musicFound=0;if(!EnumWindows(closeMusicWindow,0))return 0;
 }
 return !musicFound;
}
static int validpaths(void){
 unsigned n=len(dir);
 while(n>3&&dir[n-1]=='\\')dir[--n]=0;
 if(n<4||dir[1]!=':'||dir[2]!='\\')return 0;
 return path(app,dir,W("AppleMusicTray.exe"))&&path(uninst,dir,W("Uninstall.exe"));
}
static void officialIconPath(void){
 UINT count=12,n=2048;WCHAR *names[12];WCHAR buf[2048];
 if(GetPackagesByPackageFamily(W("AppleInc.AppleMusicWin_nzyj5cx40ttqa"),&count,names,&n,buf)!=0)return;
 for(UINT i=0;i<count;i++){
   UINT cap=512;
   if(GetPackagePathByFullName(names[i],&cap,officialIcon)==0&&cat(officialIcon,W("\\AppleMusic.exe"),512)&&GetFileAttributesW(officialIcon)!=0xffffffffU)return;
 }
 officialIcon[0]=0;
}
static int makeShortcut(void){
 /* IShellLinkW and IPersistFile vtables; standard Windows COM. */
 static const unsigned char cls[16]={1,0x14,2,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
 static const unsigned char iid[16]={0xf9,0x14,2,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
 static const unsigned char ipf[16]={0x0b,1,0,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
 void*link=0,*persist=0;void**v,**pv;int hr;
 if(SHGetFolderPathW(0,2,0,0,shortcut)<0||!cat(shortcut,W("\\Apple Music Tray.lnk"),512))return 0;
 if(CoCreateInstance(cls,0,1,iid,&link)<0||!link)return 0;
 v=*(void***)link;
 int(*unused)(void)=0;(void)unused;
 typedef int(WINAPI*Set)(void*,LPCWSTR);typedef int(WINAPI*QI)(void*,const void*,void**);typedef unsigned(WINAPI*Release)(void*);typedef int(WINAPI*Save)(void*,LPCWSTR,BOOL);
 hr=((Set)v[20])(link,app);
 if(hr>=0)hr=((Set)v[9])(link,dir);
 if(hr>=0){typedef int(WINAPI*SetIcon)(void*,LPCWSTR,int);officialIconPath();((SetIcon)v[17])(link,officialIcon[0]?officialIcon:app,0);}
 if(hr>=0)hr=((QI)v[0])(link,ipf,&persist);
 if(hr>=0&&persist){pv=*(void***)persist;hr=((Save)pv[6])(persist,shortcut,1);((Release)pv[2])(persist);}
 ((Release)v[2])(link);return hr>=0;
}
static int originalPaths(WCHAR *link,WCHAR *backup){
 return SHGetFolderPathW(0,2,0,0,link)>=0&&cat(link,W("\\Apple Music.lnk"),512)&&cp(backup,link,512)&&cat(backup,W(".amt-backup"),512);
}
static int verifiedOriginalLink(LPCWSTR file){
 static const unsigned char cls[16]={1,0x14,2,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
 static const unsigned char iid[16]={0xf9,0x14,2,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
 static const unsigned char ipf[16]={0x0b,1,0,0,0,0,0,0,0xc0,0,0,0,0,0,0,0x46};
 void *link=0,*persist=0;void **v,**pv;int ok=0;
 if(!officialIcon[0])officialIconPath();
 if(!officialIcon[0]||CoCreateInstance(cls,0,1,iid,&link)<0||!link)return 0;
 v=*(void***)link;
 typedef int(WINAPI*QI)(void*,const void*,void**);
 typedef unsigned(WINAPI*Release)(void*);
 typedef int(WINAPI*Load)(void*,LPCWSTR,DWORD);
 typedef int(WINAPI*GetPath)(void*,WCHAR*,int,void*,DWORD);
 if(((QI)v[0])(link,ipf,&persist)>=0&&persist){
   pv=*(void***)persist;WCHAR targetPath[512];targetPath[0]=0;
   if(((Load)pv[5])(persist,file,0)>=0&&((GetPath)v[3])(link,targetPath,512,0,0)>=0)
     ok=!lstrcmpiW(targetPath,officialIcon);
   ((Release)pv[2])(persist);
 }
 ((Release)v[2])(link);return ok;
}
static void hideOriginalShortcut(void){
 WCHAR link[512],backup[512],marked[16];
 if(getreg(KEY,W("OriginalShortcutBackedUp"),marked,16))return;
 if(!originalPaths(link,backup)||GetFileAttributesW(link)==0xffffffffU||GetFileAttributesW(backup)!=0xffffffffU||!verifiedOriginalLink(link))return;
 if(!MoveFileW(link,backup))return;
 HKEY h;int ok=0;if(openkey(KEY,&h)){ok=setreg(h,W("OriginalShortcutBackedUp"),W("1"));RegCloseKey(h);}
 if(!ok)MoveFileW(backup,link);
}
static int restoreOriginalShortcut(void){
 WCHAR link[512],backup[512],marked[16];
 if(!getreg(KEY,W("OriginalShortcutBackedUp"),marked,16))return 1;
 if(!originalPaths(link,backup))return 0;
 if(GetFileAttributesW(backup)==0xffffffffU)return 1;
 if(GetFileAttributesW(link)!=0xffffffffU)return 0;
 return MoveFileW(backup,link);
}
static int writePayload(void){
 HANDLE f=CreateFileW(app,0x40000000,0,0,2,0x80,0);DWORD wrote=0;
 if(f==P(-1))return 0;
 int ok=WriteFile(f,payload,sizeof(payload),&wrote,0)&&wrote==sizeof(payload);CloseHandle(f);return ok;
}
static int elevated(LPCWSTR op){
 WCHAR args[600];if(!cp(args,op,600)||!cat(args,W(" \""),600)||!cat(args,dir,600)||!cat(args,W("\""),600))return 0;
 SHEX e;zero(&e,sizeof(e));e.cbSize=sizeof(e);e.fMask=0x40;e.hwnd=mainwin;e.verb=W("runas");e.file=self;e.params=args;e.show=1;
 if(!ShellExecuteExW(&e)){error(W("Administrator authorization was cancelled or unavailable."));return 0;}
 DWORD code=1;BOOL ok=e.process&&WaitForSingleObject(e.process,0xffffffffU)==0&&GetExitCodeProcess(e.process,&code);
 if(e.process)CloseHandle(e.process);
 if(!ok||code){error(W("Installation or removal did not complete. Check the earlier error message."));return 0;}
 return 1;
}
static int writeFiles(void){
 if(isrunning()){error(W("Exit the tray utility before proceeding."));return 0;}
 int rc=SHCreateDirectoryExW(0,dir,0);
 if(rc!=0&&rc!=183&&rc!=80){error(W("Cannot create the installation folder, even with administrator permission."));return 0;}
 if(!writePayload()||!CopyFileW(self,uninst,0)){error(W("Cannot write application files. Check folder permissions or close the application."));return 0;}
 return 1;
}
static int install(void){
 
 WCHAR input[512];int count=GetWindowTextW(edit,input,512);
 DWORD full=count>0&&count<511?GetFullPathNameW(input,512,dir,0):0;
 if(!full||full>=512||!validpaths()){error(W("Choose a valid local installation folder."));return 0;}
 if(exists&&lstrcmpiW(dir,old)){error(W("Uninstall the old version before changing the installation folder."));return 0;}
 if(!exists&&(GetFileAttributesW(app)!=0xffffffffU||GetFileAttributesW(uninst)!=0xffffffffU)){error(W("Choose a new folder to avoid overwriting existing files."));return 0;}
 if(!lstrcmpiW(self,uninst)||!lstrcmpiW(self,app)){error(W("Choose a different folder than this installer."));return 0;}
 if(!stopRunning(0)){error(W("Could not stop the running tray. Exit it and try again."));return 0;}
 if(!elevated(W("/write")))return 0;
 HKEY h;if(!openkey(KEY,&h)){error(W("Cannot register uninstall information."));return 0;}
 cp(quoted,W("\""),540);cat(quoted,uninst,540);cat(quoted,W("\" /uninstall"),540);
 int ok=setreg(h,W("DisplayName"),W("Apple Music Tray"))&&setreg(h,W("DisplayVersion"),W("3.0"))&&setreg(h,W("Publisher"),W("DanDingMao"))&&setreg(h,W("InstallLocation"),dir)&&setreg(h,W("DisplayIcon"),app)&&setreg(h,W("UninstallString"),quoted);
 RegCloseKey(h);if(!ok){error(W("Cannot save uninstall information."));return 0;}
 int shortcutOK=makeShortcut();
 if(!restoreOriginalShortcut())setupMessage(mainwin,W("An older shortcut backup could not be restored."),W("Apple Music Tray Setup"),0x30);
 else if(RegOpenKeyExW(HKCU,KEY,0,2,&h)==0){RegDeleteValueW(h,W("OriginalShortcutBackedUp"));RegCloseKey(h);}
 if(openkey(RUN,&h)){
   if(SendMessageW(autoBox,0xf0,0,0)==1){cp(quoted,W("\""),540);cat(quoted,app,540);cat(quoted,W("\""),540);ok=setreg(h,W("AppleMusicTray"),quoted);}
   else {int r=RegDeleteValueW(h,W("AppleMusicTray"));ok=r==0||r==2;}
   RegCloseKey(h);
 }else ok=0;
 if(!shortcutOK||!ok)setupMessage(mainwin,W("Installed, but the shortcut or startup setting could not be saved."),W("Apple Music Tray Setup"),0x30);
 else setupMessage(mainwin,W("Installation complete."),W("Apple Music Tray Setup"),0x40);
 if(SendMessageW(launchBox,0xf0,0,0)==1&&(U64)ShellExecuteW(mainwin,W("open"),app,0,dir,1)<=32)error(W("Installed, but automatic launch failed."));
 return 1;
}
static void browse(void){
 BROWSE b;WCHAR chosen[512];zero(&b,sizeof(b));b.owner=mainwin;b.title=W("Select installation folder");b.display=chosen;b.flags=0x41;
 void*pid=SHBrowseForFolderW(&b);if(pid){if(SHGetPathFromIDListW(pid,chosen))SetWindowTextW(edit,chosen);CoTaskMemFree(pid);}
}
static HWND ctl(LPCWSTR cls,LPCWSTR text,DWORD style,int x,int y,int w,int h,int id){
 HWND c=CreateWindowExW(0,cls,text,style|0x50000000,x,y,w,h,mainwin,(HMENU)P(id),instance,0);
 SendMessageW(c,0x30,(WPARAM)(bodyFont?bodyFont:GetStockObject(17)),1);return c;
}
static LRESULT CALLBACK wnd(HWND w,UINT m,WPARAM wp,LPARAM lp){
 if(m==0x111){switch((unsigned short)wp){case 1:if(install())DestroyWindow(w);return 0;case 2:DestroyWindow(w);return 0;case 3:browse();return 0;}}
 if(m==0x138&&((HWND)lp==titleCtl||(HWND)lp==subtitleCtl)){SetTextColor((HANDLE)wp,0xffffff);SetBkColor((HANDLE)wp,0x584039);return (LRESULT)(U64)headerBrush;}
 if(m==0x10){DestroyWindow(w);return 0;}
 if(m==2){if(headerFont)DeleteObject(headerFont);if(bodyFont)DeleteObject(bodyFont);if(headerBrush)DeleteObject(headerBrush);PostQuitMessage(0);return 0;}
 return DefWindowProcW(w,m,wp,lp);
}
static LPCWSTR arguments(LPCWSTR p){
 if(*p=='"'){p++;while(*p&&*p!='"')p++;if(*p)p++;}else while(*p&&*p!=' ')p++;
 while(*p==' ')p++;return p;
}
static int workerArg(LPCWSTR p,LPCWSTR op){
 unsigned n=len(op),i=0;while(i<n&&p[i]==op[i])i++;
 if(i!=n||p[i]!=' '||p[i+1]!='"')return 0;
 p+=i+2;i=0;while(*p&&*p!='"'&&i<511)dir[i++]=*p++;dir[i]=0;
 return *p=='"'&&p[1]==0&&validpaths();
}
static void removeInstalled(void){
 
 if(!getreg(KEY,W("InstallLocation"),dir,512)||!validpaths()){error(W("Cannot find the registered installation."));return;}
 if(lstrcmpiW(self,uninst)){error(W("Run the registered uninstaller from Settings."));return;}
 if(setupMessage(0,W("Uninstall Apple Music Tray? Apple Music and Tray will close. Apple Music and its data will not be removed."),W("Apple Music Tray"),0x24)!=6)return;
 if(!stopRunning(1)||!stopMusic()){error(W("Could not close Apple Music and Tray. Close both normally, then retry."));return;}
 WCHAR temp[512],tmp[512];if(!GetTempPathW(512,temp)||!GetTempFileNameW(temp,W("amt"),0,tmp)){error(W("Cannot create temporary uninstaller."));return;}
 DeleteFileW(tmp);if(!cat(tmp,W(".exe"),512)||!CopyFileW(self,tmp,1)){error(W("Cannot create temporary uninstaller."));return;}
 if(!cp(quoted,W("/remove"),540)||(U64)ShellExecuteW(0,W("open"),tmp,quoted,0,1)<=32){DeleteFileW(tmp);error(W("Cannot launch uninstaller."));}
}
static int deleteFiles(void){
 if(isrunning()){error(W("Exit Apple Music Tray first."));return 0;}
 if(!DeleteFileW(app)&&GetFileAttributesW(app)!=0xffffffffU){error(W("Cannot remove Apple Music Tray.exe."));return 0;}
 for(int i=0;i<40;i++){if(DeleteFileW(uninst)||GetFileAttributesW(uninst)==0xffffffffU)break;Sleep(250);}
 if(GetFileAttributesW(uninst)!=0xffffffffU){error(W("Cannot remove the installed uninstaller."));return 0;}
 RemoveDirectoryW(dir);return 1;
}
static void cleanup(void){
 if(!getreg(KEY,W("InstallLocation"),dir,512)||!validpaths()||!stopRunning(1)||!stopMusic()){error(W("Uninstall cancelled; installation unavailable or running."));return;}
 if(!lstrcmpiW(self,uninst)){error(W("Cannot remove running installer."));return;}
 if(!elevated(W("/delete")))return;
 HKEY h;if(!RegOpenKeyExW(HKCU,RUN,0,2,&h)){RegDeleteValueW(h,W("AppleMusicTray"));RegCloseKey(h);}
 if(SHGetFolderPathW(0,2,0,0,shortcut)>=0&&cat(shortcut,W("\\Apple Music Tray.lnk"),512))DeleteFileW(shortcut);
 if(!restoreOriginalShortcut())setupMessage(0,W("The original Apple Music shortcut backup remains in your Start Menu Programs folder because it could not be restored."),W("Apple Music Tray"),0x30);
 if(!RegOpenKeyExW(HKCU,W("Software\\AppleMusicTray"),0,2,&h)){RegDeleteValueW(h,W("MiniAlwaysTop"));RegCloseKey(h);}
 if(RegDeleteKeyW(HKCU,KEY)){error(W("Files removed, but uninstall registry entry could not be deleted."));return;}
 setupMessage(0,W("Apple Music Tray was uninstalled."),W("Apple Music Tray"),0x40);
}
void WINAPI mainCRTStartup(void){
 instance=GetModuleHandleW(0);DWORD n=GetModuleFileNameW(0,self,512);if(!n||n>=512){error(W("Installation path is too long or unavailable."));ExitProcess(1);}
 CoInitializeEx(0,2);
 LPCWSTR cmd=arguments(GetCommandLineW());
 if(workerArg(cmd,W("/write"))){int ok=writeFiles();CoUninitialize();ExitProcess(ok?0:1);}
 if(workerArg(cmd,W("/delete"))){int ok=deleteFiles();CoUninitialize();ExitProcess(ok?0:1);}
 if(!lstrcmpiW(cmd,W("/remove"))){cleanup();CoUninitialize();ExitProcess(0);}
 if(!lstrcmpiW(cmd,W("/uninstall"))){removeInstalled();CoUninitialize();ExitProcess(0);}
 exists=getreg(KEY,W("InstallLocation"),old,512);
 if(exists)cp(dir,old,512);else if(SHGetFolderPathW(0,0x26,0,0,dir)<0||!cat(dir,W("\\Apple Music Tray"),512)){error(W("Cannot determine your Program Files directory."));ExitProcess(1);}
 WC wc;zero(&wc,sizeof(wc));wc.cbSize=sizeof(wc);wc.lpfnWndProc=wnd;wc.hInstance=instance;wc.hCursor=LoadCursorW(0,(LPCWSTR)P(32512));wc.hbrBackground=P(16);wc.hIcon=LoadIconW(instance,(LPCWSTR)P(1));wc.hIconSm=wc.hIcon;wc.lpszClassName=W("AMTrayNativeSetup");
 if(!RegisterClassExW(&wc)){error(W("Cannot register installer window."));ExitProcess(1);}
 mainwin=CreateWindowExW(0,wc.lpszClassName,W("Apple Music Tray 3.0 | Setup"),0x00c80000,200,160,630,350,0,0,instance,0);
 if(!mainwin){error(W("Cannot open installer window."));ExitProcess(1);}
 bodyFont=CreateFontW(-15,0,0,0,400,0,0,0,1,0,0,5,0,W("Segoe UI"));
 headerFont=CreateFontW(-24,0,0,0,600,0,0,0,1,0,0,5,0,W("Segoe UI"));
 headerBrush=CreateSolidBrush(0x584039);
 titleCtl=ctl(W("STATIC"),W("  Apple Music Tray"),0,0,0,630,42,0);
 SendMessageW(titleCtl,0x30,(WPARAM)headerFont,1);
 subtitleCtl=ctl(W("STATIC"),W("    Setup 3.0  |  DanDingMao"),0,0,42,630,28,0);
 ctl(W("STATIC"),W("Installation folder"),0,24,92,560,24,0);
 edit=ctl(W("EDIT"),dir,0x00810080,24,120,450,28,0);
 ctl(W("BUTTON"),W("Browse..."),0x10000,484,118,115,31,3);
 ctl(W("STATIC"),W("Administrator approval is requested when you select Install."),0,24,158,570,25,0);
 autoBox=ctl(W("BUTTON"),W("Start with Windows"),0x10003,24,193,560,25,0);
 launchBox=ctl(W("BUTTON"),W("Launch Apple Music Tray after installation"),0x10003,24,223,560,25,0);
 if(getreg(RUN,W("AppleMusicTray"),quoted,540))SendMessageW(autoBox,0xf1,1,0);
 SendMessageW(launchBox,0xf1,1,0);
 ctl(W("BUTTON"),W("Install"),0x10001,380,270,105,35,1);
 ctl(W("BUTTON"),W("Cancel"),0x10000,494,270,105,35,2);
 ShowWindowAsync(mainwin,5);UpdateWindow(mainwin);
 MSG msg;while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 CoUninitialize();ExitProcess(0);
}
