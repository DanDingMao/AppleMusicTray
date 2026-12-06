from pathlib import Path
b=Path('payload.exe').read_bytes()
Path('payload.h').write_text('static const unsigned char payload[]={\n'+',\n'.join(','.join(str(i) for i in b[j:j+32]) for j in range(0,len(b),32))+'\n};\n')
