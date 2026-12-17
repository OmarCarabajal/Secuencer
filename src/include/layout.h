/*
 Secuencer juego de memoria
 Archivo: layout.h
 Autor:   Omar Carabajal (c) 2018
 Fecha: 15/03/2018   18:29
 última modificacion: 15/12/26

 header info de la terminal y posicionamiento de la interfaz

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/

#ifndef SCUENCER_LAYOUT_H
#define SCUENCER_LAYOUT_H

extern int filas;
extern int cols;

typedef struct {
  int filas, cols;
  int board_y, board_x;
  int board_h, board_w;
  int cell_h, cell_w;
  int info_y, info_x;
  int info_h, info_w;
  int left_y, left_x;
  int left_h, left_w;
  int right_y, right_x;
  int right_h, right_w;
  int tiene_laterales;
  int logo_y, logo_x;
  int ayuda_y, ayuda_x;
  int tam_min_ok;
} Layout;

Layout calc_layout(int filas, int cols);
void init_curses(void);

#endif