/*
 Secuencer juego de memoria
 Archivo: game.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   17/03/2018 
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
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "score.h"
#include "board.h"
#include "sonido.h"

int random_cell(void) {
  return 1 + rand() % 9;
}

int fila_de(int num) {
  int f;
  if (num >= 7) f = 0;
  else if (num >= 4) f = 1;
  else f = 2;

  return f;
}

int columna_de(int num) {
  int c;
  if (num == 1 || num == 4 || num == 7) c = 0;
  else if (num == 2 || num == 5 || num == 8) c = 1;
  else c = 2;

  return c;
}

int game_loop(WINDOW *casilleros[][3], Layout *L, WINDOW *score, WINDOW *info) {
  int i, j;
  int tam, usr;
  int puntos;
  int jugando;
  int *maq;
  int *f, *c;

  tam = 1;
  puntos = 0;
  jugando = 1;
  i = 0;

  maq = (int *)malloc(sizeof(int));
  f = (int *)malloc(sizeof(int));
  c = (int *)malloc(sizeof(int));

  if (!maq || !f || !c) {
    free(maq);
    free(f);
    free(c);
    return 0;
  }

  srand(time(NULL));
  clear_board(casilleros);

  while (jugando) {
    maq = (int *)realloc(maq, tam * sizeof(int));
    f = (int *)realloc(f, tam * sizeof(int));
    c = (int *)realloc(c, tam * sizeof(int));

    if (!maq || !f || !c) {
      break;
    }

    maq[i] = random_cell();
    f[i] = fila_de(maq[i]);
    c[i] = columna_de(maq[i]);

    napms(100);

    /* Secuencia de la maquina */
    for (j = 0; j < i + 1; j++) {
      show_cell_num(casilleros, L, maq[j], f[j], c[j]);
      set_snd(maq[j]);
      napms(400);
      clear_board(casilleros);
    }

        /* Secuencia del usuario */
    for (j = 0; j < i + 1; j++) {
      wattron(casilleros[f[j]][c[j]], A_BOLD | COLOR_PAIR(2));
      usr = wgetch(casilleros[f[j]][c[j]]) - '0';
      wattroff(casilleros[f[j]][c[j]], A_BOLD | COLOR_PAIR(2));

      show_cell_num(casilleros, L, usr, f[j], c[j]);
      set_snd(usr);
      napms(200);
      clear_board(casilleros);

      if (usr != maq[j]) {
        set_snd_fail();
        jugando = 0;
        break;
      }
    }

    if (!jugando) {
      break;
    }

    puntos++;
    draw_score(score, puntos);
    wrefresh(score);

    /* actualizar ventanita info de arriba, en tiempo real */
    wattron(info, A_BOLD | COLOR_PAIR(6));
    mvwprintw(info, 3, 2, "Score: %d  ", puntos);
    wattroff(info, A_BOLD | COLOR_PAIR(6));
    wrefresh(info);

    napms(500);

    tam++;
    i++;
  }

  free(maq);
  free(f);
  free(c);

  return puntos;
}