#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <setjmp.h>
#include <assert.h>
typedef uint16_t W;
#define MS __attribute__((ms_abi))

static jmp_buf done;
static int code, launch, closemsg, timer, frame, existing, alive, icon, hidden, restored, exitMenus, tipOK;
static int fontEnglish,fontChinese,chinese,longTitle,scrollDraw,refreshTest,miniTest,miniOpened,miniDeleted,miniRestored,miniTop,miniTopRestore,cursorSet,alphaValue,postMiniCount,miniMode,uiInvoked,topMenu,regSaved,topSettingTest;
static int miniCloseCount;
static int appAlpha=255,maskCalls,separatorCount,dpiCalls; static long long appStyle;
static void *mini=(void*)0x4001;
static int artDraw,timeDraw,noArt,slow,edge,advanced,paused,controlTest,lyricTest,menuTest,actionCount,lyricDraw;
static int hoverTest, cardVisible, cardShowsTrack, cardShowsEmpty, cardShowsLoading, cursorInside=1, workerDone, wrongSource;
static unsigned long long clockMs;
static void *card=(void*)0x3001;
static void *app=(void*)0x1001,*host=(void*)0x2001;
static long long (MS *wnd)(void*,unsigned,unsigned long long,long long);
static void narrow(char*d,const W*w){while(*w)*d++=(char)*w++;*d=0;}
static void wide(W*d,const char*s){while(*s)*d++=(unsigned char)*s++;*d=0;}
static void MS end(unsigned c){code=c;longjmp(done,1);}
static unsigned long long MS yes(void){return 1;}
static unsigned long long MS no(void){return 0;}
static long long (MS *cardwnd)(void*,unsigned,unsigned long long,long long);
static unsigned MS registerclass(void* wc){if(!wnd)memcpy(&wnd,(char*)wc+8,8);else memcpy(&cardwnd,(char*)wc+8,8);return 1;}
static void* MS createwindow(unsigned ex,const W*cls){char b[100];narrow(b,cls);return !strcmp(b,"AppleMusicTrayCard")?card:host;}
static void* MS foreground(void){return alive?app:0;}
static unsigned MS pidof(void*w,unsigned*p){*p=(w==app||w==mini)?19:21;return 1;}
static void* MS openproc(unsigned access,int inherit,unsigned p){return (void*)(uintptr_t)p;}
static int MS family(void*h,unsigned*n,W*b){if(h!=(void*)19)return 1;wide(b,"AppleInc.AppleMusicWin_nzyj5cx40ttqa");return 0;}
static int MS imagepath(void*h,unsigned flags,W*b,unsigned*n){wide(b,"C:\\WindowsApps\\AppleMusic.exe");*n=0;while(b[*n])(*n)++;return 1;}
static int MS windowtitle(void*w,W*b,int n){if(w==mini)wide(b,"MiniPlayer");else wide(b,"Apple Music");return 1;}
static unsigned MS sendinput(unsigned n,void*p,int size){assert(n==6&&size==40);miniOpened=1;return n;}
static int MS tabinit(void*o){return 0;}
static int MS tabadd(void*o,void*w){assert(w==mini);miniRestored++;return 0;}
static int MS tabdel(void*o,void*w){assert(w==mini);miniDeleted++;return 0;}
static void *tabvt[6],**tabobj=tabvt;
static int MS compare(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a-*b;}
static int MS visible(void*w){return (w==mini&&miniOpened)||(w==app&&alive&&!hidden);}
static int MS iswindow(void*w){return w==app?alive:w==mini?miniOpened:1;}
static int MS enumwin(int(MS *cb)(void*,long long),long long p){if(miniOpened&&!cb(mini,p))return 1;if(alive)cb(app,p);return 1;}
static int MS showwindow(void*w,int mode){if(w==card)cardVisible=mode!=0;if(w==app){hidden=mode==0;if(mode==9)restored++;}return 1;}
static int MS post(void*w,unsigned m,unsigned long long a,long long b){if(w==app&&(m==0x100||m==0x101)){postMiniCount++;if(miniMode==2&&postMiniCount==6)miniOpened=1;}if(w==mini&&m==16){miniCloseCount++;miniOpened=0;}if(w==app&&m==16){closemsg++;alive=0;}return 1;}
static void* MS shell(void*h,const W*v,const W*f,const W*a,const W*d,int sw){char args[512];narrow(args,a);assert(strstr(args,"AppleInc.AppleMusicWin_nzyj5cx40ttqa!App"));launch++;alive=1;return (void*)33;}
static int MS destroy(void*w){if(w==card)return 1;assert(w==host);wnd(host,2,0,0);return 1;}
static void MS quit(int c){frame=99;}
static int MS getmsg(void*m,void*h,unsigned a,unsigned b){return frame<5;}
static long long MS dispatch(void*m){frame++;
 if(hoverTest&&frame==1){
  

  clockMs=100;wnd(host,0x8001,0,0x200);clockMs=599;wnd(host,0x113,2,0);assert(!cardVisible);
  clockMs=600;wnd(host,0x113,2,0);
  if(slow){assert(!cardVisible);workerDone=1;clockMs=650;wnd(host,0x113,2,0);}
  assert(cardVisible&&!cardShowsLoading);cardwnd(card,0x20,0,0);assert(cursorSet>0);assert(wrongSource?cardShowsEmpty:cardShowsTrack>=(longTitle?4:3));if(!wrongSource)assert(artDraw>=!noArt&&timeDraw>=2);
  clockMs+=90;wnd(host,0x113,3,0);assert(alphaValue>=120&&alphaValue<=135);clockMs+=90;wnd(host,0x113,3,0);assert(alphaValue==255);clockMs=1200;wnd(host,0x113,2,0);if(!wrongSource)assert(paused?!advanced:advanced);
  if(longTitle){int old=scrollDraw;clockMs=2500;wnd(host,0x113,2,0);assert(scrollDraw>old);}
  if(refreshTest){cursorInside=2;clockMs=2300;wnd(host,0x113,2,0);clockMs=2350;wnd(host,0x113,2,0);assert(cardVisible&&!cardShowsLoading);cursorInside=1;}
  if(miniTest){wnd(host,0x8002,(unsigned long long)app,0);assert(hidden);cardwnd(card,0x201,0,(200LL<<16)|380);cardwnd(card,0x202,0,(200LL<<16)|380);for(int j=0;j<12;j++){clockMs+=50;wnd(host,0x113,4,0);}assert(miniOpened&&miniDeleted&&maskCalls==1&&appAlpha==255&&appStyle==0&&!postMiniCount&&!uiInvoked);if(hidden)wnd(host,0x8001,0,0x203);}

  if(controlTest){cardwnd(card,0x202,0,(200LL<<16)|80);assert(actionCount==0);cardwnd(card,0x201,0,(200LL<<16)|80);cardwnd(card,0x202,0,(200LL<<16)|180);assert(actionCount==0);cardwnd(card,0x201,0,(200LL<<16)|80);cardwnd(card,0x202,0,(200LL<<16)|80);assert(actionCount==1);cardwnd(card,0x201,0,(200LL<<16)|180);cardwnd(card,0x202,0,(200LL<<16)|180);clockMs=1300;wnd(host,0x113,2,0);assert(actionCount==2);cardwnd(card,0x201,0,(200LL<<16)|280);cardwnd(card,0x202,0,(200LL<<16)|280);clockMs=1350;wnd(host,0x113,2,0);assert(actionCount==3);}
  
  cursorInside=0;clockMs+=50;wnd(host,0x113,2,0);clockMs+=90;wnd(host,0x113,3,0);clockMs+=100;wnd(host,0x113,3,0);assert(!cardVisible&&alphaValue==0);cursorInside=1;
 }
if(frame==1){wnd(host,0x8001,0,0x203);assert(hidden);}if(frame==2){wnd(host,0x8001,0,0x203);assert(!hidden);}if(frame==3){wnd(host,0x8001,0,0x205);if(topSettingTest){assert(regSaved==1);wnd(host,0x8001,0,0x205);}}if(frame==4){wnd(host,0x113,0,0);if(frame!=99)wnd(host,0x113,0,0); }return 0;}
static uint16_t u16(const void*p){uint16_t n;memcpy(&n,p,2);return n;}
static uint32_t u32(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static long long MS getstyle(void*w,int i){return w==app?appStyle:0;}
static long long MS setstyle(void*w,int i,long long v){assert(w==app);long long old=appStyle;appStyle=v;return old;}
static unsigned MS dpi(void*w){return 192;}
static int MS metrics(int i,unsigned d){assert(i==49&&d==192);return 32;}
static void* MS loadimage(void*h,const W*i,unsigned t,int x,int y,unsigned f){assert(h&&i==(void*)1&&t==1&&x==32&&y==32);dpiCalls++;return (void*)0x777;}
static int MS appendmenu(void*m,unsigned flags,unsigned long long id,const W*t){
 if(!t){assert(flags==0x800);separatorCount++;}
 if(t){char s[256];narrow(s,t);assert(strcmp(s,"Diagnostics")&&!strstr(s,"lyrics")&&!strstr(s,"Lyrics")&&!strstr(s,"Favorite"));assert(strcmp(s,"Quit Apple Music"));assert(strcmp(s,"Exit Apple Music and Tray"));if(!strcmp(s,"MiniPlayer Always on Top")){assert(id==6);if(topSettingTest)assert(!!(flags&8)==!regSaved);topMenu++;}if(!strcmp(s,"Exit Apple Music")){assert(id==7);exitMenus++;}}
 return 1;
}
static unsigned MS track(void*m,unsigned f,int x,int y,int r,void*w,void*v){wnd(host,0x8001,0,0x200);wnd(host,0x113,2,0);assert(!cardVisible);if(topSettingTest&&!regSaved)return 6;return 7;}
static void* MS loadicon(void*h,const W*id){assert(h&&id==(void*)1);return (void*)0x777;}
static void* MS loadcursor(void*h,const W*id){assert(id==(void*)32512);return (void*)0x888;}
static void* MS setcursor(void*h){assert(h==(void*)0x888);cursorSet++;return h;}
static int MS notify(unsigned op,void*p){if(op==0){char s[256];narrow(s,(W*)((char*)p+40));assert(!strcmp(s,"Apple Music Tray"));assert(*(void**)((char*)p+32)==(void*)0x777);tipOK++;}return 1;}
static int MS alpha(void*w,unsigned c,unsigned char a,unsigned f){assert(f==2);if(w==app){appAlpha=a;if(!a)maskCalls++;return 1;}assert(w==card);alphaValue=a;return 1;}
static int MS regcreate(void*h,const W*k,unsigned r,void*c,unsigned o,unsigned a,void*s,void**out,void*d){*out=(void*)5;return 0;}
static int MS regset(void*h,const W*k,unsigned r,unsigned t,const unsigned*val,unsigned n){assert(t==4&&n==4);regSaved++;return 0;}
static int MS regopen(void*h,const W*k,unsigned r,unsigned a,void**out){return 2;}
static int MS cursor(void*p){int *v=p;if(cursorInside==2){v[0]=600;v[1]=850;return 1;}v[0]=cursorInside?(edge?1905:505):100;v[1]=1005;return 1;}
static int MS rect(void*id,int*r){if(cursorInside==2)return -1;r[0]=edge?1900:500;r[1]=1000;r[2]=r[0]+20;r[3]=1020;return 0;}
static unsigned long long MS ticks(void){return clockMs;}
static int drawCount;static unsigned firstColor;
static int MS drawtext(void*dc,const W*t,int n,void*r,unsigned flags){char b[1800];narrow(b,t);if(flags&0x400){int *rect=r;rect[2]=longTitle?560:100;return 34;}if(longTitle&&strstr(b,"Test song")){scrollDraw++;}if(strstr(b,"Loading"))cardShowsLoading++;if(t[0]==0x6d4b||strstr(b,"Test song")||!strcmp(b,"Test artist")||!strcmp(b,"Test album"))cardShowsTrack++;if(strstr(b,"No track"))cardShowsEmpty++;if(!strcmp(b,"0:41")||!strcmp(b,"3:54"))timeDraw++;if(!strcmp(b,"0:42"))advanced++;if(strstr(b,"Test line"))lyricDraw++;return 1;}
static int MS client(void*w,int*r){r[0]=r[1]=0;r[2]=440;r[3]=234;return 1;}
static int MS paint(void*w,void*r,int erase){drawCount=0;cardwnd(card,15,0,0);return 1;}
static void* MS brush(unsigned c){if(!drawCount++)firstColor=c;return (void*)1;}
static int MS dib(void*dc,int x,int y,int w,int h,int sx,int sy,int sw,int sh,const unsigned*p,void*info,unsigned usage,unsigned rop){assert(p[0]==0xffa04020);artDraw++;assert(firstColor!=0x332820);return 1;}
static int MS poscard(void*w,void*a,int x,int y,int width,int height,unsigned flags){if(w==mini){assert(flags==0x13);if(a==(void*)-1){miniTop++;}else{assert(a==(void*)-2);miniTopRestore++;}return 1;}assert(w==card);assert(x==(edge?1480:528)&&y==758&&width==440&&height==234);cardVisible=1;return 1;}
static unsigned MS waitthread(void*h,unsigned t){return workerDone?0:258;}
static void* MS thread(void*a,unsigned long long b,unsigned(MS *fn)(void*),void*c,unsigned d,void*e){workerDone=0;fn(c);workerDone=!slow;return (void*)0x888;}
static int MS roinit(int a){return 0;}
static int MS strcreate(const W*s,unsigned n,void**out){*out=(void*)s;return 0;}
static const W* MS rawstr(void*s,unsigned*n){return s;}
static void* vtFactory[16],*vtOp[16],*vtInfo[16],*vtManager[16],*vtVector[16],*vtSession[16],*vtProps[16],*vtPlay[16];
static void** factory=vtFactory,**op=vtOp,**info=vtInfo,**manager=vtManager,**vector=vtVector,**session=vtSession,**props=vtProps,**play=vtPlay;
static W source[100],title[100],artist[100],album[100];
static int requestCount;static void* resultTarget;static int actionPending;
static void* vtTimeline[16],*vtRef[16],*vtWic[16],*vtDecoder[16],*vtScale[16],*vtConvert[16],*vtFrame[16];
static void** timeline=vtTimeline,**ref=vtRef,**wic=vtWic,**decoder=vtDecoder,**scale=vtScale,**convert=vtConvert,**artframe=vtFrame;
static int MS gettimeline(void*o,void**out){*out=&timeline;return 0;}
static int MS start(void*o,long long*out){*out=0;return 0;}
static int MS duration(void*o,long long*out){*out=2340000000LL;return 0;}
static int MS position(void*o,long long*out){*out=410000000LL;return 0;}
static int MS getref(void*o,void**out){*out=noArt?0:&ref;return 0;}
static int MS stream(void*o,void*g,void**out){*out=&ref;return 0;}
static void *uivt[15],**uiobj=uivt,*elvt[24],**elobj=elvt,*walkvt[7],**walkobj=walkvt,*patvt[4],**patobj=patvt;
static W uiName[40];
static int MS uiElement(void*o,void*w,void**out){assert(w==app);*out=&elobj;return 0;}
static int MS uiWalker(void*o,void**out){*out=&walkobj;return 0;}
static int MS uiGetName(void*o,void**out){wide(uiName,"Switch to MiniPlayer");*out=uiName;return 0;}
static int MS uiInvoke(void*o){miniOpened=1;uiInvoked++;return 0;}
static int MS uiPattern(void*o,int id,void*i,void**out){assert(id==10000);*out=&patobj;return 0;}
static int MS uiChild(void*o,void*e,void**out){*out=0;return 0;}
static int MS cocreate(void*a,void*b,int c,void*d,void**out){if(*(unsigned*)a==0xff48dba4){if(miniMode!=1){*out=0;return -1;}uivt[2]=elvt[2]=walkvt[2]=patvt[2]=(void*)yes;uivt[6]=uiElement;uivt[14]=uiWalker;elvt[23]=uiGetName;elvt[14]=uiPattern;walkvt[4]=walkvt[6]=uiChild;patvt[3]=uiInvoke;*out=&uiobj;return 0;}if(*(unsigned*)a==0x56fdf344){tabvt[2]=(void*)yes;tabvt[3]=tabinit;tabvt[4]=tabadd;tabvt[5]=tabdel;*out=&tabobj;}else *out=&wic;return 0;}
static int MS decoded(void*o,void*s,void*v,int opt,void**out){*out=&decoder;return 0;}
static int MS getframe(void*o,unsigned n,void**out){*out=&artframe;return 0;}
static int MS getscale(void*o,void**out){*out=&scale;return 0;}
static int MS getconvert(void*o,void**out){*out=&convert;return 0;}
static int MS okhr(void){return 0;}
static int MS pixels(void*o,void*r,unsigned stride,unsigned size,unsigned*p){assert(stride==256&&size==16384);for(int i=0;i<4096;i++)p[i]=0xffa04020;return 0;}

static int MS activation(void*n,void*g,void**o){*o=&factory;return 0;}
static int MS query(void*o,void*g,void**out){*out=&info;return 0;}
static int MS request(void*o,void**out){requestCount++;resultTarget=o==&factory?(void*)&manager:o==&session?(void*)&props:(void*)&ref;actionPending=0;*out=&op;return 0;}
static int MS completed(void*o,int*out){*out=1;return 0;}
static int MS result(void*o,void**out){if(actionPending){*(unsigned char*)out=1;}else *out=resultTarget;return 0;}
static int MS getvector(void*o,void**out){*out=&vector;return 0;}
static int MS count(void*o,unsigned*out){*out=1;return 0;}
static int MS getat(void*o,unsigned i,void**out){*out=&session;return 0;}
static int MS getsource(void*o,void**out){*out=source;return 0;}
static int MS gettitle(void*o,void**out){*out=title;return 0;}
static int MS getartist(void*o,void**out){*out=artist;return 0;}
static int MS getalbum(void*o,void**out){*out=album;return 0;}
static int MS getplay(void*o,void**out){*out=&play;return 0;}
static int MS action(void*o,void**out){actionCount++;actionPending=1;*out=&op;return 0;}
static unsigned MS env(const W*n,W*b,unsigned cap){wide(b,"C:\\Users\\Test");return 13;}
static void* MS file(const W*p,unsigned a,unsigned sh,void*s,unsigned d,unsigned f,void*t){return (void*)2;}
static int MS readfile(void*f,char*b,unsigned n,unsigned*got,void*o){const char*str="[00:40.00]Test line one\n[00:42.00]Test line two\n[00:44.00]Test line three\n";*got=strlen(str);memcpy(b,str,*got);return 1;}
static int MS utf8(unsigned cp,unsigned flags,const char*b,int n,W*out,int cap){for(int i=0;i<n;i++)out[i]=(unsigned char)b[i];return n;}
static int MS playing(void*o,int*out){*out=paused?5:4;return 0;}
static void initMedia(void){
 void** all[]={vtFactory,vtOp,vtInfo,vtManager,vtVector,vtSession,vtProps,vtPlay};for(int i=0;i<8;i++)all[i][2]=yes;
 vtFactory[6]=request;vtOp[0]=query;vtOp[8]=result;vtInfo[7]=completed;vtManager[7]=getvector;
 vtVector[6]=getat;vtVector[7]=count;vtSession[6]=getsource;vtSession[7]=request;vtSession[9]=getplay;
 void** more[]={vtTimeline,vtRef,vtWic,vtDecoder,vtScale,vtConvert,vtFrame};for(int i=0;i<7;i++)more[i][2]=yes;
 vtSession[16]=action;vtSession[17]=action;vtSession[20]=action;vtSession[8]=gettimeline;vtTimeline[6]=start;vtTimeline[7]=duration;vtTimeline[10]=position;vtTimeline[11]=okhr;vtProps[15]=getref;vtRef[6]=request;vtWic[4]=decoded;vtWic[10]=getconvert;vtWic[11]=getscale;vtDecoder[13]=getframe;vtScale[8]=okhr;vtConvert[8]=okhr;vtConvert[7]=pixels;
 vtProps[6]=gettitle;vtProps[9]=getartist;vtProps[10]=getalbum;vtPlay[7]=playing;
 wide(source,wrongSource?"Some.Other.Player!App":"AppleInc.AppleMusicWin_nzyj5cx40ttqa!App");wide(title,longTitle?"Test song with an exceptionally long title for marquee scrolling":"Test song");if(chinese){title[0]=0x6d4b;title[1]=0x8bd5;title[2]=0;}wide(artist,"Test artist");wide(album,"Test album");
}
static void* MS font(int h,int w,int e,int o,int weight,unsigned a,unsigned b,unsigned c,unsigned d,unsigned f,unsigned g,unsigned i,unsigned j,const W*name){char s[128];narrow(s,name);if(!strcmp(s,"Microsoft YaHei"))fontChinese++;else{assert(!strcmp(s,"Segoe UI Variable Display"));fontEnglish++;}return (void*)1;}
static void *resolve(const char*n){
#define N(x,f) if(!strcmp(n,x))return f;
 N("SetLayeredWindowAttributes",alpha);N("RegCreateKeyExW",regcreate);N("RegSetValueExW",regset);N("LoadIconW",loadicon);N("LoadCursorW",loadcursor);N("SetCursor",setcursor);N("GetWindowLongPtrW",getstyle);N("SetWindowLongPtrW",setstyle);N("GetDpiForWindow",dpi);N("GetSystemMetricsForDpi",metrics);N("LoadImageW",loadimage);N("GetWindowTextW",windowtitle);N("SendInput",sendinput);N("CoInitializeEx",no);N("CreateFontW",font);N("GetEnvironmentVariableW",env);N("CreateFileW",file);N("ReadFile",readfile);N("MultiByteToWideChar",utf8);N("CreateStreamOverRandomAccessStream",stream);N("CoCreateInstance",cocreate);N("Shell_NotifyIconGetRect",rect);N("GetTickCount64",ticks);N("DrawTextW",drawtext);N("GetClientRect",client);N("InvalidateRect",paint);N("CreateSolidBrush",brush);N("StretchDIBits",dib);N("SetWindowPos",poscard);N("CreateThread",thread);N("WaitForSingleObject",waitthread);N("RoInitialize",roinit);N("RoGetActivationFactory",activation);N("WindowsCreateString",strcreate);N("WindowsGetStringRawBuffer",rawstr);N("GetMonitorInfoW",no);
 N("ExitProcess",end);N("RegisterClassExW",registerclass);N("CreateWindowExW",createwindow);N("GetForegroundWindow",foreground);N("GetWindowThreadProcessId",pidof);N("OpenProcess",openproc);N("GetPackageFamilyName",family);N("QueryFullProcessImageNameW",imagepath);N("lstrcmpiW",compare);N("IsWindowVisible",visible);N("IsWindow",iswindow);N("EnumWindows",enumwin);N("ShowWindowAsync",showwindow);N("PostMessageW",post);N("ShellExecuteW",shell);N("DestroyWindow",destroy);N("PostQuitMessage",quit);N("GetMessageW",getmsg);N("DispatchMessageW",dispatch);
 N("AppendMenuW",appendmenu);N("TrackPopupMenu",track);N("Shell_NotifyIconW",notify);N("RegOpenKeyExW",regopen);N("GetCursorPos",cursor);N("GetLastError",no);N("GetWindow",no);N("GetPropW",no);N("IsIconic",no);N("SendMessageTimeoutW",no);N("ExtractIconExW",no);
 return yes;
}
int main(int argc,char**argv){
 assert(argc>=2);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);size_t sz=ftell(f);rewind(f);unsigned char*buf=malloc(sz);assert(fread(buf,1,sz,f)==sz);fclose(f);
 unsigned off=u32(buf+60);assert(!memcmp(buf+off,"PE\0\0",4));unsigned char*coff=buf+off+4,*opt=coff+20,*sec=opt+u16(coff+16);
 assert(u16(opt)==0x20b);unsigned imagesz=u32(opt+56);unsigned char*image=mmap(NULL,imagesz,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);assert(image!=MAP_FAILED);
 memcpy(image,buf,u32(opt+60));
 for(int i=0;i<u16(coff+2);i++,sec+=40){unsigned va=u32(sec+12),rawsz=u32(sec+16),raw=u32(sec+20);assert(raw+rawsz<=sz&&va+rawsz<=imagesz);memcpy(image+va,buf+raw,rawsz);}
 unsigned char*d=image+u32(opt+120);
 for(;u32(d);d+=20){uint64_t*iat=(uint64_t*)(image+u32(d+16));uint64_t*ilt=(uint64_t*)(image+u32(d));for(;*ilt;ilt++,iat++){const char*n=(char*)image+*ilt+2;*iat=(uintptr_t)resolve(n);}}
 void(MS *entry)(void)=(void*)(image+u32(opt+16));

 existing=argc>2;hoverTest=argc>3;wrongSource=argc>4&&!strcmp(argv[4],"other");noArt=argc>4&&!strcmp(argv[4],"noart");slow=argc>4&&!strcmp(argv[4],"slow");edge=argc>4&&!strcmp(argv[4],"edge");paused=argc>4&&!strcmp(argv[4],"paused");controlTest=argc>4&&!strcmp(argv[4],"control");lyricTest=argc>4&&!strcmp(argv[4],"lyrics");chinese=argc>4&&!strcmp(argv[4],"chinese");longTitle=argc>4&&!strcmp(argv[4],"long");refreshTest=argc>4&&!strcmp(argv[4],"refresh");topSettingTest=argc>4&&!strcmp(argv[4],"top");miniMode=argc>4&&!strcmp(argv[4],"uia")?1:argc>4&&!strcmp(argv[4],"post")?2:0;miniTest=miniMode||(argc>4&&!strcmp(argv[4],"mini"));initMedia();alive=existing;frame=0;launch=closemsg=hidden=restored=0;
 if(!setjmp(done))entry();
 if(miniTest)assert(miniCloseCount==1&&miniRestored==1&&miniTop>0&&miniTopRestore==1);assert(dpiCalls==1&&separatorCount==3*(topSettingTest?2:1));assert(code==0);assert(launch==!existing);assert(closemsg==1);assert(restored>=1);assert(!alive);assert(frame==99);assert(exitMenus==(topSettingTest?2:1)&&tipOK==1&&topMenu==(topSettingTest?2:1));
 printf("PASS actual tray PE: existing=%d launches=%d double-click hide+show PASS single Exit Apple Music menu and tooltip PASS; graceful close=%d exit PASS\n",existing,launch,closemsg);
 if(hoverTest){assert(fontEnglish>0);if(chinese)assert(fontChinese>0);}
 if(hoverTest)printf("PASS hover: 499ms hidden, 500ms visible, %s, pointer leave hides\n",wrongSource?"unrelated player filtered":"Apple Music metadata");
 munmap(image,imagesz);free(buf);
}
