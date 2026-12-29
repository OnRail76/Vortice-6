#!/usr/bin/env python3
"""VÓRTICE 6 · página «La revisión de diciembre» del Atlas, con el mismo estilo que tools/atlas_html.py.
   Genera build/atlas/novedades.html; tools/atlas_pdf.py la pasa a PDF y se añade al Atlas antes de la contraportada:
     python3 tools/atlas_novedades.py && python3 tools/atlas_pdf.py build/atlas/novedades.html build/atlas/novedades.pdf
   Las imágenes van en build/atlas/img (nov_michi_partida.png, nov_michi_sprite.png)."""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from atlas_title import atari
A = os.path.join(ROOT, 'build', 'atlas')
os.makedirs(os.path.join(A, 'tit'), exist_ok=True)
src = open(os.path.join(ROOT, 'tools', 'atlas_html.py')).read()
F = 'file:///usr/share/fonts/opentype/inter/'
CSS = src[src.index('CSS = """') + 9:src.index('""" % {\'F\': F}')] % {'F': F}
PAGINA = int(sys.argv[1]) if len(sys.argv) > 1 else 29

atari('LA REVISIÓN DE DICIEMBRE', os.path.join(A, 'tit', 'nov.png'), scale=4, grad='fuego')
atari('MICHI A BORDO', os.path.join(A, 'tit', 'nov_michi.png'), scale=4, grad='cian')

def mini(bandas, notas=''):
    """dibujo de una formación: 4 franjas, puntos = enemigos (x de entrada, franja)"""
    s = ['<svg viewBox="0 0 120 64" style="width:100%;height:auto;display:block;background:#05050b;border:1px solid #23243d;border-radius:1.5mm">']
    for b in range(4):
        s.append('<rect x="0" y="%d" width="120" height="15" fill="%s"/>' % (2 + 15 * b, '#0d0e20' if b % 2 else '#111232'))
    for x, b in bandas:
        y = 9.5 + 15 * b
        s.append('<path d="M%d %.1f l7 -4 l0 8 z" fill="#4fd6ff"/>' % (x, y))
    s.append('<text x="116" y="60" font-size="6" fill="#6c6f8f" text-anchor="end" font-family="I">%s</text>' % notas)
    s.append('</svg>')
    return ''.join(s)

FORM = [('Cadena', mini([(20, 1), (40, 2), (60, 1), (80, 2)], 'alterna dos franjas'),
         'La de siempre, más apretada: los enemigos se siguen como una serpiente entre dos franjas.'),
        ('Espejo', mini([(30, 1), (30, 2), (70, 1), (70, 2)], 'parejas simétricas'),
         'Parejas a la vez en dos franjas simétricas.'),
        ('Columna', mini([(30, 0), (38, 1), (46, 2)], 'tres franjas seguidas'),
         'Tres a la vez, una por franja, ligeramente escalonados.'),
        ('Flecha', mini([(30, 1), (54, 0), (54, 2)], 'punta y dos alas'),
         'La punta delante y las dos alas detrás.')]

cards = ''.join('<div class="card"><div class="tag">Formación</div><h4>%s</h4>%s<div class="cap" style="margin:1.4mm 0 0">%s</div></div>'
                % (n, svg, t) for n, svg, t in FORM)

body = f'''
<div class="kick">Memoria del proyecto · addenda</div>
<img class="tit" src="tit/nov.png" style="height:7.4mm">
<div class="rule"></div>
<p class="lead" style="font-size:10pt">Después de Red Abyss, Tony volvió a Vórtice 6 con lo aprendido allí: el sonido, las oleadas, las cápsulas, la Unidad Cero
y una tradición de la casa que faltaba.</p>
<div class="g2" style="margin-top:2mm">
<div>
<h3>Sonido</h3>
<ul>
<li><b>El eco ya no desafina.</b> El canal 4 repetía la melodía con un pequeño retraso. Al cambiar el acorde, esa nota atrasada
sonaba encima del acorde nuevo, y en el POKEY, con ondas cuadradas puras, dos notas a una segunda de distancia baten y suenan
atonales. Ahora el eco se calla cuando choca con el bajo o con la melodía.</li>
<li>Lo mismo con los acordes de fondo y la campana: callan si chocan con el bajo. La campana ya no sube dos octavas, donde el POKEY desafina medio semitono.</li>
<li>El disparo y el golpe suenan con ruido, como en Red Abyss: un tono puro que barre se mete en la música.</li>
</ul>
<h3>Oleadas de recreativa</h3>
<ul>
<li>Las oleadas salen en formación y, si las derribas enteras, dan un <b>BONUS de 1000</b>.</li>
<li>Cada formación busca franjas libres antes de salir; si el decorado no la deja, sale en cadena.</li>
<li>Nunca salen dentro del decorado. Un enemigo que se queda más de un cuarto de segundo dentro de una pared, donde las balas
no le llegan, revienta contra ella, sin puntos. Las patrullas plantadas se escapan si el decorado se les viene encima.</li>
<li>La Unidad Cero ya no frena la cola: antes se esperaba a que se fuera la anterior, y casi un tercio de las oleadas de las fases
3, 4 y 5 no llegaba a salir antes del jefe.</li>
</ul>
</div>
<div>
<div class="g2" style="gap:3mm">{cards}</div>
<h3>Cápsulas siempre alcanzables</h3>
<p>Una cápsula nace en un hueco libre y además con el <b>pasillo libre</b>, a su altura, desde la nave hasta ella. Como viaja con el
decorado, si nace así, la nave siempre puede llegar. Si una pared que se mueve la tapa, vuelve a colocarse en otro sitio.</p>
<h3>Unidad Cero, más dura</h3>
<p>Dispara en abanico de dos balas, cinco ráfagas en vez de tres, avisa antes y aguanta más golpes.</p>
</div></div>
<div class="g2" style="margin-top:0;align-items:start">
<div><img class="tit s" src="tit/nov_michi.png" style="height:5mm;margin:2mm 0 2.4mm">
<p>Michi, el gato de la casa, flota a la deriva en su casco espacial una vez por fase, siempre en un sitio alcanzable.
Tócalo y sube a bordo: <b>una vida más y 5000 puntos</b>, con su maullido. Las balas lo atraviesan: no hay forma de hacerle daño.</p>
<div style="display:flex;gap:4mm;align-items:center"><img src="img/nov_michi_sprite.png" style="image-rendering:pixelated;height:15mm;background:#05050b;border:1px solid #23243d;border-radius:1.5mm;padding:2mm">
<div class="cap" style="margin:0">Crema casi blanco, casco azul y ojos azul grisáceo, como los suyos. En el segundo cuadro guiña un ojo y mueve las orejas.</div></div>
</div>
<div><img class="shot" src="img/nov_michi_partida.png" style="height:50mm;object-fit:cover;object-position:50% 35%"><div class="cap">Michi en el desguace espacial, a la derecha de la nave.</div></div>
</div>
'''
foot = ('<div class="foot"><span><b>VÓRTICE 6</b> · CORAZÓN DEL VACÍO · ATLAS DEL PROYECTO</span><span>NOVEDADES · %d</span></div>' % PAGINA)
html = '<!doctype html><html><head><meta charset="utf-8"><style>%s</style></head><body><section class="page" style="font-size:8.9pt;line-height:1.38;padding-top:13mm">%s%s</section></body></html>' % (CSS, body, foot)
open(os.path.join(A, 'novedades.html'), 'w').write(html)
print('build/atlas/novedades.html')
