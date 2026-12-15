#!/usr/bin/env python3
"""Maestro de la propuesta B aprobada. Uso: python3 art/orbita_de_cobre.py salida.png.
No se ejecuta al jugar ni al construir el XDC: make.py utiliza directamente assets/logo.png.
"""
import argparse
import math
from pathlib import Path
from PIL import Image, ImageChops, ImageDraw, ImageFilter

SIZE = (272, 67)
# Contornos propios; el segundo grupo contiene los calados transparentes.
GLYPHS = {
    'V': ([(0,0),(6,0),(11,17),(16,0),(22,0),(12,24),(10,24)], []),
    'O': ([(6,0),(16,0),(21,4),(22,8),(22,16),(20,20),(16,24),(6,24),(2,21),(0,17),(0,7),(2,3)],
          [[(7,5),(15,5),(17,8),(17,16),(15,19),(7,19),(5,16),(5,8)]]),
    'Y': ([(0,0),(6,0),(11,10),(16,0),(22,0),(14,15),(14,24),(8,24),(8,15)], []),
    'A': ([(0,24),(7,2),(9,0),(15,0),(22,24),(16,24),(14,18),(8,18),(6,24)], [[(11,5),(14,13),(9,13)]]),
    'G': ([(4,0),(18,0),(22,4),(22,7),(17,7),(15,5),(7,5),(5,7),(5,17),(7,19),(15,19),(17,17),(17,15),
           (11,15),(11,11),(22,11),(22,20),(18,24),(4,24),(0,20),(0,4)], []),
    'E': ([(0,0),(21,0),(20,5),(6,5),(6,9),(18,9),(17,14),(6,14),(6,19),(21,19),(20,24),(0,24)], []),
    'R': ([(0,0),(17,0),(21,4),(21,11),(17,15),(15.5,15),(22,24),(15,24),(10,16),(6,16),(6,24),(0,24)],
          [[(6,4),(14,4),(16,6),(16,9),(14,11),(6,11)]]),
}

def draw():
    transparent = lambda: Image.new('RGBA', SIZE, (0,0,0,0))
    im=transparent();letters=Image.new('L',SIZE,0);pen=ImageDraw.Draw(letters)
    advance,lean=25.3,4.6;scale=257/(6*advance+22+lean)
    def point(i,p):
        x,y=p
        return round(7+scale*(i*advance+x+lean*(1-y/24))),round(15+32*y/24)
    for i,ch in enumerate('VOYAGER'):
        outer,holes=GLYPHS[ch];pen.polygon([point(i,p) for p in outer],fill=255)
        for hole in holes:pen.polygon([point(i,p) for p in hole],fill=0)
    cx,cy=point(1,(11,12));tilt=-.39
    def arc(start,end):
        points=[]
        for step in range(141):
            t=start+(end-start)*step/140;x=26*math.cos(t);y=6.8*math.sin(t)
            p=round(cx+x*math.cos(tilt)-y*math.sin(tilt)),round(cy+x*math.sin(tilt)+y*math.cos(tilt))
            if not points or p!=points[-1]:points.append(p)
        return points
    def shift(m,dy):
        a=Image.new('L',SIZE,0);a.paste(m,(0,dy));return a
    def paint(m,fill):im.paste(fill,(0,0,*SIZE),m)
    # Primero el arco lejano, luego la sombra, el canto de acero y la cara marfil de las letras.
    d=ImageDraw.Draw(im);d.line(arc(math.pi,2*math.pi),fill='#925540',width=3);d.line(arc(3.42,6.17),fill='#f0aa68',width=1)
    paint(shift(letters.filter(ImageFilter.MaxFilter(5)),3),'#122128');paint(shift(letters,3),'#586e78');paint(letters,'#e4dfc9')
    paint(ImageChops.subtract(letters,shift(letters,1)),'#f8eac4');paint(ImageChops.subtract(letters,shift(letters,-2)),'#d6d6bc')
    # Por último, el arco cercano y su reflejo pasan delante de la O. Ningún borde se suaviza.
    near=transparent();d=ImageDraw.Draw(near);d.line(arc(0,math.pi),fill='#122128',width=5);d.line(arc(0,math.pi),fill='#ce7546',width=3);d.line(arc(.38,2.55),fill='#f0aa68',width=2)
    im.alpha_composite(near);x,y=arc(0,0)[0];ImageDraw.Draw(im).rectangle((x-1,y-1,x+1,y+1),fill='#ffd582');return im

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('salida',type=Path);out=ap.parse_args().salida
    out.parent.mkdir(exist_ok=True,parents=True);draw().save(out,format='PNG',optimize=True)
