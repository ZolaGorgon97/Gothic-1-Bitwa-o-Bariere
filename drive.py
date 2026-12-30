# Sterownik testow: start / shot plik / click x y [r] / drag x0 y0 x1 y1 / key VK / stop  (wspolrzedne klienta okna)
import ctypes as C,ctypes.wintypes as W,sys,time,subprocess,os
u=C.windll.user32; g=C.windll.gdi32; u.SetProcessDPIAware(); S='D:/Steam/steamapps/common/Gothic/system/'; PF='E:/Claude/gothic-rts/build/pid'
def pid(): return int(open(PF).read())
def win():
    r=[]
    def cb(h,_):
        p=W.DWORD(); u.GetWindowThreadProcessId(h,C.byref(p))
        if p.value==pid() and u.IsWindowVisible(h):
            c=W.RECT(); u.GetClientRect(h,C.byref(c)); t=C.create_unicode_buffer(200); u.GetWindowTextW(h,t,200); r.append((c.right*c.bottom,h,c.right,c.bottom,t.value))
        return True
    u.EnumWindows(C.WINFUNCTYPE(C.c_bool,W.HWND,W.LPARAM)(cb),0); return sorted(r)[::-1]
def org(h): p=W.POINT(0,0); u.ClientToScreen(h,C.byref(p)); return p.x,p.y
def focus(h):
    if u.GetForegroundWindow()!=h: u.keybd_event(0x12,0,0,0); u.SetForegroundWindow(h); u.keybd_event(0x12,0,2,0); time.sleep(.3)
def shot(f):
    from PIL import ImageGrab
    w=win(); 
    if not w: print('brak okna'); return
    _,h,cw,ch,t=w[0]; focus(h); time.sleep(.2); x,y=org(h); ImageGrab.grab((x,y,x+cw,y+ch),all_screens=True).save(f); print('ok',cw,ch,t)
def mv(h,x,y): a,b=org(h); u.SetCursorPos(a+int(x),b+int(y)); time.sleep(.08)
def run(a):
    i=0
    while i<len(a):
        k=a[i]; i+=1
        if k=='start':
            p=subprocess.Popen([S+'GothicRTS.exe','-game:GothicRTS.ini','-ini:GothicRTS_ust.ini']+['-zwindow','-rtstest'],cwd=S); open(PF,'w').write(str(p.pid)); print('pid',p.pid)
        elif k=='pelny': p=subprocess.Popen([S+'GothicRTS.exe','-game:GothicRTS.ini','-ini:GothicRTS_ust.ini','-rtstest'],cwd=S); open(PF,'w').write(str(p.pid)); print('pid',p.pid)
        elif k=='bat':
            os.startfile('D:/Steam/steamapps/common/Gothic/Bitwa o Bariere.bat'); t=time.time()
            while time.time()-t<8:
                r=subprocess.run(['tasklist','/FI','IMAGENAME eq GothicRTS.exe','/FO','CSV','/NH'],capture_output=True,text=True).stdout
                if 'GothicRTS' in r: open(PF,'w').write(r.split('","')[1]); print('pid',r.split('","')[1]); break
                time.sleep(.3)
        elif k=='sleep': time.sleep(float(a[i])); i+=1
        elif k=='shot':
            b=S+'GothicRTS.bmp'
            if os.path.exists(b): os.remove(b)
            open(S+'GothicRTS.shot','w').close(); t=time.time()
            while time.time()-t<6 and not(os.path.exists(b) and os.path.getsize(b)>100): time.sleep(.1)
            time.sleep(.4)
            if os.path.exists(b):
                from PIL import Image
                Image.open(b).convert('RGB').save(a[i]); print('zrzut',a[i])
            else: print('brak zrzutu')
            i+=1
        elif k in('click','rclick'):
            h=win()[0][1]; focus(h); mv(h,float(a[i]),float(a[i+1])); i+=2; d=(8,16) if k=='rclick' else (2,4); u.mouse_event(d[0],0,0,0,0); time.sleep(.1); u.mouse_event(d[1],0,0,0,0); time.sleep(.15)
        elif k=='move': h=win()[0][1]; focus(h); mv(h,float(a[i]),float(a[i+1])); i+=2
        elif k=='drag': h=win()[0][1]; focus(h); mv(h,float(a[i]),float(a[i+1])); u.mouse_event(2,0,0,0,0); time.sleep(.1); mv(h,float(a[i+2]),float(a[i+3])); time.sleep(.1); u.mouse_event(4,0,0,0,0); i+=4; time.sleep(.15)
        elif k=='key': v=int(a[i],0); i+=1; focus(win()[0][1]); u.keybd_event(v,u.MapVirtualKeyW(v,0),0,0); time.sleep(.1); u.keybd_event(v,u.MapVirtualKeyW(v,0),2,0); time.sleep(.1)
        elif k=='wheel': u.mouse_event(0x800,0,0,int(a[i])&0xFFFFFFFF,0); i+=1; time.sleep(.2)
        elif k=='okno': # wpisuje sciezki w oknie wyboru pliku naszej gry i zatwierdza (pusty tekst = Anuluj)
            f=a[i]; i+=1; t=time.time(); d=0
            while time.time()-t<12 and not d:
                r=[]
                def cb(h,_):
                    p=W.DWORD(); u.GetWindowThreadProcessId(h,C.byref(p)); n=C.create_unicode_buffer(40); u.GetClassNameW(h,n,40)
                    if p.value==pid() and n.value=='#32770' and u.IsWindowVisible(h): r.append(h)
                    return True
                u.EnumWindows(C.WINFUNCTYPE(C.c_bool,W.HWND,W.LPARAM)(cb),0); d=r[0] if r else 0; time.sleep(.2)
            if not d: print('brak okna wyboru'); continue
            time.sleep(1.2); t=C.create_unicode_buffer(200); u.GetWindowTextW(d,t,200); print('okno wyboru:',ascii(t.value),'na wierzchu',u.GetForegroundWindow()==d)
            u.SendMessageW.argtypes=[W.HWND,W.UINT,W.WPARAM,W.LPARAM]
            if f:
                e=u.GetDlgItem(d,0x47C); b=C.create_unicode_buffer(f); u.SendMessageW(e,0xC,0,C.cast(b,C.c_void_p).value); time.sleep(.2)
            u.PostMessageW(d,0x111,1 if f else 2,0); time.sleep(.5)
        elif k=='stan': h=win()[0]; print('okna',[(x[2],x[3]) for x in win()],'zminimalizowana',u.IsIconic(h[1]),'aktywna',u.GetForegroundWindow()==h[1])
        elif k=='wins': print(win())
        elif k=='stop': subprocess.run(['taskkill','/F','/PID',str(pid())],capture_output=True); print('zamknieta')
run(sys.argv[1:])
