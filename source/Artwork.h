/* WinRT thumbnail -> IStream -> WIC decoder -> 64x64 BGRA, entirely local. */
#ifdef _WIN32
#include <shcore.h>
#include <objbase.h>
#else
DECL(int,CreateStreamOverRandomAccessStream,(void*,const MediaGuid*,void**))
DECL(int,CoCreateInstance,(const MediaGuid*,void*,DWORD,const MediaGuid*,void**))
#endif
static const MediaGuid streamId={0x0000000c,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static const MediaGuid wicClass={0xcacaf262,0x9370,0x4615,{0xa1,0x3b,0x9f,0x55,0x39,0xda,0x4c,0x0a}};
static const MediaGuid wicId={0xec5ec8a9,0xc395,0x4314,{0x9c,0x77,0x54,0xd7,0xa9,0x35,0xff,0x70}};
static const MediaGuid bgraId={0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x0f}};
typedef int (WINAPI *DecodeFn)(void*,void*,void*,int,void**);
typedef int (WINAPI *ScaleFn)(void*,void*,UINT,UINT,int);
typedef int (WINAPI *ConvertFn)(void*,void*,const MediaGuid*,int,void*,double,int);
typedef int (WINAPI *PixelsFn)(void*,void*,UINT,UINT,void*);
static void readArtwork(void* props){
 void *ref=0,*op=0,*random=0,*stream=0,*factory=0,*decoder=0,*frame=0,*scaler=0,*converter=0;
 if(outMedia(props,15,&ref)<0||!ref)goto done;
 if(outMedia(ref,6,&op)<0||!op)goto done;
 random=awaitMedia(op);if(!random)goto done;
 if(CreateStreamOverRandomAccessStream(random,(const void*)&streamId,&stream)<0||!stream)goto done;
 if(CoCreateInstance((const void*)&wicClass,0,1,(const void*)&wicId,&factory)<0||!factory)goto done;
 if(SLOT(factory,4,DecodeFn)(factory,stream,0,0,&decoder)<0||!decoder)goto done;
 if(SLOT(decoder,13,AtFn)(decoder,0,&frame)<0||!frame)goto done;
 if(outMedia(factory,11,&scaler)<0||!scaler)goto done;
 if(SLOT(scaler,8,ScaleFn)(scaler,frame,64,64,3)<0)goto done;
 if(outMedia(factory,10,&converter)<0||!converter)goto done;
 if(SLOT(converter,8,ConvertFn)(converter,scaler,&bgraId,0,0,0.0,0)<0)goto done;
 if(SLOT(converter,7,PixelsFn)(converter,0,256,sizeof(mediaResult.pixels),mediaResult.pixels)>=0)mediaResult.art=1;
 done:releaseMedia(converter);releaseMedia(scaler);releaseMedia(frame);releaseMedia(decoder);releaseMedia(factory);releaseMedia(stream);releaseMedia(random);releaseMedia(ref);
}
