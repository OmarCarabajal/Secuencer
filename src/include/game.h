/*
 Secuencer juego de memoria
 Archivo: game.h
 Autor:   Omar Carabajal (c) 2018
 Fecha: 9/03/2018   13:45
 última modificacion: 15/12/26

 header loop juego

 Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
 o (a tu elección) cualquier versión posterior publicada por la 
 Free Software Foundation.
 Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
 consulta el archivo LICENSE incluido en la raíz del proyecto o visita
 <https://gnu.org>.
*/
#ifndef SCUENCER_GAME_H
#define SCUENCER_GAME_H

#include <ncurses.h>
#include "layout.h"

int game_loop(WINDOW *casilleros[][3], Layout *L, WINDOW *score, WINDOW *info);
int random_cell(void);

#endif