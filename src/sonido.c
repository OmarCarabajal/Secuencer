/* Secuencer juego de memoria
   Archivo: sonido.c
   Autor:   Omar Carabajal (c) 2018
   Fecha: 07/03/2018    18:04
   última modificacion: 15/12/26

   sonidos de las teclas

   Este programa es software libre: puedes redistribuirlo y/o modificarlo 
   bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
   o (a tu elección) cualquier versión posterior publicada por la 
   Free Software Foundation.
   Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
   consulta el archivo LICENSE incluido en la raíz del proyecto o visita
   <https://gnu.org>.
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <string.h>
#include "sonido.h"

void reproducir_sonido(const char *archivo, int sonido_on)
{
  int pid;
  int devnull;

  if (!sonido_on) return;
  if (!archivo) return;

  pid = fork();
  if (pid == 0) {
    /* hijo */
    devnull = open("/dev/null", O_RDWR);

    if (devnull != -1) {
      dup2(devnull, 0); 								/* stdin  */
      dup2(devnull, 1); 								/* stdout */
      dup2(devnull, 2); 								/* stderr */
    }

    execlp("ffplay", "ffplay", "-nodisp", "-autoexit", "-loglevel", "quiet", archivo, NULL);
    
    _exit(1);
  }
  /* padre no espera, sigue jugando */
}

void set_snd(int num)
{
  char archivo[64];

  snprintf(archivo, sizeof(archivo), "src/assets/sonidos/%d.ogg", num);
  reproducir_sonido(archivo, 1);
}

void set_snd_fail(void)
{
  reproducir_sonido("src/assets/sonidos/f.ogg", 1);
}