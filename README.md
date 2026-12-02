# CoRe Data Analyzer en VS Code

Proyecto final de COEN 2210. Programa de consola en C++ que administra resultados electorales de 2008 por county (PA, OH y FL) en un Data Frame simulado: un array de 100 `structs`.

## Archivos y responsabilidades

| Archivo | Responsabilidad |
|---|---|
| `main.cpp` | Array de 100 observations, menú de 11 opciones, `switch` y function calls. |
| `observation.h` | `struct Observation` y la capacidad `CAPACITY = 100`. |
| `utils.h` / `utils.cpp` | Lectura de enteros validados y pausa con Enter, tomadas de la Basic Integer Calculator. |
| `dataFrame.h` / `dataFrame.cpp` | Opciones 1 a 6: Display, Display one, Add, Delete, Find by state y Find by county. |
| `fileIO.h` / `fileIO.cpp` | Opciones 7 y 8: Save y Load de `swingStatesDF_50.csv`. |
| `stats.h` / `stats.cpp` | Opción 9 (histograma, bono) y opción 10 (mean, median y mode). |
| `swingStatesDF_50.csv` | Datos: 50 observations con su ID. |

Los `.h` declaran las functions que otros archivos necesitan conocer. Los `.cpp` contienen sus definitions. No se incluye un `.cpp` desde otro archivo.

## Compilar y ejecutar

Abre **esta carpeta** como carpeta raíz de VS Code y abre la terminal integrada en esta carpeta.

**Windows:**

Compilar:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp utils.cpp dataFrame.cpp fileIO.cpp stats.cpp -o CoReDataAnalyzer.exe
```

Ejecutar:

```powershell
.\CoReDataAnalyzer.exe
```

**Mac:**

Compilar:

```bash
clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp utils.cpp dataFrame.cpp fileIO.cpp stats.cpp -o CoReDataAnalyzer
```

Ejecutar:

```bash
./CoReDataAnalyzer
```

**¿Qué hace esto?** Compila los cinco archivos `.cpp` y los enlaza en un solo executable. El segundo comando inicia el menú.

**Qué deberías ver:** el menú de CoRe Data Analyzer con 11 opciones. Compilar solamente `main.cpp` no basta: las definitions de las functions están en los otros cuatro archivos.

**Importante:** ejecuta el programa desde esta carpeta. Load y Save buscan `swingStatesDF_50.csv` en la carpeta desde la que corres el programa. Save reemplaza ese archivo, así que guarda una copia si quieres conservar los datos originales.

## Uso rápido

1. Escoge **8** para cargar las 50 observations del CSV.
2. Escoge **1** para ver la tabla completa.
3. Escoge **10** y escribe `dem_votes`: debe mostrar MEAN 51168.08, MEDIAN 13233.00 y MODE N/A.
4. Escoge **11** para salir.
