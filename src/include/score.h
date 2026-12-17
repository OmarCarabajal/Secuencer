/*
 Secuencer juego de memoria
 Archivo: score.h
 Autor:   Omar Carabajal (c) 2018
 Fecha: 15/03/2018   
 última modificacion: 15/12/26

 header score

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/

#ifndef SCUENCER_SCORE_H
#define SCUENCER_SCORE_H
#include "layout.h"
#include <ncurses.h>

WINDOW *show_score(Layout *L);
WINDOW *show_high_score(Layout *L);
void ask_nick(WINDOW *w, char *nick, int max);
int load_best(char *nick, int *puntos);
void save_best(char *nick, int puntos);
void draw_score(WINDOW *w, int puntos);
void draw_high_title(WINDOW *w);
void draw_best(WINDOW *w, int mayor, const char *nombre);
void ce(WINDOW *sc, int y, int x);
void u(WINDOW *sc, int y, int x);
void d(WINDOW *sc, int y, int x);
void t(WINDOW *sc, int y, int x);
void c(WINDOW *sc, int y, int x);
void ci(WINDOW *sc, int y, int x);
void s(WINDOW *sc, int y, int x);
void si(WINDOW *sc, int y, int x);
void o(WINDOW *sc, int y, int x);
void n(WINDOW *sc, int y, int x);
void draw_big_digit(WINDOW *sc, int dig, int y, int x);
void print_score(WINDOW *score, int *puntos);
void print_high_score(WINDOW *score);
void draw_score(WINDOW *w, int puntos);
void draw_best(WINDOW *w, int mayor, const char *nombre);
void secuencer(void);

#endif