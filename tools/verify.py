"""Offline checks for a full-length 60 Hz master, run from the project directory."""
from pathlib import Path
from subprocess import Popen,PIPE,check_output,run
from scipy.signal import correlate
import sys, os
import numpy as np

ff=os.environ.get("FFMPEG") or next(Path("_work").rglob("ffmpeg*.exe"),"ffmpeg")
movie=Path(sys.argv[1] if len(sys.argv)>1 else "output/Rainshower-V3.1-4K60.mp4")
N=13594
probe=run([ff,"-hide_banner","-i",movie,"-an","-frames:v","1","-f","null","-"],capture_output=True,check=True)
video=next(r for r in probe.stderr.decode(errors="replace").splitlines() if "Video: h264" in r)
print(video.strip())
assert all(x in video for x in ("bt709","3840x2160","60 fps"))
print("Container MB, average Mbps:",round(movie.stat().st_size/1e6,2),round(8*movie.stat().st_size*60/N/1e6,2))

def soundcheck():
    audio=check_output([ff,"-v","error","-xerror","-i",movie,"-vn","-af","aresample=async=1:first_pts=0",
                        "-ac","1","-ar","44100","-f","f32le","-"])
    decoded=np.frombuffer(audio,"<f4")
    reference=np.fromfile("assets/sound.pcm","<i2").reshape(-1,2).mean(axis=1)/32768
    print("AAC decoded seconds:",len(decoded)/44100)
    assert abs(len(decoded)-len(reference)) < 2205
    for s in (4,24,37,60,109,111,145,155,156,178,195,204,218,222):
        i=s*44100
        b=reference[i:i+44100]
        a=decoded[i-4096:i+44100+4096]
        k=np.argmax(correlate(a,b,"valid",method="fft"))
        sim=np.corrcoef(a[k:k+44100],b)[0,1]
        print(f"Audio {s:3}s   lag {k-4096:3} samples   r={sim:.6f}")
        assert abs(k-4096)<=45 and sim>.996
def frames():
    times=[2.1,7.25,13.55,14.7,15.95,16.75,20.5,24.1,27.7,37.65,38.9,43.7,45.9,52.2,63.3,74.25,82.3,92,108.85,109.5,111.15,112.2,118.5,121.2,122.25,126.95,130.1,133.5,142.25,145.6,147.1,148.8,150.65,152.25,154.6,155.1,155.55,155.85,156.0,156.45,157.35,158.0,159.15,162.2,167.85,173.35,177.65,178.05,184.15,194.25,199.7,200.35,201.8,203.45,204.8,206.35,207.85,209.1,210.25,211.45,212.85,213.6,214.9,218.65,221.0,222.25,222.45,222.6,222.85,223.5]
    proc=Popen(["./Rainshower.exe","frames",*map(str,times)],stdout=PIPE)
    results=[]
    for t in times:
        raw=proc.stdout.read(3840*2160*4)
        x=np.frombuffer(raw,"u1").reshape(2160,3840,4)[:,:,:3]
        frame=check_output([ff,"-v","error","-xerror","-ss",f"{t:.3f}","-i",movie,"-an","-frames:v","1",
                            "-pix_fmt","rgb24","-f","rawvideo","-"])
        y=np.frombuffer(frame,"u1").reshape(2160,3840,3)
        # Measure only the picture area, without horizontal mattes.
        err=x[272:1888].astype(np.float32)-y[272:1888]
        lum=err[:,:,0]*.2126+err[:,:,1]*.7152+err[:,:,2]*.0722
        psnr=10*np.log10(255*255/np.mean(lum*lum))
        results.append(psnr)
        print(f"Frame {t:6.2f}s   luma PSNR {psnr:5.2f} dB   RGB MAE {np.abs(err).mean():.2f}")
    assert proc.wait()==0
    print("Median luma PSNR",round(float(np.median(results)),2))
    assert min(results)>24
def fullscan():
    args=[ff,"-v","error","-xerror"]
    if os.environ.get("CPU_VERIFY"):
        args.extend(["-i",movie,"-vf","scale=320:180:flags=area,format=gray"])
    else:
        args.extend(["-hwaccel","cuda","-hwaccel_output_format","cuda","-i",movie,"-vf",
                     "scale_cuda=320:180,hwdownload,format=nv12,extractplanes=y"])
    p=Popen([*args,"-an","-fps_mode","passthrough","-f","rawvideo","-"],stdout=PIPE)
    means=[];diff=[];last=None;title=[]
    while block:=p.stdout.read(320*180):
        lum=np.frombuffer(block,"u1").reshape(180,320)[23:-23].astype(np.float32)
        if 13420<=len(means)<=13471:
            title.append(lum[51:83,117:203].max()-lum.mean())
        means.append(lum.mean())
        if last is not None:diff.append(np.abs(lum-last).mean())
        last=lum
        if len(means)%2400==0:print(f"Decoded {len(means)} / {N}")
    assert p.wait()==0
    print("Total frames",len(means))
    assert len(means)==N
    def longest(a):
        x=np.flatnonzero(np.diff(np.r_[False,a,False]))
        return int(max(x[1::2]-x[::2],default=0))
    # The 3:42.15 title card deliberately holds on a black field.
    # Test the centre for visible white title strokes separately.
    print("Title contrast over 52 hold frames",round(float(min(title)),2))
    assert len(title)==52 and min(title)>12
    y=np.array(means)[90:13330]
    threshold=2 if os.environ.get("CPU_VERIFY") else 17.7
    dark,bright=longest(y<threshold),longest(y>231)
    frozen=longest(np.array(diff)[90:13330]<.055)
    print(f"Longest consecutive near-black / near-white / still runs: {dark}, {bright}, {frozen} frames")
    print("Mean frame changes by section")
    for start,end in [(1,12),(18,23),(24,44),(44.3,45.4),(107,109),(109,110.4),(110.5,111.7),(111.85,114),(178,189),(118,134),(145,154),(155,156),(200,210),(217,219)]:
        print(start,end,round(float(np.mean(diff[round(start*60):round(end*60)])),2))
    assert max(dark,bright,frozen)<60
if __name__=="__main__":
    soundcheck()
    frames()
    fullscan()
    print("Film checks passed.")

