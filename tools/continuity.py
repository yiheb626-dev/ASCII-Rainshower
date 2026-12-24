"""Check the sixty frames of the rain-on-cheek shot in the live render."""
import numpy as np
import subprocess as sp
from pathlib import Path
def polynomial(a,b,x):
    t=np.clip((x-a)/(b-a),0,1)
    return t*t*(3-2*t)
def route(f):
    k=.082*polynomial(10,25,f)+.918*np.clip((f-25)/23,0,1)**1.65
    xy=np.array([-.136+.234*k+.033*np.sin(np.pi*k),-.088+.235*k-.041*np.sin(np.pi*k)])
    leave=np.clip((f-48)/11,0,1)
    r=.48*leave+.52*leave**2
    xy+=r*(np.array([.147,.217])-xy)-np.array([.068,.123])*max(0,1-f/5)
    return [120,67.5]+xy*135
raw=sp.check_output(['./Rainshower.exe','inspect','9300','9360'])
frames=np.frombuffer(raw,'u1').reshape(60,135,240,4)[:,:,:,:3]
X,Y=np.meshgrid(np.arange(240)+.5,np.arange(135)+.5)
points=[]
contrast=[]
tiles=[]
for f,frame in enumerate(frames):
    x,y=route(f)
    d=np.hypot(X-x,Y-y)
    v=frame[:,:,1].astype(float)
    patch=v[d<6]
    contrast.append(np.max(patch)-np.min(patch))
    w=np.maximum(0,v-96)*(d<6)
    assert w.sum()>50,(f,w.sum())
    pos=np.array([(w*X).sum(),(w*Y).sum()])/w.sum()
    points.append(pos)
    tiles.append(frame[round(y)-24:round(y)+24,round(x)-28:round(x)+28])
steps=np.linalg.norm(np.diff(points,axis=0),axis=1)
print('Drop contrast min %.1f, highlight step max %.2f px at 240x135, frames %d' % (min(contrast),max(steps),len(contrast)))
assert min(contrast)>65 and max(steps)<7
if Path('_work').is_dir():
    from PIL import Image
    mosaic=np.concatenate([np.concatenate(tiles[i:i+10],axis=1) for i in range(0,60,10)])
    Image.fromarray(mosaic).save('_work/droptrace.png')
