## 📜 Historia del proyecto
Este juego forma parte de los juegos desarrollados originalmente entre 2017 y 2019. En 2026 quise sacarlo del baúl, pulir los detalles y liberarlo de forma pública.

# 🧮 Secuencer 1.0 Juego de memoria estilo retro en C

Un videojuego de memoria desarrollado para la terminal de Linux utilizando la biblioteca **ncurses**, inspirado en el tradicional juego SIMON.

---

## 🕹️ ¿Cómo se juega?

El objetivo es repetir la secuencia que genera la máquina usando los números del 1 al 9

* **Efectos de sonido:** Incluye sonidos elaborados utilizando el software LLMS.
* **Salir:** Presiona `q` para salir.
* **Jugar de nuevo:** Podés elegir jugar de nuevo.

---

## 📊 Características Técnicas y Estadísticas

El juego cuenta con dos paneles laterales. Uno a la izquierda que muestra el score del jugador actual en tiempo real y otro a la derecha que muestra el high score.
* Fontsize recomendada 10

---

## 🛠️ Requisitos e Instalación

Para compilar y correr este juego necesitas tener instalado un sistema Linux y las herramientas básicas de compilación junto con la librería de desarrollo de `ncurses` y ffmpeg.

### Dependencias (en sistemas basados en Arch/Debian):
```bash
# En Debian/Ubuntu y derivados:
sudo apt install build-essential libncurses5-dev libncursesw5-dev ffmpeg

# En Arch Linux y derivados:
sudo pacman -S base-devel ncurses ffmpeg
```

### Compilación y Ejecución:
1. Clona el repositorio.
2. Compila el archivo en tu terminal enlazando la librería ncurses:
   ```bash
   gcc -Wall -Wextra -I src/include src/*.c -o secuencer -lncursesw
   ```
3. Ejecuta el juego:
   ```bash
   ./secuencer
   ```
## Capturas

### 01
![secuencer](imagenes/scrsht.png)

### 02
![secuencer](imagenes/scrsht1.png)

---

*Omar Carabajal · 16 Dic 2026 · Daireaux, Buenos Aires, Argentina*