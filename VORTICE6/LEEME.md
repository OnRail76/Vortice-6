# VÓRTICE 6 · CORAZÓN DEL VACÍO

Euroshooter de scroll horizontal para Atari XL/XE (64 KB). Tiene cinco fases, cinco jefes y tres dificultades.

© 2026 · Tony C. Ware

- **Dirigido y diseñado por:** Tony C. Ware
- **Gráficos, fases y música:** Tony C. Ware
- **Programa y asistencia:** GPT y Claude

## Contenido del paquete

| Fichero | Qué es |
|---|---|
| `vortice6.atr` | **Juego completo en disco.** Doble densidad (180 KB) y autoarrancable, sin DOS (701 de 717 sectores). Incluye la intro, las 5 fases encadenadas y el final. |
| `vortice6.car` | **Juego completo en cartucho.** Formato AtariMax 8 Mbit (1 MB, tipo CAR 42), con cargas instantáneas. |
| `VORTICE6_Atlas.pdf` | El Atlas del proyecto: carátulas, historia, instrucciones ilustradas, fases, enemigos, jefes, Unidad Cero, memoria técnica, inspiración y créditos. |
| `xex/` | La intro, cada fase y el final por separado, en `.xex`. Cada fase también va en `.atr` de densidad simple. |
| `xex/prueba/` | Cada fase con la nave invencible, para verla entera. |
| `musica/` | Los temas grabados del emulador. |
| `capturas/` | Pantallas de la versión final. |
| `fuentes/` | Todo el código y los dibujos. `build_disco.sh` reconstruye todo: XEX, disco y cartucho. |

## Para jugar

- **Disco:** enciende el Atari con `vortice6.atr` en la unidad 1. Necesita una disquetera de doble densidad (XF551, 1050 ampliada), SIO2SD, SIO2PC, FujiNet o un emulador.
- **Cartucho:** en un emulador, elige el tipo *AtariMax 8 Mbit*. En un Atari real, grábalo en un cartucho flash AtariMax de 8 Mbit o compatible.
- **Controles:**
  - Joystick en el puerto 1 para mover la nave.
  - FIRE para disparar; si lo mantienes pulsado, el disparo es automático.
  - En el título, izquierda y derecha cambian la dificultad.
- El juego está pensado para NTSC (60 Hz). En PAL funciona, algo más lento.

Las instrucciones completas están en el Atlas.

## Cambios de esta versión (revisión final)

### Revisión de diciembre: lo aprendido en Red Abyss

- **Sonido:** la música ya no suena atonal a ratos.
  - El canal del eco repetía la melodía con retraso. Al cambiar el acorde, la nota atrasada sonaba encima del acorde nuevo, y en el POKEY (ondas cuadradas puras) eso bate y desafina. Ahora el eco se calla cuando choca con el bajo o con la melodía.
  - Lo mismo con los acordes de fondo y la campana del canal 4. La campana ya no sube dos octavas, donde el POKEY desafina medio semitono.
  - El disparo y el golpe suenan con ruido, como en Red Abyss.
  - La banda sonora de `musica/` está regrabada con estos cambios (la del final no cambia).
- **Oleadas de recreativa:**
  - Salen en formación: cadena, espejo (parejas simétricas), columna y flecha. Si derribas una oleada entera de tres o más, BONUS de 1000.
  - Cada formación busca franjas libres antes de salir; si el decorado no la deja, sale en cadena.
  - La Unidad Cero ya no frena la cola: antes se esperaba a que se fuera la anterior y casi un tercio de las oleadas de las fases 3, 4 y 5 no llegaba a salir antes del jefe. Ahora salen todas o casi todas.
  - Las fases 3, 4 y 5 ya no repiten cada oleada en otra franja (solo las de patrón, los escribas y los centinelas); las demás salen en formación.
  - Las patrullas plantadas se escapan si el decorado se les viene encima.
- **Cápsulas siempre alcanzables:** nacen en hueco libre y con el pasillo libre, a su altura, desde la nave hasta ellas. Si una pared que se mueve las tapa, se vuelven a colocar.
- **Unidad Cero más dura:** abanico de dos balas, cinco ráfagas en vez de tres, dispara antes y aguanta más golpes.
- **MICHI:** una vez por fase flota a la deriva en su casco espacial, siempre en sitio alcanzable. Tócalo: una vida más (hasta 9) y 5000 puntos. Las balas no le hacen nada.
- **Memoria:** las variables de las fases pasan a $9840 (tras las tablas DLI) y el código puede llegar a $93FF; la intro guarda el panel comprimido en el hueco antes de la imagen. El disco sigue en 180 KB (712 de 717 sectores).
- **Atlas:** página nueva «La revisión de diciembre» antes de la contraportada.

