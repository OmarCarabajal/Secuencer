/*
 Secuencer juego de memoria
 Archivo: layout.c
 Autor:   Omar Carabajal (c) 2018
 Fecha:   4/04/2018 
 última modificacion: 15/12/26

 calcula el tablero en forma dnámica

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#include "layout.h"
#include <ncurses.h>
#include <locale.h>

int filas, cols;

Layout calc_layout(int filas, int cols)
{
  int cell_h, cell_w, ancho_necesario;
  int bloque_h;
  int start_y;
  
  Layout L = {0};
  L.filas  = filas;
  L.cols   = cols;

  /* Mínimo para jugar cómodo */
  if (filas < 24 || cols < 80) {
    L.tam_min_ok = 0;
    return L;
  }

  L.tam_min_ok = 1;

  cell_h = (filas - 8) / 5;
  if (cell_h < 5) cell_h = 5;
  if (cell_h > 8) cell_h = 8;

  cell_w = cell_h * 2;
  if (cell_w < 10) cell_w = 10;
  if (cell_w > 16) cell_w = 16;

  L.cell_h = cell_h;
  L.cell_w = cell_w;
  L.board_h = cell_h * 3;
  L.board_w = cell_w * 3;

  /* panel info arriba */
  L.info_h = 5;
  L.info_w = L.board_w;
  L.board_h = L.cell_h * 3;
  L.board_w = L.cell_w * 3;

  bloque_h = L.info_h + L.board_h + 7;
  start_y = (filas - bloque_h) / 2;
  if (start_y < 1) start_y = 1;

  L.info_y = start_y;
  L.info_x = (cols - L.info_w) / 2;


  /* tablero centrado, debajo del info */
  L.board_y = L.info_y + L.info_h + 1;
  L.board_x = (cols - L.board_w) / 2;

  /* logo abajo, si entra */
  L.logo_y = L.board_y + L.board_h + 1;
  L.logo_x = L.board_x;
  
  L.ayuda_y = L.logo_y + 4;
  L.ayuda_x = L.board_x;

  /* laterales */
 ancho_necesario = L.board_w + 84;
if (cols >= ancho_necesario && filas >= 28) {
  L.tiene_laterales = 1;
  L.left_h = L.board_h + L.info_h + 1;
  L.left_w = 40;
  L.left_y = L.info_y;
  L.left_x = 2;

  L.right_h = L.left_h;
  L.right_w = 40;
  L.right_y = L.info_y;
  L.right_x = cols - L.right_w - 2;
}
else {
  L.tiene_laterales = 0;
  L.left_w = 0;
  L.right_w = 0;
}

  return L;
}

void init_curses(void)
{
  setlocale(LC_ALL, "");
  initscr();
  getmaxyx(stdscr, filas, cols);
  start_color();
  use_default_colors();

  init_pair(1, COLOR_WHITE, COLOR_BLUE);          /* tablero */
  init_pair(2, COLOR_CYAN, COLOR_BLUE);           /* secuencia usuario */
  init_pair(3, COLOR_BLUE, -1);                   /* ventana nombre */
  init_pair(4, COLOR_WHITE, -1);                  /* nombre y puntaje */
  init_pair(5, COLOR_YELLOW, -1);                 /* logo + títulos */
  init_pair(6, COLOR_RED, -1);                    /* nick / Score */
  init_pair(7, COLOR_WHITE, COLOR_BLUE);          /* secuencia máquina */
  init_pair(8, COLOR_GREEN, -1);                  /* score grande */

  cbreak();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
}