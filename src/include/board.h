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

#ifndef SCUENCER_BOARD_H
#define SCUENCER_BOARD_H

#include <ncurses.h>
#include "layout.h"

void draw_board(WINDOW *casilleros[][3], Layout *L);
void clear_board(WINDOW *casilleros[][3]);
void show_cell_num(WINDOW *casilleros[][3], Layout *L, int, int, int);

#endif