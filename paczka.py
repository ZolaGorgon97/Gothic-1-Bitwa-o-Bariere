# paczka.py: sklada zip z instalatorem (do wlasnego uzytku, zawiera elementy z gry)
import zipfile,re
G='D:/Steam/steamapps/common/Gothic/'; R='E:/Claude/gothic-rts/'
v=re.search('Version=([0-9.]+)',open(G+'system/GothicRTS.ini',encoding='latin1').read())[1]; f='E:/Program Files/Moje mody/Bitwa o Bariere %s.zip'%v
with zipfile.ZipFile(f,'w',zipfile.ZIP_DEFLATED) as n:
    n.write(R+'CZYTAJ_TO.txt','CZYTAJ TO.txt'); n.write(R+'READ_ME.txt','READ ME.txt'); n.write(R+'Instaluj lub usun mod.bat','Instaluj lub usun mod.bat')
    for x in('Bitwa o Bariere.bat','Usun Bitwa o Bariere.bat','Data/GothicRTS.mod','system/GothicRTS.flt','system/GothicRTS.ico','system/GothicRTS.ini','system/GothicRTS_ust.ini','Muzyka RTS/Jak dodac muzyke.txt'): n.write(G+x,'pliki/'+x)
z=zipfile.ZipFile(f); print(f,'bledny plik:',z.testzip(),z.namelist())
