"""Build Win64 PE from GCC x86-64 ELF using MS ABI + native import thunks.
No external dependencies beyond GNU GCC/binutils and Python 3.
"""
import pathlib, subprocess, struct, re
root=pathlib.Path(__file__).resolve().parent
import os
os.chdir(root)
def run(*args):
    return subprocess.check_output(args,text=True)
flags=['-c','-Os','-fshort-wchar','-mabi=ms','-mno-red-zone','-ffreestanding','-fno-builtin','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fno-jump-tables','-fpie']
run('gcc',*flags,'AppleMusicTray.c','-o','helper.o')
names=[x.split()[-1] for x in run('nm','-u','helper.o').splitlines()]
kernel=set('GetPackagesByPackageFamily GetPackagePathByFullName WaitForSingleObject GetExitCodeProcess GetFileAttributesW GetModuleHandleW GetCommandLineW CreateFileW WriteFile DeleteFileW CopyFileW MoveFileW GetTempPathW GetTempFileNameW Sleep RemoveDirectoryW GetFullPathNameW CreateMutexW GetLastError CloseHandle ExitProcess GetModuleFileNameW OpenProcess GetPackageFamilyName QueryFullProcessImageNameW lstrcmpiW CreateThread GetTickCount64 GetSystemTimeAsFileTime GetCurrentThreadId GetEnvironmentVariableW CreateDirectoryW ReadFile MultiByteToWideChar'.split())
groups={}
for n in names:
    dll='OLEAUT32.dll' if n=='SysFreeString' else 'SHCORE.dll' if n=='CreateStreamOverRandomAccessStream' else 'COMBASE.dll' if n.startswith(('Ro','WindowsCreateString','WindowsDeleteString','WindowsGetStringRawBuffer')) else 'KERNEL32.dll' if n in kernel else 'ADVAPI32.dll' if n.startswith('Reg') and n not in ('RegisterClassExW','RegisterWindowMessageW') else 'SHELL32.dll' if n in ('Shell_NotifyIconW','Shell_NotifyIconGetRect','ExtractIconExW','ShellExecuteW','ShellExecuteExW','SHGetFolderPathW','SHBrowseForFolderW','SHGetPathFromIDListW','SHCreateDirectoryExW') else 'OLE32.dll' if n in ('CoInitializeEx','CoUninitialize','CoTaskMemFree','CoCreateInstance') else 'GDI32.dll' if n in ('GetStockObject','CreateFontW','DeleteObject','CreateSolidBrush','SetTextColor','SetBkColor','SelectObject','SetBkMode','StretchDIBits','CreateRoundRectRgn','CreateCompatibleDC','CreateCompatibleBitmap','DeleteDC','BitBlt','SaveDC','RestoreDC','IntersectClipRect') else 'USER32.dll'
    groups.setdefault(dll,[]).append(n)
asm=['.text']
for n in names:
    asm += [f'.globl {n}',f'{n}:',f'jmp *iat_{n}(%rip)']
asm += ['.section .imports,"aw"','.balign 8','.globl importstart','importstart:',f'.zero {20*(len(groups)+1)}']
for i,(dll,fs) in enumerate(groups.items()):
    asm += ['.balign 8',f'ilt_{i}:',f'.zero {8*(len(fs)+1)}',f'iat_{i}:']
    for n in fs: asm += [f'iat_{n}:','.quad 0']
    asm += ['.quad 0',f'dll_{i}:',f'.asciz "{dll}"']
    for n in fs: asm += ['.balign 2',f'name_{n}:','.short 0',f'.asciz "{n}"']
