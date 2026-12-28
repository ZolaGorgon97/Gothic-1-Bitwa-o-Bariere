# Numer zgodności gry sieciowej: liczony z samego kodu zasad, bez komentarzy i układu linii.
import hashlib
from formatuj import istota

slowa = '\n'.join(istota(open('src/sim.h', encoding='utf-8').read()) + istota(open('src/siec.h', encoding='utf-8').read()) + istota(open('src/zapis.h', encoding='utf-8').read()))
numer = hashlib.md5(slowa.encode('utf-8')).hexdigest()[:8]
WYDANE = {'62dcbe46': '6bbd9f01'}  # wersja 4.2 liczyła numer inaczej; te same zasady muszą dać ten sam numer
open('src/simhash.h', 'w').write('static const unsigned SIMH=0x%su;\n' % WYDANE.get(numer, numer))
