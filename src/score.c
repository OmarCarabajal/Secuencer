/*
 Secuencer juego de memoria
 Archivo: score.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   05/04/2018 
 última modificacion: 15/12/26

 dibuja el tablero

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#include <stdio.h>
#include <string.h>
#include "score.h"

/* Ventana lateral izquierda - YOUR SCORE */
WINDOW *show_score(Layout *L)
{
  WINDOW *w;
  w = newwin(L->left_h, L->left_w, L->left_y, L->left_x);
  box(w, 0, 0);
  wrefresh(w);
  return w;
}

/* Ventana lateral derecha - HIGH SCORE */
WINDOW *show_high_score(Layout *L)
{
  WINDOW *w;
  w = newwin(L->right_h, L->right_w, L->right_y, L->right_x);
  box(w, 0, 0);
  wrefresh(w);
  return w;
}

/* ===== Nick y record ===== */

void ask_nick(WINDOW *w, char *nick, int max)
{
  int y, x;
  y = getmaxy(w) / 2 - 1;
  x = 2;

  werase(w);
  box(w, 0, 0);
  mvwprintw(w, y, x, "Nick: ");
  wrefresh(w);

  echo();
  curs_set(1);
  wgetnstr(w, nick, max - 1);
  noecho();
  curs_set(0);

  if (nick[0] == '\0')
    strcpy(nick, "ROCO");

  werase(w);
  box(w, 0, 0);
  wrefresh(w);
}

int load_best(char *nick, int *puntos)
{
  FILE *f;
  int ok;

  f = fopen("best.txt", "r");
  if (!f) {
    strcpy(nick, "---");
    *puntos = 0;
    return 0;
  }

  ok = fscanf(f, "%s %d", nick, puntos);
  nick[10] = '\0';
  fclose(f);

  if (ok != 2) {
    strcpy(nick, "---");
    *puntos = 0;
    return 0;
  }
  return 1;
}

void save_best(char *nick, int puntos)
{
  FILE *f;

  f = fopen("best.txt", "w");
  if (!f) return;

  fprintf(f, "%s %d\n", nick, puntos);
  nick[10] = '\0';
  fclose(f);
}

/* ===== Logo grande de abajo ===== */

void secuencer(void)
{
  float y, x;
  int ancho_logo;

  ancho_logo = 54;

  x = (cols - ancho_logo) / 2;
  y = filas - 5;

  attron(A_BOLD | COLOR_PAIR(5));
  mvprintw(y, x + 1, "%s", " ____   __    __    _  _  ___    __    __    __   ___");
  mvprintw(y + 1, x + 1, "%s", "(_ -< / -_) /   ) / // / / -_) / _ \\ /   ) / -_)   __)");
  mvprintw(y + 2, x, "%s", "/____/ \\__/  \\___  \\ __/  \\__/ /_//_/ \\__   \\__/ _/  /");
  refresh();
  attroff(A_BOLD | COLOR_PAIR(5));
}

/* ===== Numeros grandes de los laterales, tal cual los tenias vos ===== */

void ce(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "   _____");
  mvwprintw(sc, y + 1, x, "%s", "  /    /");
  mvwprintw(sc, y + 2, x, "%s", " //  // ");
  mvwprintw(sc, y + 3, x, "%s", "/____/ ");
}

void u(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "    _");
  mvwprintw(sc, y + 1, x, "%s", "  / /");
  mvwprintw(sc, y + 2, x, "%s", " / / ");
  mvwprintw(sc, y + 3, x, "%s", "/_/ ");
}

void d(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", " ___");
  mvwprintw(sc, y + 1, x, "%s", "/   /");
  mvwprintw(sc, y + 2, x, "%s", " / /");
  mvwprintw(sc, y + 3, x, "%s", "/___/");
}

void t(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "   _____");
  mvwprintw(sc, y + 1, x, "%s", "  /___ /");
  mvwprintw(sc, y + 2, x, "%s", " __/_ / ");
  mvwprintw(sc, y + 3, x, "%s", "/____/");
}

void c(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "   _   _");
  mvwprintw(sc, y + 1, x, "%s", "  //  //");
  mvwprintw(sc, y + 2, x, "%s", "   /  / ");
  mvwprintw(sc, y + 3, x, "%s", "  /__/");
}

void ci(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "   ____");
  mvwprintw(sc, y + 1, x, "%s", "  /    ");
  mvwprintw(sc, y + 2, x, "%s", "  ---");
  mvwprintw(sc, y + 3, x, "%s", " ____/");
}

void s(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "   __");
  mvwprintw(sc, y + 1, x, "%s", "  / /");
  mvwprintw(sc, y + 2, x, "%s", " /  _ ");
  mvwprintw(sc, y + 3, x, "%s", "/___/");
}

void si(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "   _____");
  mvwprintw(sc, y + 1, x, "%s", "  /__  /");
  mvwprintw(sc, y + 2, x, "%s", "    / / ");
  mvwprintw(sc, y + 3, x, "%s", "   /_/");
}

void o(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", "   ____");
  mvwprintw(sc, y + 1, x, "%s", "  /   /");
  mvwprintw(sc, y + 2, x, "%s", " /---/");
  mvwprintw(sc, y + 3, x, "%s", "/___/");
}

