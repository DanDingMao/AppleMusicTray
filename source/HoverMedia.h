/* Native Windows Runtime media metadata, called ONLY on the worker thread.
   ABI slots verified against Windows.Media.Control WinRT bindings. */
typedef struct { unsigned a; unsigned short b,c; unsigned char d[8]; } MediaGuid;
#ifdef _WIN32
#include <roapi.h>
#include <winstring.h>
#else
DECL(int,RoInitialize,(int))
DECL(void,RoUninitialize,(void))
DECL(int,RoGetActivationFactory,(void*,const MediaGuid*,void**))
DECL(int,WindowsCreateString,(LPCWSTR,UINT,void**))
DECL(int,WindowsDeleteString,(void*))
DECL(LPCWSTR,WindowsGetStringRawBuffer,(void*,UINT*))
DECL(HANDLE,CreateThread,(void*,U64,DWORD(WINAPI*)(void*),void*,DWORD,DWORD*))
DECL(DWORD,WaitForSingleObject,(HANDLE,DWORD))
DECL(void,Sleep,(DWORD))
#endif
#define SLOT(o,n,type) ((type)((*(void***)(o))[n]))
typedef int (WINAPI *OutFn)(void*,void*);
typedef int (WINAPI *AtFn)(void*,UINT,void**);
typedef int (WINAPI *QueryFn)(void*,const MediaGuid*,void**);
typedef unsigned (WINAPI *ReleaseFn)(void*);
static const MediaGuid staticsId={0x2050c4ee,0x11a0,0x57de,{0xae,0xd7,0xc9,0x7c,0x70,0x33,0x82,0x45}};
static const MediaGuid asyncId={0x00000036,0,0,{0xc0,0,0,0,0,0,0,0x46}};
typedef struct { WCHAR title[256],artist[256],album[256]; int status,available,art; long long position,duration; U64 sampledAt; unsigned pixels[64*64]; } MediaData;
static MediaData mediaResult;
static HANDLE mediaThread;
static int workerCommand;
static void releaseMedia(void* o){if(o)SLOT(o,2,ReleaseFn)(o);}
static int outMedia(void* o,int n,void* out){return o?SLOT(o,n,OutFn)(o,out):-1;}
static void* awaitMedia(void* op){
 void *info=0,*result=0; int state=0;
 if(op&&SLOT(op,0,QueryFn)(op,&asyncId,&info)>=0&&info){
  for(int i=0;i<100;i++){if(outMedia(info,7,&state)<0||state!=0)break;Sleep(20);}
  if(state==1)outMedia(op,8,&result);
  releaseMedia(info);
 }releaseMedia(op);return result;
}
static void mediaText(void* obj,int slot,WCHAR* dest,unsigned cap){
 void* str=0;if(outMedia(obj,slot,&str)>=0&&str){LPCWSTR s=WindowsGetStringRawBuffer(str,0);if(s)copy(dest,s,cap);WindowsDeleteString(str);}
}
static int mediaSource(LPCWSTR s){
 LPCWSTR prefix=W("AppleInc.AppleMusicWin_nzyj5cx40ttqa!");
 unsigned i=0;while(prefix[i]&&s[i]){WCHAR a=s[i],b=prefix[i];if(a>='A'&&a<='Z')a+=32;if(b>='A'&&b<='Z')b+=32;if(a!=b)return 0;i++;}
 return !prefix[i]&&s[i];
}
#include "Artwork.h"
static int awaitBool(void* op){
 void *info=0;int state=0;unsigned char result=0;
 if(op&&SLOT(op,0,QueryFn)(op,&asyncId,&info)>=0&&info){
  for(int i=0;i<100;i++){if(outMedia(info,7,&state)<0||state!=0)break;Sleep(20);}
  if(state==1)outMedia(op,8,&result);releaseMedia(info);
 }releaseMedia(op);return result!=0;
}
static DWORD WINAPI readMedia(void* ignored){
 (void)ignored;zero(&mediaResult,sizeof(mediaResult));
 void *name=0,*factory=0,*op=0,*manager=0,*sessions=0;
 LPCWSTR className=W("Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager");
 if(RoInitialize(1)<0)return 0;
 if(WindowsCreateString(className,len(className),&name)>=0){
  if(RoGetActivationFactory(name,(const void*)&staticsId,&factory)>=0&&factory){
   if(outMedia(factory,6,&op)>=0)manager=awaitMedia(op);
   releaseMedia(factory);
  }WindowsDeleteString(name);
 }
 if(manager&&outMedia(manager,7,&sessions)>=0&&sessions){
  UINT count=0;outMedia(sessions,7,&count);
  for(UINT i=0;i<count&&i<128;i++){
   void* session=0;if(SLOT(sessions,6,AtFn)(sessions,i,&session)<0||!session)continue;
   WCHAR source[256]={0};mediaText(session,6,source,256);
   if(mediaSource(source)){
    if(workerCommand){void* action=0;if(outMedia(session,workerCommand,&action)>=0&&action)awaitBool(action);}
    void* props=0,*play=0;op=0;
    if(outMedia(session,7,&op)>=0)props=awaitMedia(op);
    if(props){mediaText(props,6,mediaResult.title,256);mediaText(props,9,mediaResult.artist,256);mediaText(props,10,mediaResult.album,256);readArtwork(props);releaseMedia(props);}
    if(outMedia(session,9,&play)>=0&&play){outMedia(play,7,&mediaResult.status);releaseMedia(play);}
    void* timeline=0;
    if(outMedia(session,8,&timeline)>=0&&timeline){
      long long start=0,end=0,pos=0,updated=0;
      if(outMedia(timeline,6,&start)>=0&&outMedia(timeline,7,&end)>=0&&outMedia(timeline,10,&pos)>=0&&start>=0&&end>start&&end-start<864000000000LL){mediaResult.duration=end-start;mediaResult.position=pos<start?0:pos>end?end-start:pos-start;}
      if(mediaResult.status==4&&mediaResult.duration>0&&outMedia(timeline,11,&updated)>=0&&updated>0){
       unsigned long long wall=0;GetSystemTimeAsFileTime((void*)&wall);
       if(wall>=(U64)updated&&wall-(U64)updated<864000000000ULL){
        U64 delta=wall-(U64)updated;U64 remaining=(U64)(mediaResult.duration-mediaResult.position);
        mediaResult.position+=(long long)(delta<remaining?delta:remaining);
       }
      }
      releaseMedia(timeline);
    }
    if(!mediaResult.album[0])for(unsigned j=0;mediaResult.artist[j]&&j<253;j++)if(mediaResult.artist[j]==' '&&mediaResult.artist[j+1]==0x2014&&mediaResult.artist[j+2]==' '){copy(mediaResult.album,mediaResult.artist+j+3,256);mediaResult.artist[j]=0;break;}
    mediaResult.sampledAt=GetTickCount64();
    mediaResult.available=mediaResult.title[0]!=0;
    releaseMedia(session);break;
   }releaseMedia(session);
  }
 }releaseMedia(sessions);releaseMedia(manager);RoUninitialize();return 0;
}
