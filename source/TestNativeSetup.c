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
static int running,stopMessages,musicAlive,musicCloseCount,otherCloseCount;
static int code,frame,mode,created,writeok,copyok,installed,runwritten,launched,msgs,deleted,removed,shortcutok, elevatedCount, publisherOK, iconOK, moved, backed;
static long long(MS *wnd)(void*,unsigned,unsigned long long,long long);
static void *win=(void*)0x100,*edit=(void*)0x101,*autoBox=(void*)0x102,*launchBox=(void*)0x103;
static unsigned char *expected;static size_t expected_len;
static char lastpath[1024],targetdir[]="D:\\Apps\\Apple Music Tray";
static void narrow(char*d,const W*w){while(*w)*d++=(char)*w++;*d=0;}
static void wide(W*d,const char*s){while(*s)*d++=(unsigned char)*s++;*d=0;}
static unsigned wlen(const W*w){unsigned x=0;while(w[x])x++;return x;}
static int MS cmp(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a-*b;}
static unsigned long long MS yes(void){return 1;}
static unsigned long long MS no(void){return 0;}
static unsigned MS failattr(const W*p){char a[512];narrow(a,p);if(mode==7||mode==9){if(strstr(a,"Apple Music.lnk")&&!strstr(a,"amt-backup"))return 0x20;}if(mode==8&&strstr(a,"amt-backup"))return 0x20;return strstr(a,"AppleMusic.exe")?0x20:0xffffffff;}
static void MS end(unsigned c){code=c;longjmp(done,1);}
static unsigned MS getpath(void*m,W*b,unsigned n){wide(b,(mode==2||mode==11||mode==12||mode==13||mode==14)?"D:\\Apps\\Apple Music Tray\\Uninstall.exe":"C:\\Users\\ExampleUser\\Downloads\\AppleMusicTray_Setup.exe");return wlen(b);}
static W command[100];
static W* MS cmd(void){wide(command,(mode==2||mode==11||mode==12||mode==13||mode==14)?"Uninstall.exe /uninstall":(mode==3||mode==8)?"temp.exe /remove":mode==4?"Setup.exe /write \"D:\\Apps\\Apple Music Tray\"":mode==5?"Setup.exe /delete \"D:\\Apps\\Apple Music Tray\"":"Setup.exe");return command;}
static unsigned MS regclass(void*p){memcpy(&wnd,(char*)p+8,8);return 1;}
static void* MS createwin(unsigned ex,const W*cls,const W*name,unsigned s,int x,int y,int w,int h,void*parent,void*menu,void*inst,void*param){
 char c[80],t[200];narrow(c,cls);narrow(t,name);created++;
 if(!parent)return win;if(!strcmp(c,"EDIT")){assert(!strcmp(t,mode==10?targetdir:"C:\\Program Files\\Apple Music Tray"));return edit;}if(!strncmp(t,"Start with",10))return autoBox;if(!strncmp(t,"Launch Apple",12))return launchBox;return (void*)0x104;
}
static int MS folder(void*h,int id,void*t,unsigned f,W*b){wide(b,id==0x26?"C:\\Program Files":"C:\\Users\\ExampleUser\\Start Menu\\Programs");return 0;}
static int MS regopen(void*h,const W*k,unsigned r,unsigned a,void**out){char s[512];narrow(s,k);if((mode>=2&&mode<=5)||mode==8||mode==10||mode>=11||strstr(s,"\\Run")){*out=(void*)1;return 0;}return 2;}
static int MS regquery(void*h,const W*n,unsigned*r,unsigned*t,unsigned char*b,unsigned*z){char s[128];narrow(s,n);if(((mode>=2&&mode<=5)||mode==8||mode==10||mode>=11)&&!strcmp(s,"InstallLocation")){wide((W*)b,targetdir);*z=(strlen(targetdir)+1)*2;*t=1;return 0;}if(mode==8&&!strcmp(s,"OriginalShortcutBackedUp")){wide((W*)b,"1");*z=4;*t=1;return 0;}return 2;}
static int MS regcreate(void*h,const W*k,unsigned r,W*c,unsigned o,unsigned a,void*sec,void**out,unsigned*d){*out=(void*)1;return 0;}
static int MS regset(void*h,const W*n,unsigned r,unsigned t,const unsigned char*b,unsigned z){char name[128],v[1024];narrow(name,n);narrow(v,(const W*)b);if(!strcmp(name,"OriginalShortcutBackedUp"))backed++;if(!strcmp(name,"Publisher")){assert(!strcmp(v,"DanDingMao"));publisherOK++;}if(!strcmp(name,"InstallLocation")){assert(!strcmp(v,targetdir));installed++;}if(!strcmp(name,"AppleMusicTray")){assert(strstr(v,"AppleMusicTray.exe"));runwritten++;}return 0;}
static int MS regdel(void*h,const W*n){return 0;}
static int MS gettxt(void*w,W*b,int cap){wide(b,targetdir);return strlen(targetdir);}
static unsigned MS full(const W*p,unsigned n,W*b,W**f){char s[512];narrow(s,p);wide(b,s);return strlen(s);}
static int MS mkdir_(void*h,const W*p,void*s){narrow(lastpath,p);assert(!strcmp(lastpath,targetdir));return 0;}
static void* MS createfile(const W*p,unsigned a,unsigned share,void*s,unsigned d,unsigned attr,void*t){narrow(lastpath,p);assert(strstr(lastpath,"D:\\Apps\\Apple Music Tray\\AppleMusicTray.exe"));return (void*)2;}
static int MS writefile(void*f,const void*b,unsigned n,unsigned*w,void*o){assert(n==expected_len);assert(!memcmp(b,expected,n));*w=n;writeok++;return 1;}
static int MS copyfile(const W*a,const W*b,int fail){char s[512];narrow(s,b);if(mode==2||mode==11||mode==12||mode==13||mode==14)assert(strstr(s,".exe"));else assert(strstr(s,"Uninstall.exe"));copyok++;return 1;}
static long long MS send(void*w,unsigned m,unsigned long long a,long long b){return m==0xf0&&(w==autoBox||w==launchBox);}
static int MS message(void*w,const W*t,const W*title,unsigned style){char s[512];narrow(s,t);printf("  dialog: %s\n",s);msgs++;return style==0x24?6:1;}
static void* MS shell(void*w,const W*v,const W*file,const W*a,const W*d,int show){char s[512];narrow(s,file);if(mode==2||mode==11||mode==12||mode==13||mode==14)assert(strstr(s,".exe"));else assert(strstr(s,"AppleMusicTray.exe"));launched++;return (void*)33;}
static int MS destroy(void*w){wnd(win,2,0,0);return 1;}
static int MS getmsg(void*m,void*w,unsigned a,unsigned b){return frame<1;}
static long long MS dispatch(void*m){frame++;wnd(win,0x111,mode==1?2:1,0);return 0;}
static void MS quit(int c){frame=99;}
static int MS deletefile(const W*p){char s[512];narrow(s,p);deleted++;return 1;}
static int MS deldir(const W*p){removed++;return 1;}
static unsigned MS temppath(unsigned n,W*b){wide(b,"C:\\Temp\\");return 8;}
static unsigned MS tempname(const W*d,const W*p,unsigned u,W*b){wide(b,"C:\\Temp\\amt123.tmp");return 1;}
static void *linkvt[21],*persistvt[7],**linkobj=linkvt,**persistobj=persistvt;
static int MS setpath(void*o,const W*p){char s[512];narrow(s,p);assert(strstr(s,"AppleMusicTray.exe"));return 0;}
static int MS setdir(void*o,const W*p){char s[512];narrow(s,p);assert(!strcmp(s,targetdir));return 0;}
static int MS save(void*o,const W*p,int remember){char s[512];narrow(s,p);assert(strstr(s,"Apple Music Tray.lnk"));shortcutok++;return 0;}
static int MS qi(void*o,const void*i,void**out){*out=&persistobj;return 0;}
static int MS movefile(const W*a,const W*b){char src[512],dst[512];narrow(src,a);narrow(dst,b);assert(strstr(src,"Apple Music.lnk")&&strstr(dst,"Apple Music.lnk"));moved++;return 1;}
static int MS loadlink(void*o,const W*p,unsigned m){return 0;}
static int MS getlinkpath(void*o,W*b,int n,void*data,unsigned f){wide(b,mode==9?"C:\\Other\\Other.exe":"C:\\Program Files\\WindowsApps\\AppleMusic\\AppleMusic.exe");return 0;}
static int MS seticon(void*o,const W*p,int i){char s[512];narrow(s,p);assert(strstr(s,"AppleMusic.exe"));iconOK++;return 0;}
static int MS packages(const W*f,unsigned*c,W**names,unsigned*n,W*b){wide(b,"AppleInc.AppleMusicWin_test");names[0]=b;*c=1;return 0;}
static int MS pkgpath(const W*n,unsigned*c,W*b){wide(b,"C:\\Program Files\\WindowsApps\\AppleMusic");return 0;}
static int MS cocreate(const void*a,void*b,unsigned c,const void*d,void**o){linkvt[0]=qi;linkvt[3]=getlinkpath;linkvt[2]=yes;linkvt[9]=setdir;linkvt[20]=setpath;linkvt[17]=seticon;persistvt[2]=yes;persistvt[5]=loadlink;persistvt[6]=save;*o=&linkobj;return 0;}
static uint16_t u16(const void*p){uint16_t n;memcpy(&n,p,2);return n;}
static uint32_t u32(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static int MS shex(void *e){char verb[32],args[1000];const W *v,*a;memcpy(&v,(char*)e+16,8);memcpy(&a,(char*)e+32,8);narrow(verb,v);narrow(args,a);assert(!strcmp(verb,"runas"));assert(strstr(args,targetdir));elevatedCount++;if(mode==6)return 0;void *proc=(void*)9;memcpy((char*)e+104,&proc,8);return 1;}
static int MS exitcode(void*h,unsigned*n){*n=0;return 1;}
static unsigned MS last_error(void){return running?183:0;}
static void* MS findwindow(const W*a,const W*b){return (void*)0x400;}
static unsigned MS windowpid(void*w,unsigned*p){*p=w==(void*)0x600?46:w==(void*)0x601?47:45;return 1;}
static void* MS openproc(unsigned a,int b,unsigned p){return p==46?(void*)0x610:p==47?(void*)0x611:(void*)0x500;}
static int MS procpath(void*h,unsigned f,W*b,unsigned*n){wide(b,h==(void*)0x610?"C:\\WindowsApps\\AppleMusic.exe":"D:\\Apps\\Apple Music Tray\\AppleMusicTray.exe");*n=wlen(b);return 1;}
static int MS poststop(void*w,unsigned m,unsigned long long a,long long b){if(w==(void*)0x600){assert(m==0x10);musicCloseCount++;if(mode!=13)musicAlive=0;return 1;}if(w==(void*)0x601){otherCloseCount++;return 1;}assert(w==(void*)0x400);stopMessages++;if(mode!=14&&(m==0x10||mode==11))running=0;return 1;}
static unsigned MS waitstop(void*h,unsigned timeout){return h==(void*)0x500&&running?258:0;}
static int MS enumwin(int(MS *cb)(void*,long long),long long p){if(musicAlive)cb((void*)0x600,p);cb((void*)0x601,p);return 1;}
static int MS packagefamily(void*h,unsigned*n,W*b){if(h!=(void*)0x610)return 1;wide(b,"AppleInc.AppleMusicWin_nzyj5cx40ttqa");return 0;}
static int fontCount;
static void* MS font(int h,int w,int e,int o,int weight,unsigned a,unsigned b,unsigned c,unsigned d,unsigned f,unsigned g,unsigned i,unsigned j,const W*name){char s[128];narrow(s,name);assert(!strcmp(s,"Segoe UI"));fontCount++;return (void*)1;}
static void*resolve(const char*n){
#define M(a,b) if(!strcmp(n,a))return b
 M("EnumWindows",enumwin);M("GetPackageFamilyName",packagefamily);M("CreateFontW",font);M("GetModuleFileNameW",getpath);M("GetCommandLineW",cmd);M("ExitProcess",end);M("RegisterClassExW",regclass);M("CreateWindowExW",createwin);M("SHGetFolderPathW",folder);M("RegOpenKeyExW",regopen);M("RegQueryValueExW",regquery);M("RegCreateKeyExW",regcreate);M("RegSetValueExW",regset);M("RegDeleteValueW",regdel);M("RegDeleteKeyW",regdel);M("GetWindowTextW",gettxt);M("GetFullPathNameW",full);M("SHCreateDirectoryExW",mkdir_);M("CreateFileW",createfile);M("WriteFile",writefile);M("CopyFileW",copyfile);M("GetFileAttributesW",failattr);M("SendMessageW",send);M("MessageBoxW",message);M("ShellExecuteW",shell);M("DestroyWindow",destroy);M("GetMessageW",getmsg);M("DispatchMessageW",dispatch);M("PostQuitMessage",quit);M("DeleteFileW",deletefile);M("RemoveDirectoryW",deldir);M("GetTempPathW",temppath);M("GetTempFileNameW",tempname);M("CoCreateInstance",cocreate);M("lstrcmpiW",cmp);M("ShellExecuteExW",shex);M("WaitForSingleObject",waitstop);M("GetExitCodeProcess",exitcode);M("GetPackagesByPackageFamily",packages);M("GetPackagePathByFullName",pkgpath);M("MoveFileW",movefile);M("GetLastError",last_error);M("FindWindowW",findwindow);M("GetWindowThreadProcessId",windowpid);M("OpenProcess",openproc);M("QueryFullProcessImageNameW",procpath);M("PostMessageW",poststop);
 return yes;
}
int main(int argc,char**argv){
 assert(argc==4);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);size_t sz=ftell(f);rewind(f);unsigned char*buf=malloc(sz);assert(fread(buf,1,sz,f)==sz);fclose(f);
 unsigned off=u32(buf+60);assert(!memcmp(buf+off,"PE\0\0",4));unsigned char*coff=buf+off+4,*opt=coff+20,*sec=opt+u16(coff+16);
 assert(u16(opt)==0x20b);unsigned imagesz=u32(opt+56);unsigned char*image=mmap(NULL,imagesz,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);assert(image!=MAP_FAILED);
 memcpy(image,buf,u32(opt+60));
 for(int i=0;i<u16(coff+2);i++,sec+=40){unsigned va=u32(sec+12),rawsz=u32(sec+16),raw=u32(sec+20);assert(raw+rawsz<=sz&&va+rawsz<=imagesz);memcpy(image+va,buf+raw,rawsz);}
 unsigned char*d=image+u32(opt+120);
 for(;u32(d);d+=20){uint64_t*iat=(uint64_t*)(image+u32(d+16));uint64_t*ilt=(uint64_t*)(image+u32(d));for(;*ilt;ilt++,iat++){const char*n=(char*)image+*ilt+2;*iat=(uintptr_t)resolve(n);}}
 void(MS *entry)(void)=(void*)(image+u32(opt+16));

 FILE*p=fopen(argv[2],"rb");assert(p);fseek(p,0,SEEK_END);expected_len=ftell(p);rewind(p);expected=malloc(expected_len);assert(fread(expected,1,expected_len,p)==expected_len);fclose(p);
 mode=atoi(argv[3]);running=mode==10||mode==11||mode==14;musicAlive=mode==12||mode==13;if(!setjmp(done))entry();assert(code==0);
 if(mode==0){assert(created>=8&&elevatedCount==1&&!writeok&&!copyok&&installed==1&&runwritten==1&&launched==1&&shortcutok==1&&publisherOK==1&&iconOK==1&&frame==99);puts("PASS native installer: embedded payload, selected path, install registry, startup and launch");}
 if(mode==1){assert(created>=8&&!writeok&&!installed&&!launched&&frame==99);puts("PASS cancel: no install writes");}
 if(mode==2){assert(copyok==1&&launched==1);puts("PASS installed uninstaller launches temporary copy");}
 if(mode==3){assert(elevatedCount==1&&deleted>=1);puts("PASS removal parent: UAC worker, per-user registry/shortcut cleanup");}
 if(mode==4){assert(writeok==1&&copyok==1);puts("PASS elevated write worker: exact embedded payload and uninstaller");}
 if(mode==5){assert(deleted>=2&&removed==1);puts("PASS elevated delete worker: only managed files");}
 if(mode==6){assert(elevatedCount==1&&!writeok&&!installed&&!launched);puts("PASS UAC cancelled: no registry or payload changes");}
 if(mode==7){assert(!moved&&!backed&&installed==1);puts("PASS original shortcut untouched");}
 if(mode==8){assert(moved==1&&elevatedCount==1);puts("PASS original shortcut restored on uninstall");}
 if(mode==9){assert(!moved&&installed==1);puts("PASS unrelated shortcut left untouched");}
 if(mode==10){assert(stopMessages==2&&!running&&installed==1);puts("PASS legacy tray upgrade graceful stop fallback");}if(mode==11){assert(stopMessages==1&&!running&&copyok==1&&launched==1);puts("PASS uninstall stops running tray");}
 if(mode==12){assert(musicCloseCount==1&&!musicAlive&&!otherCloseCount&&copyok==1&&launched==1);puts("PASS uninstall closes separately running Apple Music");}
 if(mode==13){assert(musicCloseCount==1&&musicAlive&&!otherCloseCount&&!copyok&&!launched);puts("PASS refusal to close Apple Music aborts uninstall");}
 if(mode==14){assert(stopMessages==1&&running&&!copyok&&!launched);puts("PASS refusal to close Tray aborts uninstall");}
 if(mode==0)assert(fontCount>0);
 free(expected);munmap(image,imagesz);free(buf);
}
