/* Secuencer juego de memoria
   Archivo: main.c
   Autor:   Omar Carabajal (c) 2018
   Fecha: 07/03/2018    18:04
   última modificacion: 15/12/26

   loop del juego

   Este programa es software libre: puedes redistribuirlo y/o modificarlo 
   bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
   o (a tu elección) cualquier versión posterior publicada por la 
   Free Software Foundation.
   Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
   consulta el archivo LICENSE incluido en la raíz del proyecto o visita
   <https://gnu.org>.
*/

#include "layout.h"
#include "score.h"
#include "game.h"
#include "board.h"
#include <ncurses.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
  char nick[11];
  char best_nick[11];
  int best_puntos;
  int i, j, ch;
  int puntos, play_again;
  Layout L;
  WINDOW *info, *score, *best;
  WINDOW *casilleros[3][3];

  play_again = 1;
  init_curses();
  L = calc_layout(filas, cols);

  if (!L.tam_min_ok) {
    mvprintw(filas / 2, 2, "Agranda la terminal, minimo 80x24");
    refresh();
    getch();
    endwin();
    return 0;
  }

  info = newwin(L.info_h, L.info_w, L.info_y, L.info_x);
  box(info, 0, 0);
  wrefresh(info);

  ask_nick(info, nick, 11);
  load_best(best_nick, &best_puntos);

  /* fondo + pantalla de inicio */
  clear();
  attron(A_BOLD);
  mvprintw(L.info_y + 6, L.info_x, "[Números 1-9] jugar  [q] salir");
  mvprintw(L.info_y + 8, L.info_x, "Mirá la secuencia y repetila");
  mvprintw(L.info_y + 10, L.info_x, "Apretá una tecla para empezar...");
  attroff(A_BOLD);
  refresh();

  puntos = 0;
  werase(info);
  box(info, 0, 0);
  wattron(info, A_BOLD | COLOR_PAIR(6));
  mvwprintw(info, 1, 2, "Nick: %s", nick);
  mvwprintw(info, 3, 2, "Score: %d", puntos);
  wattroff(info, A_BOLD | COLOR_PAIR(6));
  wrefresh(info);

  ch = getch();
  (void)ch;

  /* tablero */
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      casilleros[i][j] = newwin(L.cell_h, L.cell_w,
        L.board_y + i * L.cell_h,
        L.board_x + j * L.cell_w);
      box(casilleros[i][j], 0, 0);
      wbkgd(casilleros[i][j], A_BOLD | COLOR_PAIR(1));
      wrefresh(casilleros[i][j]);
    }
  }

  /* laterales */
  score = show_score(&L);
  best = show_high_score(&L);
  draw_score(score, puntos);
  draw_best(best, best_puntos, best_nick);

  /* logo */
  secuencer();

  while (play_again) {
    clear_board(casilleros);
    draw_score(score, 0);
    wrefresh(score);

    napms(700);                 /* espera antes de largar el primer numero */

    /* jugar */
    puntos = game_loop(casilleros, &L, score, info);

    if (puntos > best_puntos) {
      save_best(nick, puntos);
      best_puntos = puntos;
      strcpy(best_nick, nick);
      draw_best(best, best_puntos, best_nick);
      mvprintw(L.ayuda_y + 2, L.ayuda_x, "Nuevo record! %s - %d", nick, puntos);
      refresh();
      napms(1500);
    }

    mvprintw(L.ayuda_y + 1, L.ayuda_x, "Perdiste! Puntos: %d - Jugar de nuevo? s/n ", puntos);
    refresh();
    ch = getch();

    if (ch == 's' || ch == 'S') {
      play_again = 1;

      mvprintw(L.ayuda_y + 1, L.ayuda_x, "                                              ");
      mvprintw(L.ayuda_y + 2, L.ayuda_x, "                                              ");
      refresh();
    }
    else
      play_again = 0;
  }

  endwin();
  return 0;
}