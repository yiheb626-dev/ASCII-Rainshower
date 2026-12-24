"""Store independent glyph shapes and per-character advances in em units."""
from PIL import Image,ImageDraw,ImageFont
from pathlib import Path

poem="""ゆっくりと煌きながら雨が降る|Langsam und schimmernd fiel ein Regen,
夕暮れの太陽が照らす中|In den die Abendsonne schien;
旅人は小道を歩いて行った|Der Wandrer schritt auf engen Wegen
暗い心とともに|Mit düstrer Seele drunter hin.
旅人は見た　大きな雨粒が光るのを|Er sah die großen Tropfen blinken
金色の陽光を過ぎ落ちる中に|Im Fallen durch den goldnen Strahl;
旅人は感じた　彼の額に冷たい雨粒が降るのを|Er fühlt’ es kühl aufs Haupt ihm sinken
そしてこう語った　震えるほどに甘い苦悩とともに|Und sprach mit schauernd süßer Qual:
今　私には分かる　虹が|Nun weiß ich, daß ein Regenbogen
私の頭上遙か高くに架かっていることを|Sich hoch um meine Stirne zieht,
私の辿った小道の上に虹のあることを|Den auf dem Pfad, den ich gezogen,
見えるよりずっと遠くからあることを|Die heitre Ferne spielen sieht.
しかし　ここで私の最も近くに立つ者は|Und die mir hier am nächsten stehen
私をよく知っていると思っている者ですら|Und wer mich scharf zu kennen meint,
それを見ることはできないのだ|Sie können selber doch nicht sehen,
私をとても暖かく照らす虹のことを|Wie er versöhnend ob mir scheint.
だからきっと　別の日々がやって来て|So wird, wenn andre Tage kommen,
今日というこの日を晴れ渡る気持ちと振り返るとき|Die sonnig auf dies Heute sehn,
私の遠く　色褪せた名前の上に|Ob meinem fernen, bleichen Namen
栄光の虹が架かるのだろう|Der Ehre Regenbogen stehn.
驟雨の狭間|RAINSHOWER
Abendregen|GOTTFRIED KELLER
Silentroom|MUSIC
驟雨の狭間|SILENTROOM   /   RAINSHOWER"""
def font(s,n,w=None):
    f=ImageFont.truetype(s,n)
    if w: f.set_variation_by_axes([w])
    return f
import numpy as np
base=Path("assets")
asc=Image.new('L',(256,240))
d=ImageDraw.Draw(asc)
for i in range(32,127):
    f=font("consolab.ttf",27)
    d.text((i%16*16+8,i//16*30+14),chr(i),font=f,fill=255,anchor="mm")
(base/'type.r8').write_bytes(asc.tobytes())
sheet=Image.new('L',(4096,4096))
draw=ImageDraw.Draw(sheet)
layout=np.zeros((48,64,4),dtype='<f4')
faces=[font("NotoSerifSC-VF.ttf",174,460),font("arial.ttf",174),font("times.ttf",174),font("YuGothM.ttc",174)]
codes={}
with (base/'lengths.txt').open('w') as lengths:
    for i,cue in enumerate(poem.splitlines()):
        for j,row in enumerate(cue.split('|')):
            face=(1 if j else 2 if i in (21,22) else 0 if i>=20 else 3)
            f=faces[face]
            tracking=(.154 if i>=20 else .107) if j else (.25 if i in (20,23) else .087)
            advances=[f.getlength(ch)/174+tracking for ch in row]
            length=sum(advances)-tracking
            print(round(length,6),file=lengths,end='\n' if j else ' ')
            x=-.5*length
            for k,(c,adv) in enumerate(zip(row,advances)):
                key=(face,c)
                if key not in codes:
                    code=len(codes)+1;codes[key]=code
                    assert code<256
                    draw.text((code%16*256+128,code//16*256+128),c,font=f,fill=255,anchor='mm',stroke_width=1 if face==3 else 0)
                layout[2*i+j,k]=[codes[key],x+(adv-tracking)*.5,k/max(1,len(row)-1),len(row)]
                x+=adv
print(len(codes),"individual glyphs")
(base/'alphabet.r8').write_bytes(sheet.tobytes())
layout.tofile(base/'layout.f32')

