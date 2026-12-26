# ikona skrotu z obrazka twierdzy Starego Obozu (build/ikb_0.png z ikonbud.py, czyli z modeli gry gracza)
import sys
from PIL import Image
im=Image.open('build/ikb_0.png').convert('RGBA'); im=im.crop(im.getbbox()); m=max(im.size); q=Image.new('RGBA',(m,m)); q.paste(im,((m-im.width)//2,(m-im.height)//2)); q=q.resize((256,256),Image.LANCZOS)
q.save(sys.argv[1],sizes=[(256,256),(64,64),(48,48),(32,32),(16,16)])
