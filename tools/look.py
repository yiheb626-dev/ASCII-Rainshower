"""Read lossless RGBA from the same framebuffer used by the interactive window."""
from subprocess import Popen,PIPE
from pathlib import Path
from PIL import Image,ImageDraw
import sys
args=sys.argv[1:]
name=args.pop(0)
w=int(args.pop(0))
h=w*9//16
cols=int(args.pop(0))
if ':' in args[0]:
    a,b,step=map(float,args[0].split(':'))
    args=[f"{a+i*step:.3f}" for i in range(round((b-a)/step))]
p=Popen(['./Rainshower.exe','frames',*args],stdout=PIPE)
sheet=Image.new('RGB',(w*cols,(h+2)*((len(args)+cols-1)//cols)))
Path('_work').mkdir(exist_ok=True)
for i,t in enumerate(args):
    data=p.stdout.read(3840*2160*4)
    if len(data)!=3840*2160*4:raise SystemExit(p.wait() or 2)
    pic=Image.frombytes('RGBA',(3840,2160),data).convert('RGB')
    if w==3840:
        pic.save('_work/'+name+t+'.png')
        continue
    tile=pic.resize((w,h),Image.Resampling.LANCZOS)
    if len(args)>1:ImageDraw.Draw(tile).text((5,1),t,fill=(155,164,176))
    sheet.paste(tile,(i%cols*w,i//cols*(h+2)))
if w!=3840:sheet.save('_work/'+name+'.jpg',quality=96,subsampling=0)
sys.exit(p.wait())
