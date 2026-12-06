"""ceviri/*.json dosyalarını kurulum/payload.h içine gömer."""
import os, sys
kok = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
cdir = os.path.join(kok, 'ceviri')
names = sorted(n for n in os.listdir(cdir) if n.endswith('.json'))
out = ['/* araclar/payload_uret.py tarafından üretildi, elle düzenleme */',
       'typedef struct { const char *name; const unsigned char *data; unsigned int size; } payload_t;']
for i, n in enumerate(names):
    b = open(os.path.join(cdir, n), 'rb').read()
    out.append(f'static const unsigned char p{i}[] = {{' + ','.join(map(str, b)) + '};')
out.append('static const payload_t PAYLOAD[] = {')
out += [f'  {{"{n[:-5]}", p{i}, sizeof(p{i})}},' for i, n in enumerate(names)]
out += ['};', f'#define PAYLOAD_COUNT {len(names)}']
open(os.path.join(kok, 'kurulum', 'payload.h'), 'w').write('\n'.join(out) + '\n')
print(len(names), 'dosya gömüldü')
