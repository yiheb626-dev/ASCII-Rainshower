"""Derive playback PCM and the four-band envelope from the supplied album audio."""
from pathlib import Path
from subprocess import check_call
import os
import numpy as np
from scipy.ndimage import maximum_filter1d, gaussian_filter1d

ff=os.environ.get("FFMPEG") or next(Path("_work").rglob("ffmpeg*.exe"),"ffmpeg")
assets=Path("assets")
album=assets/"track.m4a"
N=6797
def score():
    check_call([ff,"-v","error","-y","-i",album,"-map","0:a","-af",
        "adelay=3071S:all=1,apad,atrim=end_sample="+str(1470*N),"-f","s16le", assets/"sound.pcm"])
    x=np.fromfile(assets/"sound.pcm","<i2").reshape(-1,2).mean(axis=1).astype(np.float32)/32768
    step=245
    win=np.hanning(2048).astype(np.float32)
    b=np.lib.stride_tricks.sliding_window_view(np.pad(x,1024),2048)[::step]
    ft=np.concatenate([abs(np.fft.rfft(part*win)) for part in np.array_split(b,100)])
    hz=np.fft.rfftfreq(2048,1/44100)
    sel=[(30,143),(143,540),(540,3800),(3800,15500)]
    e=np.stack([(ft[:,(hz>=a)&(hz<z)]**2).sum(axis=1)**.5 for a,z in sel],axis=1)
    e/=np.percentile(e,98.8,axis=0)
    delta=np.maximum(0, e-np.roll(e,5,axis=0))
    filt=maximum_filter1d(delta,6,axis=0,origin=1)
    for i in range(1,len(filt)):
        filt[i]=np.maximum(filt[i],filt[i-1]*.935)
    filt/=np.percentile(filt,99.7,axis=0)
    np.clip(np.c_[gaussian_filter1d(e,2,axis=0),filt],0,1.3).astype("<f4").tofile(assets/"score.f32")
    print("score",len(e),flush=True)

if __name__=="__main__":
    score()
