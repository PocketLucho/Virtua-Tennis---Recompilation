# VIRTUA TENNIS - RECOMP

Recompilación estática de **Virtua Tennis** (Sega NAOMI, 1999) y **Virtua Tennis 2** (Sega NAOMI, 2001) para
Windows y Linux. Los dos juegos van en el mismo programa; el lanzador cambia de uno a otro.
Hecho por **Pocket_lucho** con Claude. [Read in English](README.md)

El código máquina SH-4 de los juegos se traduce de antemano a C++ (una función por bloque básico) y se compila a
código nativo. El resto del hardware NAOMI (gráficos PowerVR2, sonido AICA, entradas JVS, los cartuchos: el chip
de descifrado 315-5881 de VT1 y la placa M1 comprimida de VT2) lo emula el runtime propio del proyecto, la base
común de las recompilaciones NAOMI ([DC-PC-Base-comun](https://github.com/PocketLucho/DC-PC-Base-comun), el
submódulo `base/`), compartida con [Virtua NBA - Recomp](https://github.com/PocketLucho/Virtua-NBA---Recompilation)
y [The House of the Dead 2 - Recomp](https://github.com/PocketLucho/House-of-the-Dead-2---recomp). El proyecto nació
de [Flycast](https://github.com/flyinghead/flycast).

Si quieres apoyarme: https://buymeacoffee.com/pocket_lucho

## Qué hace falta

* Tus propios romsets de cartucho (nombres de MAME), uno o los dos: `vtennis.zip` (Virtua Tennis / Power Smash)
  y `vtenis2c.zip` (Virtua Tennis 2 / Power Smash 2).
* La **BIOS de NAOMI** (`naomi.zip`): sólo el primer arranque de cada juego y región, para crear una instantánea
  de arranque. Después los juegos arrancan directamente sin ella.
* Windows 10/11 x64, o Linux x86_64 (glibc 2.35+: SteamOS 3, Ubuntu 22.04 o posterior, Fedora, Arch...).

**Ni este repositorio ni las versiones publicadas contienen código, gráficos, sonido o BIOS de los juegos.**
El código recompilado se genera en tu PC a partir de tus ROMs.

## Cómo empezar (Windows)

1. Descarga el zip de la versión y descomprímelo.
2. Copia `vtennis.zip` y/o `vtenis2c.zip` en `roms\` y `naomi.zip` en `data\`.
3. Ejecuta **`CONSTRUIR_JUEGO.bat`** (una vez). Para cada juego que encuentre descarga el compilador libre
   llvm-mingw (180 MB, sólo la primera vez), genera su código C++ y lo compila en `vtennis_game.dll` /
   `vtenis2c_game.dll` (de 3 a 15 minutos cada uno).
4. Ejecuta **`VirtuaTennis-Recompiled.exe`**. Izquierda / derecha en el lanzador cambia de juego.

Si más adelante añades el otro juego, vuelve a ejecutar `CONSTRUIR_JUEGO.bat`.

## Características

* Rendimiento nativo (código recompilado, sin JIT); lo que no esté precompilado se ejecuta igual.
* Arranque sin BIOS desde una instantánea por juego y región (Japón, EE. UU., Exportación, Corea).
* **16:9 nativo**: todas las cámaras de los dos juegos dibujan la vista ancha real, con el marcador y los menús
  en 4:3; la pantalla de título se estira.
* OpenGL 4.3, Vulkan 1.3 o DirectX 11 (Windows), FXAA sobre supermuestreo, suavizar 2D, contador de FPS; modo de
  transparencias rápidas y ajuste automático de calidad para tarjetas lentas.
* Trucos: "El rival no puede puntuar" (desbloquea a Master / King), "Empieza cada juego con 40".
* Juego en red, lanzador y menús propios en español e inglés, cambio de controles, estados guardados.
* Actualizador integrado (Ajustes → Sistema → Actualizaciones).

## Linux x86_64 / SteamOS

Descarga `VirtuaTennis-Recomp-linux-x64.tar.gz`, descomprímelo, copia las ROMs y la BIOS, ejecuta
`./build_game.sh` una vez y juega con `./VirtuaTennis.sh`. No hace falta instalar nada. Más detalles en
`LEEME-linux.txt` dentro del paquete.

## Compilar desde el código

```bash
git clone --recursive https://github.com/PocketLucho/Virtua-Tennis---Recompilation
cd Virtua-Tennis---Recompilation
LLVM_MINGW=/ruta/llvm-mingw-20251104-ucrt-ubuntu-22.04-x86_64 base/tools/package_windows.sh vt dist
base/tools/package_linux.sh vt dist
```

`base/` es la base común (submódulo); `vt/` es lo propio de este programa: `game.env`, `game/game.cpp` (un perfil
por juego), `seeds_<juego>.txt`, `res/`, `docs/`.

## Legal

Licencia **GNU GPL v2** (heredada de Flycast). Sin material de Sega: ni ROM, ni BIOS, ni gráficos, sonido o
código traducido. El código recompilado (`*_game.dll`) y las instantáneas de arranque (`data/*_boot_*.state`) se
generan en tu PC con tus archivos y **no se deben compartir**. "Virtua Tennis", "Power Smash", "SEGA" y "NAOMI"
son marcas de sus dueños; este proyecto no tiene relación con ellos.
