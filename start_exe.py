# system/GothicRTS.exe: kopia GothicMod.exe gracza, w ktorej podmieniony jest tylko obrazek startowy (zasob 169, 500x200, 24 bity). Oryginal zostaje bez zmian.
import sys
from PIL import Image
S='D:/Steam/steamapps/common/Gothic/system/'; GL=bytes.fromhex('28000000f4010000c80000000100180000000000')
def zrob(jez=0,cel=S+'GothicRTS.exe'):
    b=bytearray(open(S+'GothicMod.exe','rb').read()); assert len(b)==8518352 and b.count(GL)==1
    a=b.index(GL)+40; m=Image.open('E:/Claude/gothic-rts/out/start%d.jpg'%jez).convert('RGB'); assert m.size==(500,200)
    b[a:a+300000]=m.transpose(Image.FLIP_TOP_BOTTOM).tobytes('raw','BGR'); open(cel,'wb').write(b)
if __name__=='__main__': zrob(int(sys.argv[1]) if len(sys.argv)>1 else 0)
