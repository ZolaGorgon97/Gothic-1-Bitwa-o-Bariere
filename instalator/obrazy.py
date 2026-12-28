# obrazy.py: gotowe obrazy z instalatora (tlo menu, ekran ladowania, napis tytulowy) -> tekstury gry
import teren
from PIL import Image
for n,f in [('RTS_TLO','tlo_menu.jpg'),('LOADING','tlo_ladowanie.jpg')]+[('RTS_TYT%d'%i,'tyt%d.png'%i) for i in range(5)]: teren.zapisz(Image.open('src/'+f).convert('RGBA'),n)
