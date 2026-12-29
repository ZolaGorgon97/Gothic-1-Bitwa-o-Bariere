# Czwarty, maly atlas ikon (RTS_ICO4, 4x2 po 128): ulepszenia kopalni i chaty lesniczego, z modeli gry
import numpy as np
from PIL import Image
from modele import mrm
import bud,ikony
from ikony38 import rzecz,sklej
TLO=(96,84,66)
def M(n): return bud.put(mrm(n))
def bron(n):
    im=sklej(np.zeros((640,640,3)),np.zeros((640,640)),TLO).convert('RGBA'); b=ikony.bron(n,150).convert('RGBA').rotate(140,Image.BICUBIC,expand=True); b=b.crop(b.getbbox()); b.thumbnail((108,108),Image.LANCZOS)
    im.alpha_composite(b,((128-b.width)//2,(128-b.height)//2)); return im
def main():
    from swiat import zapisz1
    R=[rzecz(M('OC_SACK_V01'),TLO,.6,.3),rzecz(M('DT_CRATE_V1'),TLO,.6,.4),bron('ITMW_2H_PICKAXE_01'),rzecz(M('OW_LOB_BUSH_V4'),(70,92,58),.6,.2,gain=3)]
    at=Image.new('RGBA',(512,256),(0,0,0,0))
    for i,x in enumerate(R): at.paste(x.convert('RGBA'),(i%4*128,i//4*128))
    zapisz1(at,'RTS_ICO4','DXT3'); return at
if __name__=='__main__':
    at=main(); s=Image.new('RGB',(1024,256),(20,18,16)); q=at.crop((0,0,512,128)).resize((1024,256)); s.paste(q,(0,0),q); s.save(ikony.O+'a.png'); print('4 ikony')
