"""Review the actual interactive output at 60 Hz. No reference plates required."""
from pathlib import Path
import sys
from subprocess import Popen,PIPE
import numpy as np
def sample(a,b):
    p=Popen(['./Rainshower.exe','inspect',str(a),str(b)],stdout=PIPE)
    last=np.zeros((103,240),np.int16)
    data=[]
    for i in range(a,b):
        raw=p.stdout.read(240*135*4)
        pic=np.frombuffer(raw,'u1').reshape(135,240,4)[16:119]
        y=pic[:,:,1].astype(np.int16)
        d=pic[:,:,3]
        change=np.abs(last-y)
        data.append((y.mean(),y.std(),change.mean(),np.mean(change>140),np.mean(d<46),np.mean(d<95),np.mean(d<180),np.mean(pic[:,:,0].astype(np.int16)-pic[:,:,2]>28),np.mean(pic[:,:,2]-y>59)))
        last=y
        if i%1800==0:print(f"{i/60:.1f} s",flush=True)
    if p.wait():raise SystemExit(1)
    return np.array(data)
def spans(mask,a=0,limit=12):
    ids=np.flatnonzero(np.diff(np.r_[False,mask,False])).reshape(-1,2)
    return '  '.join(f"{(i+a)/60:.2f}–{(j+a)/60:.2f}" for i,j in sorted(ids,key=lambda v:v[0]-v[1])[:limit])
def report(data,a):
    y,std,dt,flash,near,close,arm,warm,blue=data.T
    for name,mask in [('Near lens',near>.17),('Close',close>.4),('Low contrast',std<11),('Low motion',dt<1.5),
                        ('Big changes',dt>71),('Warm',warm>.0002),('Blue',blue>.082)]:
        print(name, spans(mask,a))
    print('bar(s)  t   luminance, contrast, motion, peak motion, max warm %, max blue %')
    m=(np.arange(a,a+len(y))/60-.08)*174/240
    for i,j in zip([0,1,5,9,13,17,21,25,29,32,33,37,41,45,49,53,57,61,65,69,73,77,79,80,81,85,89,93,97,101,105,114,118,122,126,129,133,137,141,145,149,152,157,161],[1,5,9,13,17,21,25,29,32,33,37,41,45,49,53,57,61,65,69,73,77,79,80,81,85,89,93,97,101,105,114,118,122,126,129,133,137,141,145,149,152,157,161,165]):
        k=(m>=i)&(m<j)
        if np.any(k):
            print(f"{i:3}-{j:3} {i*240/174+.08:6.2f}  {y[k].mean():5.1f} {std[k].mean():5.1f} {dt[k].mean():5.1f} {dt[k].max():5.1f} {warm[k].max()*100:6.2f} {blue[k].max()*100:6.2f}")
if __name__=='__main__':
    i=int(float(sys.argv[1])*60) if len(sys.argv)>1 else 0
    j=int(float(sys.argv[2])*60) if len(sys.argv)>2 else 13594
    values=sample(i,j)
    report(values,i)
    Path('_work').mkdir(exist_ok=True)
    np.save('_work/analysis',values)
