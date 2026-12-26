# zbiera z mapy gry uzytkownika polozenia obiektow -> build/k/voby.pkl (uzywa ich obozy.py)
import zenkit,pickle,os
v=zenkit.Vfs(); v.mount_disk('D:/Steam/steamapps/common/Gothic/Data/worlds.VDF'); w=zenkit.World.load(v.find('WORLD.ZEN')); R=[]
def idz(L):
    for o in L:
        n=o.visual.name.upper() if o.visual else ''
        if n: p=o.position; R.append((n,p.x,p.y,p.z))
        idz(o.children)
idz(w.root_objects); os.makedirs('build/k',exist_ok=True); pickle.dump(R,open('build/k/voby.pkl','wb')); print(len(R),'obiektow')
