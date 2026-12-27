import hashlib
h=hashlib.md5()
for f in('src/sim.h','src/siec.h'): h.update(open(f,'rb').read().replace(b'\r',b''))
open('src/simhash.h','w').write('static const unsigned SIMH=0x%su;\n'%h.hexdigest()[:8])
