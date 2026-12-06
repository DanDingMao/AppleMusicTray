"""Append PE resource section: icon, version metadata, asInvoker manifest."""
import struct as s, sys, io
from pathlib import Path
from PIL import Image, ImageDraw
def align(n,a=4):return (n+a-1)//a*a
def pad(b):return b+b'\0'*(align(len(b))-len(b))
def wide(x):return (x+'\0').encode('utf-16le')
def block(key,value=b'',children=b'',typ=0,vlen=None):
 head=pad(s.pack('<HHH',0,len(value) if vlen is None else vlen,typ)+wide(key))
 b=head+pad(value)+children
 return s.pack('<H',len(b))+b[2:]
def version(name):
 strings=b''.join(block(k,wide(v),typ=1,vlen=len(v)+1) for k,v in {
 'CompanyName':'DanDingMao','FileDescription':name,'FileVersion':'3.0.0.0','ProductName':'Apple Music Tray','ProductVersion':'3.0','OriginalFilename': 'AppleMusicTray_Setup.exe' if 'Setup' in name else 'AppleMusicTray.exe','LegalCopyright':'DanDingMao'}.items())
 st=block('StringFileInfo',children=block('040904B0',children=strings,typ=1),typ=1)
 var=block('VarFileInfo',children=block('Translation',s.pack('<HH',0x409,1200)),typ=1)
 fixed=s.pack('<13I',0xfeef04bd,0x10000,0x30000,0,0x30000,0,0x3f,0,0x40004,1,0,0,0)
 return block('VS_VERSION_INFO',fixed,st+var)
def icon():
 sizes=[16,20,24,28,32,36,40,48,56,64,72,96,128,192,256];out=[]
 for n in sizes:
  im=Image.new('RGBA',(1024,1024));d=ImageDraw.Draw(im)
  d.rounded_rectangle((28,28,996,996),radius=216,fill='#ffffff',outline='#dedede',width=12)
  d.polygon([(x*4,y*4) for x,y in [(103,77),(185,57),(185,151),(173,165),(165,157),(165,86),(121,98),(121,173),(108,188),(102,176)]],fill='#151515')
  d.ellipse((260,616,492,784),fill='#151515');d.ellipse((520,524,752,692),fill='#151515')
  im=im.resize((n,n),Image.Resampling.LANCZOS)
  f=io.BytesIO();im.save(f,format='PNG');out.append((n,f.getvalue()))
 return out
def resources(base,name):
 icons=icon();group=s.pack('<HHH',0,1,len(icons))+b''.join(s.pack('<BBBBHHIH',n%256,n%256,0,0,1,32,len(b),i+1) for i,(n,b) in enumerate(icons))
 manifest=b'''<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><assemblyIdentity version="3.0.0.0" processorArchitecture="amd64" name="DanDingMao.AppleMusicTray" type="win32"/><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo><dependency><dependentAssembly><assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/></dependentAssembly></dependency></assembly>'''
 tree={3:{i+1:{1033:b} for i,(_,b) in enumerate(icons)},14:{1:{1033:group}},16:{1:{1033:version(name)}},24:{1:{1033:manifest}}}
 data=bytearray()
 def alloc(n):
  a=len(data);data.extend(b'\0'*align(n));return a
 def directory(t):
  off=alloc(16+8*len(t));s.pack_into('<HH',data,off+12,0,len(t))
  for i,(k,v) in enumerate(sorted(t.items())):
   if isinstance(v,dict):dest=directory(v)|0x80000000
   else:
    dest=alloc(16);loc=alloc(len(v));data[loc:loc+len(v)]=v;s.pack_into('<IIII',data,dest,base+loc,len(v),0,0)
   s.pack_into('<II',data,off+16+i*8,k,dest)
  return off
 assert directory(tree)==0
 return data
def add(src,dest,name):
 b=bytearray(Path(src).read_bytes());pe=s.unpack_from('<I',b,60)[0];co=pe+4;o=co+20;n=s.unpack_from('<H',b,co+2)[0];sz=s.unpack_from('<H',b,co+16)[0];sh=o+sz
 assert sh+(n+1)*40<=s.unpack_from('<I',b,o+60)[0]
 rva=s.unpack_from('<I',b,o+56)[0];r=resources(rva,name);raw=align(len(b),512);size=align(len(r),512);b.extend(b'\0'*(raw-len(b)));b.extend(r);b.extend(b'\0'*(size-len(r)))
 s.pack_into('<8sIIIIIIHHI',b,sh+n*40,b'.rsrc',len(r),rva,size,raw,0,0,0,0,0x40000040)
 s.pack_into('<H',b,co+2,n+1);s.pack_into('<I',b,o+56,align(rva+len(r),4096));s.pack_into('<II',b,o+112+16,rva,len(r));s.pack_into('<I',b,o+8,s.unpack_from('<I',b,o+8)[0]+size)
 Path(dest).write_bytes(b)
if __name__=='__main__':add(*sys.argv[1:4])