asm += ['.section .note.GNU-stack,"",@progbits']
pathlib.Path('imports.s').write_text('\n'.join(asm)+'\n')
run('as','--64','imports.s','-o','imports.o')
pathlib.Path('link.ld').write_text('''ENTRY(mainCRTStartup)
SECTIONS {
 . = 0x140001000;
 .text : { *(.text*) }
 . = ALIGN(4096);
 .rdata : { *(.rodata*) }
 . = ALIGN(4096);
 .data : { *(.data*) *(.bss*) *(COMMON) BYTE(0) }
 . = ALIGN(4096);
 .idata : { *(.imports) }
 /DISCARD/ : { *(.note*) *(.comment*) *(.eh_frame*) }
}
''')
run('ld','-T','link.ld','helper.o','imports.o','-o','helper.elf')
base=0x140000000
sym={}
for line in run('nm','helper.elf').splitlines():
    fields=line.split()
    if len(fields)==3: sym[fields[2]]=int(fields[0],16)-base
elf=pathlib.Path('helper.elf').read_bytes()
shoff=struct.unpack_from('<Q',elf,40)[0]
ents,num,strings=struct.unpack_from('<HHH',elf,58)
headers=[struct.unpack_from('<IIQQQQIIQQ',elf,shoff+i*ents) for i in range(num)]
st=headers[strings]; table=elf[st[4]:st[4]+st[5]]
sections=[]
for h in headers:
    name=table[h[0]:].split(b'\0',1)[0].decode()
    if name not in ('.text','.rdata','.data','.idata'):continue
    sections.append([name,h[3]-base,bytearray(elf[h[4]:h[4]+h[5]]),{'.text':0x60000020,'.rdata':0x40000040,'.data':0xc0000040,'.idata':0xc0000040}[name]])
idata=next(s for s in sections if s[0]=='.idata')
def put(rva,fmt,*values):struct.pack_into(fmt,idata[2],rva-idata[1],*values)
for i,(dll,fs) in enumerate(groups.items()):
    put(sym['importstart']+20*i,'<IIIII',sym[f'ilt_{i}'],0,0,sym[f'dll_{i}'],sym[f'iat_{i}'])
    for j,n in enumerate(fs):
        for label in (f'ilt_{i}',f'iat_{i}'):put(sym[label]+8*j,'<Q',sym['name_'+n])
def align(x,a):return (x+a-1)//a*a
# All code/data references are RIP-relative. Dummy ABSOLUTE relocation permits ASLR.
relrv=align(max(s[1]+len(s[2]) for s in sections),4096)
sections.append(['.reloc',relrv,bytearray(struct.pack('<IIHH',0x1000,12,0,0)),0x42000040])
headersize=align(0x80+4+20+240+40*len(sections),512)
image=bytearray(headersize);image[:2]=b'MZ';struct.pack_into('<I',image,60,0x80);image[0x80:0x84]=b'PE\0\0'
struct.pack_into('<HHIIIHH',image,0x84,0x8664,len(sections),0,0,0,240,0x22)
o=0x98
def opt(off,fmt,*v):struct.pack_into(fmt,image,o+off,*v)
opt(0,'<HBB',0x20b,1,0)
opt(4,'<III',sum(align(len(s[2]),512) for s in sections if s[0]=='.text'),sum(align(len(s[2]),512) for s in sections if s[0]!='.text'),0)
opt(16,'<IIQII',sym['mainCRTStartup'],0x1000,base,4096,512)
opt(40,'<HHHHHH',6,0,1,0,6,0)
opt(56,'<IIIHH',align(relrv+12,4096),headersize,0,2,0x8160)
opt(72,'<QQQQII',0x100000,0x10000,0x100000,0x1000,0,16)
opt(112+8,'<II',sym['importstart'],20*(len(groups)+1))
opt(112+5*8,'<II',relrv,12)
for i,(name,rva,data,chars) in enumerate(sections):
    raw=len(image);size=align(len(data),512)
    struct.pack_into('<8sIIIIIIHHI',image,o+240+40*i,name.encode(),len(data),rva,size,raw,0,0,0,0,chars)
    image.extend(data);image.extend(b'\0'*(size-len(data)))
pathlib.Path('AppleMusicTray.exe').write_bytes(image)
print('Built',len(image),'bytes:',len(names),'native imports')