- **Panel de mando:** el título del disco y del cartucho es ahora el panel de la nave. Tiene:
  - un monitor con barrido;
  - la ruta de los 5 mundos, que recorre la Vórtice 6;
  - luces de consola;
  - EUROSHOOTER EN 8 BITS REDEFINIDO latiendo bajo el logotipo.

  Izquierda y derecha cambian la dificultad; FIRE despega. Si nadie toca nada unos 40 s, vuelve la intro.
- **Intro:** dura un minuto e incluye la historia, que se escribe letra a letra. FIRE la salta.
- **Truco de los créditos:** en el panel, arriba, arriba y FIRE muestra solo los créditos del final y vuelve al panel.
- **Créditos:** ya suben suaves, sin dar saltos.
- **Arreglo:** el MODO INVENCIBLE podía quedarse puesto en el título al volver de una partida completa. Ahora el truco se apaga al terminar el juego y el récord siempre se ve.
- **Jefes:**
  - THALASSA llama a sus crías.
  - El Tríptico hace llover escoria.
  - El Corazón Nulo alterna su aspiración con la sangre nueva.
  - FERRUM-9 y SATURNUS no cambian.
- **Oleadas:** cinco patrones nuevos (por detrás, bucle, patrulla, carga y escalera).
- **Unidad Cero:** solo aparece donde hay sitio y se le puede disparar, y se retira si el decorado se le echa encima.
- **Sonido al empezar partida (diciembre 2026):** al pasar del panel a una fase (o de una fase a la siguiente) ya no suena un chirrido mientras sale el cartel de la fase: el programa de la fase arrancaba con restos de sonido en memoria. Además, el cargador del disco silencia el pitido de la carga (SIO) en máquinas reales.
- **Enemigos y decorado (diciembre 2026):** las oleadas ya no salen dentro del decorado ni por franjas tapadas.
  - Primero buscan su franja o la vecina libre de lado a lado; si no, otra franja libre; si no, una franja con la entrada libre.
  - Si todas están tapadas, la oleada espera; si en 1,5 s no hay sitio, el resto de esa oleada se pierde.
  - Un enemigo que se queda dentro del decorado más de un cuarto de segundo (allí las balas no le llegan) revienta contra él, sin puntos. Cruzar una columna fina no cuenta.
- **Puertas de rayos de Saturno:** se encienden y se apagan; ya no se destruyen.
- **Pinzas y muros de fuego:** dejan siempre su hueco en medio.
- **Fase 2:** el leviatán del abismo ya se ve.
- **Atlas:** nuevas ilustraciones (ficha técnica, piloto, nave en vuelo nocturno y carátula pintada) y páginas de oleadas y del panel.

## Probado

Todo se ha probado en el emulador atari800:

- Partida automática encadenada en disco y en cartucho: intro, panel, las 5 fases, final y vuelta al panel con el récord. Se comprobó que pasan bien los puntos, las naves, el láser, el escudo, la dificultad y el récord.
- De un GAME OVER, vuelta al panel; y si el panel se queda quieto, vuelve la intro.
- Las balas enemigas siguen viéndose en las 5 fases con las oleadas nuevas.
- Enemigos y decorado: partidas automáticas de las 5 fases contando cuánto tiempo pasan los enemigos dentro del decorado; con el cambio, casi ninguno se queda dentro, y salen casi tantos como antes (algo menos en la fase 3, donde el decorado tapa más). La velocidad del juego no empeora.
- Arranque en PAL: panel de mando y partida.
- Revisión de diciembre: `tools/bot.c` (el bot de Red Abyss adaptado) juega cada fase esquivando de verdad. Con él se midieron las formaciones que salen y las que caen a cadena, las oleadas que llegan a salir antes del jefe, los enemigos que revientan contra el decorado, que MICHI aparece en las 5 fases y que se recoge (sube la vida), y el paso de la fase 1 a la 2 en el disco. También se comprobaron la intro, el panel y el final en disco y en cartucho, y que el disparo no daña a MICHI.
- Desde `fuentes/`, el disco, el cartucho y los XEX se reconstruyen idénticos byte a byte.

No se ha probado en un Atari real.