void n(WINDOW *sc, int y, int x)
{
  mvwprintw(sc, y, x, "%s", " _____");
  mvwprintw(sc, y + 1, x, "%s", "/_   /");
  mvwprintw(sc, y + 2, x, "%s", "    /   ");
  mvwprintw(sc, y + 3, x, "%s", " __/");
}

void draw_big_digit(WINDOW *sc, int dig, int y, int x)
{
  switch (dig) {
    case 0: ce(sc, y, x); break;
    case 1: u(sc, y, x); break;
    case 2: d(sc, y, x); break;
    case 3: t(sc, y, x); break;
    case 4: c(sc, y, x); break;
    case 5: ci(sc, y, x); break;
    case 6: s(sc, y, x); break;
    case 7: si(sc, y, x); break;
    case 8: o(sc, y, x); break;
    case 9: n(sc, y, x); break;
    default: break;
  }
}

/* ===== YOUR SCORE - verde, con numero grande amarillo ===== */

void print_score(WINDOW *score, int *puntos)
{
  char cpuntos[16];
  float y, x, yt, xty, xts;
  int p;
  size_t i;
  p = *puntos;

  yt = 3;
  y = 17.0, x = 16.0;
  xty = 7.0, xts = 4.9;

  wattron(score, A_BOLD | COLOR_PAIR(8));
  mvwprintw(score, yt, xty, "%s", "__   __   __          ___");
  mvwprintw(score, yt + 1, xty, "%s", "\\_\\ / / /   / /   /    __)");
  mvwprintw(score, yt + 2, xty, "%s", "   / /  \\__/  \\__/ _/  /");
  mvwprintw(score, yt + 3, xty, "%s", "  /_/ ");
  wrefresh(score);

  mvwprintw(score, yt + 6, xts, "%s", "  ____   __    __    ___    __");
  mvwprintw(score, yt + 7, xts, "%s", " (_ -< /   ) /   /    __) / -_) ");
  mvwprintw(score, yt + 8, xts, "%s", "/____/ \\___  \\__/ _/  /   \\__/ ");
  wrefresh(score);
  wattroff(score, COLOR_PAIR(8));

  wattron(score, COLOR_PAIR(5)); 
  if (*puntos > 9) {
    x = 12.0;
    snprintf(cpuntos, sizeof(cpuntos), "%d", p);
    for (i = 0; i < strlen(cpuntos); i++) {
      if (i == 1)
        x = 17.0;
      draw_big_digit(score, cpuntos[i] - '0', y, x);
    }
  } else {
    draw_big_digit(score, p, y, x);
  }
  wattroff(score, A_BOLD | COLOR_PAIR(5));
  curs_set(0);
  wrefresh(score);
}

/* ===== HIGH SCORE - amarillo ===== */

void print_high_score(WINDOW *score)
{
  float yw, xw;
  yw = 3, xw = 3;

  wattron(score, A_BOLD | COLOR_PAIR(5));
  mvwprintw(score, yw, xw + 6.5, "%s", "  _  _  __   __   _  _");
  mvwprintw(score, yw + 1, xw + 6.5, "%s", " //_ / / / /  _  //_ /");
  mvwprintw(score, yw + 2, xw + 6.5, "%s", "/_  / /_/  \\__/ /_  /");
  wrefresh(score);

  mvwprintw(score, yw + 5, xw + 1.9, "%s", "  ____   __    __    ___    __");
  mvwprintw(score, yw + 6, xw + 1.9, "%s", " (_ -< /   ) /   /    __) / -_) ");
  mvwprintw(score, yw + 7, xw + 1.9, "%s", "/____/ \\___  \\__/ _/  /   \\__/ ");
  wrefresh(score);
  wattroff(score, A_BOLD | COLOR_PAIR(5));
}

void draw_score(WINDOW *w, int puntos)
{
  int p;
  p = puntos;
  werase(w);
  box(w, 0, 0);
  print_score(w, &p);
}

void draw_best(WINDOW *w, int mayor, const char *nombre)
{
  int p, x;
  int h, ancho;
  int i, k;
  char buf[16];
  char separado[64];

  p = mayor;
  werase(w);
  box(w, 0, 0);
  print_high_score(w);

  wattron(w, A_BOLD | A_BLINK | COLOR_PAIR(8));
  if (p > 9) {
    snprintf(buf, sizeof(buf), "%d", p);
    for (i = 0; buf[i] != '\0'; i++) {
      x = (i == 0) ? 12 : 17;
      draw_big_digit(w, buf[i] - '0', 17, x);
    }
  } else {
    draw_big_digit(w, p, 17, 16);
  }
  wattroff(w, A_BOLD | A_BLINK | COLOR_PAIR(8));

  if (nombre && nombre[0] != '\0') {
    getmaxyx(w, h, ancho);
    separado[0] = '\0';
    k = 0;
    for (i = 0; nombre[i] != '\0' && k < 60; i++) {
      separado[k++] = nombre[i];
      separado[k++] = ' ';
    }
    if (k > 0) separado[k - 1] = '\0';
    wattron(w, A_BOLD | COLOR_PAIR(4));
    mvwprintw(w, h - 3, (ancho - (int)strlen(separado)) / 2, "%s", separado);
    wattroff(w, A_BOLD | COLOR_PAIR(4));
  }
  wrefresh(w);
}