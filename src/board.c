/*
 Secuencer juego de memoria
 Archivo: board.c
 Autor:   Omar Carabajal (c) 2018
 Fecha: 	17/03/2018 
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
#include "board.h"
#include <string.h>

void draw_board(WINDOW *casilleros[][3], Layout *L)
{
	int i, j;

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 3; j++) {
			casilleros[i][j] = newwin(L->cell_h, L->cell_w,
				L->board_y + i * L->cell_h,
				L->board_x + j * L->cell_w);

			box(casilleros[i][j], 0, 0);
			wbkgd(casilleros[i][j], A_BOLD | COLOR_PAIR(1));
			wrefresh(casilleros[i][j]);
		}
	}
}

void clear_board(WINDOW *casilleros[][3])
{
	int i, j;

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 3; j++) {
			werase(casilleros[i][j]);
			box(casilleros[i][j], 0, 0);
			wbkgd(casilleros[i][j], A_BOLD | COLOR_PAIR(1));
			wrefresh(casilleros[i][j]);
		}
	}
}

/* Muestra el numero en el medio de la celda, 1 al 9 */
void show_cell_num(WINDOW *casilleros[][3], Layout *L, int num, int f, int c)
{
	int i, y, x, ancho;

  /* Tabla de digitos */
	static char *digitos[10][3] = {
		{" __ ", "|  |", "|__|"},  /* 0 */
    {"  ", "  |", "  |"},      /* 1 */
    {" __", " __|", "|__"},    /* 2 */
    {"__", "__|", "__|"},      /* 3 */
    {".  .", "|__|", "   |"},  /* 4 */
    {" __", "|__", " __|"},    /* 5 */
    {".", "|__", "|__|"},      /* 6 */
    {"__", "  |", "  |"},      /* 7 */
    {" __", "|__|", "|__|"},   /* 8 */
    {" __", "|__|", "   |"}    /* 9 */
	};

	if (num < 0 || num > 9) return;

	if (num >= 7) f = 0;
	else if (num >= 4) f = 1;
	else f = 2;

	if (num == 1 || num == 4 || num == 7) c = 0;
	else if (num == 2 || num == 5 || num == 8) c = 1;
	else c = 2;

  /* centrado vertical y horizontal dinámico en la celda */
	y = (L->cell_h - 3) / 2;
	if (y < 1) y = 1;

  /* ancho del digito, para centrarlo */
	ancho = strlen(digitos[num][0]);
	if ((int)strlen(digitos[num][1]) > ancho)
		ancho = strlen(digitos[num][1]);
	if ((int)strlen(digitos[num][2]) > ancho)
		ancho = strlen(digitos[num][2]);

	x = (L->cell_w - ancho) / 2;
	if (x < 1) x = 1;

  /* dibujo las 3 lineas */
	wattron(casilleros[f][c], A_BOLD | COLOR_PAIR(7));
	for (i = 0; i < 3; i++)
		mvwprintw(casilleros[f][c], y + i, x, "%s", digitos[num][i]);

	wattroff(casilleros[f][c], A_BOLD | COLOR_PAIR(7));
	wrefresh(casilleros[f][c]);
}