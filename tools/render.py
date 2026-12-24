"""Lossless pipe from the 4K GL target to the hardware encoder. No intermediate video."""
import argparse, subprocess as sp, os, sys
from pathlib import Path
from time import monotonic
parser=argparse.ArgumentParser()
parser.add_argument("out",type=Path)
parser.add_argument("--fps",type=int,default=60,choices=[30,60])
parser.add_argument("--start",type=float,default=0)
parser.add_argument("--length",type=float,default=6797/30)
parser.add_argument("--preset",default="p7")
parser.add_argument("--rate",type=int,default=218)
args=parser.parse_args()
ff=os.environ.get("FFMPEG") or next(Path("_work").rglob("ffmpeg*.exe"),"ffmpeg")
fps=args.fps
start=round(args.start*fps)
n=min(round(args.length*fps),6797*fps//30-start)
if args.out.exists() or n<=0:sys.exit("Need a new file and a valid frame interval")
args.out.parent.mkdir(parents=True,exist_ok=True)
begin=monotonic()
r=sp.Popen(["./Rainshower.exe","video",str(fps),str(start),str(n)],stdout=sp.PIPE,stderr=sys.stderr)
# Preserve the album's AAC packets in the full film. Offset from measured correlation.
# Arbitrary review cuts use the exact sample range from the interactive audio.
full=start==0 and n==6797*fps//30
if full:
    sound=["-itsoffset",str(3071/44100),"-i","assets/track.m4a"]
    codec=["-c:a","copy"]
else:
    sound=["-f","s16le","-ar","44100","-ac","2","-ss",str(start/fps),"-t",str(n/fps),"-i","assets/sound.pcm"]
    codec=["-c:a","aac","-b:a","320k"]
cmd=[ff,"-nostdin","-v","warning","-f","rawvideo","-pix_fmt","nv12","-s","3840x2160","-r",str(fps),"-i","pipe:0",
    *sound,"-t",str(n/fps),
    "-map","0:v:0","-map","1:a:0","-c:v","h264_nvenc","-preset",args.preset,"-profile:v","high","-level:v","5.2",
    "-rc","vbr","-b:v",str(args.rate)+"M","-maxrate",str(min(235,int(args.rate*1.5)))+"M","-bufsize",str(min(235,args.rate*2))+"M",
    "-multipass","fullres","-rc-lookahead","24","-spatial-aq","1","-aq-strength","6","-temporal-aq","1",
    "-g",str(fps),"-bf","2","-colorspace","bt709","-color_trc","bt709","-color_primaries","bt709","-color_range","tv",
    "-bsf:v","h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:video_full_range_flag=0",*codec,"-metadata","title=驟雨の狭間  /  Rainshower  V3.1  ·  ASCII","-metadata","artist=Silentroom",
    "-movflags","+faststart",args.out]
try:
    proc=sp.Popen(cmd,stdin=r.stdout)
    r.stdout.close()
    ret=proc.wait()
finally:
    if r.poll() is None and (not 'ret' in locals() or ret):r.terminate()
    rc=r.wait()
if ret or rc:sys.exit(f"Encoder {ret}, renderer {rc}")
print(f"{n} frames, {n/(monotonic()-begin):.1f} fps overall, {args.out.stat().st_size/1e6:.2f} MB")

