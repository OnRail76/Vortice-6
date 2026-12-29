/* bot de Vórtice 6 (adaptado del de Red Abyss): juega una fase leyendo la memoria del emulador.
   bot juego.xex etiquetas.lbl cuadros semilla
   Esquiva decorado, enemigos y balas mirando 26 cuadros por delante, dispara casi siempre
   y va a por las cápsulas y MICHI. Informa de vidas perdidas, recogidas y de los contadores de prueba
   ($05F0..$05F9 en las versiones instrumentadas). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "libatari800.h"
static UBYTE *m; static char N[5000][32]; static int V[5000], nl;
static int L(const char *s) { for (int i = 0; i < nl; i++) if (!strcmp(N[i], s)) return V[i]; return -1; }
static int aRL, aRH, aS0, aF;
static int solid(int x, int y, int adv) {
    int b = (x + m[aF] + adv - 35) >> 2, r = (y - 42) >> 3;
    if (y < 42 || r > 19) return 1;
    if (b < 0 || b > 47) return 0;
    int c = m[(m[aRL + r] + 256 * m[aRH + r] + b) & 0xffff] & 0x7f;
    return c >= m[aS0];
}
int main(int c, char **v) {
    FILE *f = fopen(v[2], "r"); char l[200];
    while (fgets(l, 200, f)) { unsigned a; char n[64]; if (sscanf(l, "al %x .%63s", &a, n) == 2 && nl < 5000) { strncpy(N[nl], n, 31); V[nl++] = a; } }
    fclose(f);
    int tot = atoi(v[3]); srand(atoi(v[4]));
    char *a[] = {"-xl", "-ntsc", "-nobasic", v[1], NULL};
    if (!libatari800_init(4, a)) return 1;
    input_template_t in; m = libatari800_get_main_memory_ptr();
    aRL = L("ROWLL"); aRH = L("ROWLH"); aS0 = L("solid0"); aF = L("fine");
    int shipx = L("shipx"), shipy = L("shipy"), OT = L("OT"), OX = L("OX"), OY = L("OY"), OWID = L("OWID"), OHIT = L("OHIT");
    int e0x = L("e0x"), e0y = L("e0y"), e0dx = L("e0dx"), e0dy = L("e0dy"), e1x = L("e1x"), e1y = L("e1y"), e1dx = L("e1dx"), e1dy = L("e1dy");
    int lives = L("lives"), frame = L("frame"), scroll = L("scroll"), state = L("state"), lag = L("lag");
    setvbuf(stdout, 0, _IOLBF, 0);
    int pasos = 0, tapados = 0, visto = 0; int pl = -1, hold = 0, lost = 0, still = 0, pf = -1, lagt = 0, plag = 0, played = 0;
    for (int k = 0; k < tot; k++) {
        libatari800_clear_input_array(&in);
        int sx = m[shipx], sy = m[shipy];
        if (k > 150 && k % 2 == 0) {
            int best = 4; double bs = -1e9, ty = 118, tw = 0; int tx = 70, bd = 999;
            for (int i = 0; i < 8; i++) { int t = m[OT + i]; if (!t || t == 5) continue; int d = m[OX + i] - sx;
                if (d > -8 && d < bd) { if (t == 3 || t == 4 || t == 12) { bd = d / 3; ty = m[OY + i] - 1; tw = 6; tx = m[OX + i] - 16; } else if (d > 0) { bd = d; ty = m[OY + i]; tw = 1; } } }
            for (int dd = 0; dd < 9; dd++) {
                int dx = (dd % 3 - 1) * 2, dy = (dd / 3 - 1) * 2; double s = 0, x = sx, y = sy;
                for (int t = 1; t <= 26; t++) {
                    if (t <= 12) { x += dx; y += dy; }
                    if (x < 50) x = 50; if (x > 176) x = 176; if (y < 48) y = 48; if (y > 189) y = 189;
                    int adv = m[scroll] ? t / 2 : 0; double w = 30.0 / (t + 3); int X = x, Y = y;
                    if (solid(X + 12, Y + 6, adv) || solid(X + 7, Y + 9, adv) || solid(X + 6, Y + 2, adv) || solid(X + 1, Y + 6, adv) || solid(X + 18, Y + 6, adv)) s -= w * 9;
                    for (int i = 0; i < 8; i++) { int o = m[OT + i]; if (!o || o == 5 || o == 3 || o == 4 || o == 12) continue;
                        double ox = m[OX + i] - 1.7 * t, oy = m[OY + i];
                        if (ox < x + 17 && ox + m[OWID + o] + 4 > x && oy < y + 12 && oy + m[OHIT + o] + 4 > y) s -= w * 8; }
                    for (int b = 0; b < 2; b++) { int bx = m[b ? e1x : e0x]; if (!bx) continue;
                        double X2 = bx + (signed char)m[b ? e1dx : e0dx] * t, Y2 = m[b ? e1y : e0y] + (signed char)m[b ? e1dy : e0dy] * t / 2.;
                        if (X2 + 6 > x && X2 < x + 17 && Y2 + 5 > y && Y2 < y + 13) s -= w * 8; }
                }
                s -= tw * fabs(y - ty) * .35; s -= fabs(x - tx) * .12; s -= fabs(y - 118) * .02; s += (rand() % 100) / 200.;
                if (s > bs) { bs = s; best = dd; }
            }
            int dx = best % 3 - 1, dy = best / 3 - 1; hold = (dy < 0 ? 1 : dy > 0 ? 2 : 0) | (dx < 0 ? 4 : dx > 0 ? 8 : 0);
        }
        if (getenv("SEEK")) for (int i = 0; i < 8; i++) if (m[OT + i] == 12 || m[OT + i] == 3 || m[OT + i] == 4) {   /* va derecho a por ella */
            int ty = m[OY + i] - 1, tx = m[OX + i] - 12; hold = (sy > ty + 1 ? 1 : sy < ty - 1 ? 2 : 0) | (sx > tx + 2 ? 4 : sx < tx - 2 ? 8 : 0); break; }
        in.joy0 = k > 150 ? hold : 0; in.trig0 = (k % 16) < 13;
        for (int i = 0; i < 8; i++) if ((m[OT + i] == 12 || m[OT + i] == 3 || m[OT + i] == 4) && k % 8 == 0) {   /* ¿pasillo libre hasta la cápsula? */
            int my = m[OY + i] + 4, mx = m[OX + i], blk = 0; for (int x = sx + 12; x < mx - 4; x += 4) if (solid(x, my, 0)) blk = 1;
            pasos++; tapados += blk; if (m[OT + i] == 12) { visto = 1; if (getenv("VERMICHI")) printf("  %6d MICHI %d,%d nave %d,%d tapado %d\n", k, mx, m[OY + i], sx, sy, blk); } }
        if (getenv("VEROLA") && k % 200 == 0) printf("  %6d wv %d spn %d spt %d frm %d spm %d sbt1 %d pcap %d ucp %d col %d\n", k, m[L("wv")], m[L("spn")], m[L("spt")], m[L("spfrm")], m[L("spm")], m[L("sbt")+1], m[L("pcap")], m[L("ucpend")], m[L("coarse")]+256*m[L("coarse")+1]);
        if (getenv("VEROT") && k % 25 == 0) { printf("  %6d OT:", k); for (int i = 0; i < 8; i++) printf(" %d", m[OT + i]); printf(" nave %d,%d vidas %d\n", sx, sy, m[lives]); }
        if (pl >= 0 && m[lives] < pl) { lost++; played = 1; }
        pl = m[lives];
        if (plag != m[lag]) { lagt += (m[lag] - plag) & 255; plag = m[lag]; }
        if (m[frame] == pf) { if (++still == 300) { printf("COLGADO en %d\n", k); break; } } else still = 0; pf = m[frame];
        if (getenv("FOTO") && k > 0 && k % atoi(getenv("FOTO")) == 0) { char nm[64]; sprintf(nm, "foto%06d.raw", k); FILE *o = fopen(nm, "wb"); fwrite(libatari800_get_screen_ptr(), 1, 384 * 240, o); fclose(o); }
        libatari800_next_frame(&in);
    }
    printf("cápsulas/MICHI a la vista %d muestras, con pasillo tapado %d · michi visto %d · ", pasos, tapados, visto); printf("vidas perdidas %d · cuadros perdidos %d · estado %d · salen %d enterr %d salt %d michi_recogido %d bonus %d michi_sale %d capP %d capS %d ganadas %d\n",
           lost, lagt, m[state], m[0x5F0], m[0x5F1], m[0x5F2], m[0x5F3], m[0x5F4], m[0x5F6], m[0x5F7], m[0x5F8], m[0x5F9]); printf("oleada %d · michi en cola %d · formaciones a cadena %d · miembros en formación %d · franjas que fallan %d %d %d %d\n", m[L("wv")], m[0x5F5], m[0x5FA], m[0x5FB], m[0x5FC], m[0x5FD], m[0x5FE], m[0x5FF]);
    if (getenv("VERTIPOS")) { printf("revientan por tipo:"); for (int t = 0; t < 13; t++) if (m[0x5E0 + t]) printf(" %d:%d", t, m[0x5E0 + t]); printf(" · con patrón %d\n", m[0x5EF]); }
    return 0;
}
