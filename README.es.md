<p align="center"><img src="assets/logo/logo.png" width="360" alt="VIModLoader"></p>

<p align="center">Ejecuta en PS5 los mods de PC de GTA VI, <b>tal como son</b>.<br>
<a href="release/VImodloader-beta-0.33.elf">Descargar la beta 0.33</a> · <a href="#botones">Botones</a> · <a href="https://github.com/flashierpeak/VIModLoader/issues/new?template=log.yml">Envía tu registro</a> · <a href="#tu-opinión-importa">Danos tu opinión</a> · <a href="https://ko-fi.com/flashierpeak">Ko-fi</a> · <a href="README.md">English</a></p>

**El objetivo del proyecto es ejecutar en PS5 todos los mods de PC de GTA VI**, con los `.asi` y `.dll` originales, sin reescribirlos ni recompilarlos. Aún no llega a eso: es una beta y no todos funcionan. Los que admite hoy están [más abajo](#mods-admitidos).

> [!WARNING]
> **Esto es una beta. Habrá fallos gráficos, errores y cierres.**
> - El juego puede cerrarse sin avisar. **Guarda antes** y ten una copia de tus partidas.
> - La consola puede apagarse (kernel panic), sobre todo al enviar el cargador. Hasta ahora siempre ha vuelto a encender con normalidad, pero lo haces por tu cuenta y riesgo.
> - Solo para un jugador. No te conectes en línea con mods.

## Qué hace falta

- Una PS5 con jailbreak y un cargador de ELF en el puerto 9021.
- Tu propia copia de GTA VI, en una de estas versiones:

| Versión del juego | Firmware | Estado |
|---|---|---|
| 01.003.001 | 14.42 | la beta 0.33 se ha probado aquí, con la copia de la tienda |
| 01.002.001 | 13.42 | funcionó con versiones anteriores; la 0.33 aún no se ha probado en esta consola |

Con otra versión, el juego se abre sin mods. Otros firmwares no se han probado.

## Cómo se usa

1. **Cierra el juego**, y reinicia la consola si hay otra versión del cargador en marcha.
2. **Copia los mods** a `/data/GTAVI-MODS`, o a una carpeta `GTAVI-MODS` en la raíz de un USB. Copia el mod en sí, no el zip ni la descarga entera: mira [qué archivos copiar](#qué-archivos-copiar).
3. **Envía [`VImodloader-beta-0.33.elf`](release/VImodloader-beta-0.33.elf)** al puerto 9021, con tu programa de enviar payloads o desde un ordenador:
   ```sh
   nc -w 5 IP_DE_TU_PS5 9021 < VImodloader-beta-0.33.elf
   ```
4. **Espera al aviso** «Mods ready. You can open the game now.» si usas modelos de vehículos. Se preparan una sola vez: 534 modelos tardan unos 70 segundos.
5. **Abre el juego.** Un aviso dice qué mods han entrado. Para abrir cada uno, mira los [botones](#botones).

Al enviar el cargador se abre la página de los mods en el navegador de la consola. Ahí se encienden, apagan, instalan y borran, con el juego cerrado.

El cargador también pone un **acceso a esa página, VIModLoader,** en el apartado Multimedia de la consola. Puede tardar unos segundos en salir, y solo se abre con el cargador en marcha: no lo arranca. Si lo borras, vuelve la próxima vez que envíes el cargador.

### Qué archivos copiar

Un mod de PC suele venir en un zip que trae también un instalador de Windows, licencias y guías. Eso no hace falta, y tampoco ejecutar el instalador. **Descomprime el zip en el ordenador, busca dentro el `.asi` o el `.dll` y cópialo junto con la carpeta del mismo nombre que tenga al lado**, si la hay.

**Ejemplo: Kerosene.** El `.asi` no se descarga suelto. Está dentro del zip, en la carpeta `mods`:

```
Kerosene-….zip
  install.bat, INSTALL.txt, licenses/ …    no hace falta
  mods/
    Kerosene.asi                           copia esto
    Kerosene/                              y esto
```

En la consola queda así:

```
/data/GTAVI-MODS/
  Kerosene.asi
  Kerosene/
```

**Los mods con una carpeta `plugins`, `scripts` o `packages`** (VISE, SuperGTA, VI Emotes) son la excepción: necesitan esas carpetas juntas. Haz una carpeta para cada mod y copia todo dentro, por ejemplo `/data/GTAVI-MODS/SuperGTA/` con `mods/` y `packages/`.

## Mods admitidos

Probados en una consola real con los archivos originales. **No se incluye ningún mod**: descarga cada uno de su autor, con sus condiciones.

| Mod | Qué funciona | Qué falta |
|---|---|---|
| **Kerosene** | menú, vehículos, personas, armas, spooner | no se ha repasado cada opción |
| **Homestead** | comprar y amueblar casas, viajar, garaje, taller, su fila en Ajustes | dormir y gimnasio, apagados; sin carteles «For Sale», app del móvil ni sonido propio |
| **Fight Club VI** | noches completas, con público y peleas | bajan los fotogramas; sin premios en dinero |
| **SuperGTA** (necesita VISE) | vuelo, láser y golpes | |
| **VI Emotes** (necesita VISE) | bailes, solo y en grupo | |
| **Real Vehicles Pack** | sus 534 modelos | algunos traen fallos que también tienen en PC |

**VISE** (`vise-luau.asi`) va en la misma carpeta. Lo necesitan los mods hechos con guiones Luau, y el cargador avisa si falta.

**Cualquier otro mod** puede funcionar, funcionar a medias o cerrar el juego. Si pruebas uno, [cuéntanos cómo ha ido](#tu-opinión-importa).

## Botones

Cómo se abre cada mod admitido con el mando de PS5, ya en la partida y con el control del personaje. Son los botones que traen los mods: si los cambias en sus ajustes, valen los tuyos.

| Mod | Cómo se abre |
|---|---|
| **Kerosene** | **R1 + cruceta izquierda** |
| **Homestead** | Mantén **L3 + R3** uno o dos segundos, a pie. También **panel táctil + Options**, o su fila en los Ajustes del menú de pausa |
| **SuperGTA** | **R1 + cruceta arriba**. La primera vez, su menú se abre solo |
| **VI Emotes** | Mantén **cruceta izquierda**, a pie |
| **Fight Club VI** | Sin botón. A partir de las 22:00 del juego, ve a uno de sus tres sitios del mapa y habla con Abel, en la entrada |
| **Real Vehicles Pack** | Sin botón. Sus modelos sustituyen a los vehículos del juego |

L3 y R3 son apretar los sticks.

**Kerosene**

| Acción | Botones |
|---|---|
| Moverse, elegir, volver | cruceta, ✕, ○ |
| Noclip | panel táctil + L2 |
| Spooner | panel táctil + ○ |

**Homestead**

| Acción | Botones |
|---|---|
| Mover el puntero | desliza un dedo por el panel táctil |
| Clic, desplazarse | aprieta el panel, desliza dos dedos |
| Editar tu casa | mantén L3 + R3 dentro de una casa tuya |

**SuperGTA** (elige antes **Powers** en su menú)

| Acción | Botones |
|---|---|
| Despegar o aterrizar | R1 + L1 |
| Subir, bajar | R2, L2 |
| Más rápido | R1 + L3, otra vez para más velocidad |
| Salir disparado | mantén R1 + ✕ |
| Golpear o lanzar | R1 + □ |
| Agarrar o soltar | R1 + △ |
| Rayos de los ojos | mantén R1 + R2 |

Se cambian en su menú, en **Controller**, y ahí se pone botón a lo que no lo tiene. La sección **Keys** es para teclado de PC.

**VI Emotes** (con cruceta izquierda mantenida)

| Acción | Botones |
|---|---|
| Elegir un baile | stick derecho, y suelta la cruceta |
| Cambiar de página | L1, R1 |
| Que baile la gente de alrededor, o que pare | △ |
| Cerrar sin bailar | ○ |
| Pararlo todo | □ |

Al caminar también se paran casi todos los bailes.

### Mods pensados para teclado

Si un mod pide una tecla que el mando no tiene, **mantén apretado el panel táctil y pulsa el botón**:

| Tecla | Panel + | Tecla | Panel + | Tecla | Panel + |
|---|---|---|---|---|---|
| F1 | cruceta arriba | F6 | ○ | F11 | L2 |
| F2 | cruceta derecha | F7 | ✕ | F12 | R2 |
| F3 | cruceta abajo | F8 | □ | Insert | L3 |
| F4 | cruceta izquierda | F9 | L1 | Home | R3 |
| F5 | △ | F10 | R1 | H | Options |

Las demás teclas cogen solas un botón libre, y un aviso dice cuál, por ejemplo «K = Touch+R3». Los atajos con Ctrl, Alt o Mayús aún no funcionan.

## Tu opinión importa

Solo tenemos dos consolas. **Lo que nos cuentes es lo que hace mejorar el proyecto**, y decide en qué mods trabajamos después. [Abre un aviso](../../issues/new/choose), aunque todo haya ido bien (vale en español):

- **Un mod que has probado:** nombre y versión, y si funciona, funciona a medias o cierra el juego.
- **Un fallo:** qué estabas haciendo, una foto o un vídeo si se ve en pantalla, y el registro.
- **Un mod que quieres** que funcione.

Pon siempre tu firmware y la versión del juego. Los autores de mods también son bienvenidos.

## Apoya el proyecto

VIModLoader es gratis y lo seguirá siendo. Si te gusta y quieres ayudar, puedes [invitarme a un café en Ko-fi](https://ko-fi.com/flashierpeak). Contarnos cómo te va ayuda igual.

## Si algo falla

- **«This version of the game is not supported»** en la 14.42: a algunas personas les sale incluso con la 01.003.001. El juego se abre normal, sin mods. Lo estamos mirando y necesitamos registros de esas consolas: [envía el tuyo aquí](https://github.com/flashierpeak/VIModLoader/issues/new?template=log.yml).
- Mira `/data/GTAVI-MODS/VIModLoader.log` y adjúntalo al avisar de un problema, con tu firmware, la versión del juego y los mods.
- Para saber qué mod es, apaga todos menos uno.
- Para cambiar de cargador, **reinicia antes la consola**.

Cómo compilarlo está en el [README en inglés](README.md#build-it-yourself). Licencia GPL-3.0: [LICENSE](LICENSE) y [THIRD-PARTY.md](THIRD-PARTY.md). Sin relación con Rockstar Games, Take-Two ni Sony.
