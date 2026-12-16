# Análisis Global, Paralelización y Ruta Crítica (CPM) — `xv6-riscv-unjbg`

Este documento presenta la auditoría rigurosa del grafo de dependencias (DAG) de las **23 Issues obligatorias** (`TSK-00.1` a `TSK-05.3`), el cálculo matemático verificado de la **Ruta Crítica (CPM)**, la estrategia de **ejecución en paralelo para los 3 integrantes** y el protocolo para evitar bloqueos y conflictos en archivos compartidos de xv6.

---

## 1. Resumen Ejecutivo CPM

| Métrica | Valor |
|---|---|
| Total de Issues obligatorias | **23** *(+ 1 opcional `TSK-06.1` fuera del camino obligatorio)* |
| Esfuerzo total acumulado | **47 horas-persona** |
| **Duración en Ruta Crítica (CPM)** | **20 horas** *(compresión del 57% mediante 3 carriles paralelos)* |
| Issues en Ruta Crítica (`Holgura = 0h`) | **10 Issues** (`TSK-00.1`, `TSK-00.3`, `TSK-02.1`, `TSK-02.2`, `TSK-02.3`, `TSK-02.4`, `TSK-02.5`, `TSK-04.3`, `TSK-05.2`, `TSK-05.3`) |
| Issues casi críticas (`Holgura = 1h`) | **2 Issues** (`TSK-00.2`, `TSK-04.1`) — vigilar estrechamente |
| Validación del grafo (DAG) | **Acíclico (0 ciclos)** · Todas las dependencias auditadas |

### Cadena de Ruta Crítica Exacta (`Holgura = 0h`)

```text
TSK-00.1 (2h) ──▶ TSK-00.3 (1h) ──▶ TSK-02.1 (2h) ──▶ TSK-02.2 (3h) ──▶ [TSK-02.3 (2h) || TSK-02.4 (2h)]
                                                                                     │
                                                                                     ▼
                                  TSK-05.3 (2h) ◀── TSK-05.2 (4h) ◀── TSK-04.3 (2h) ◀── TSK-02.5 (2h)
```

> **Conclusión clave:** El **Entregable 2 (`M2` — Procesos y Planificación)** define la Ruta Crítica técnica del proyecto. Además, para mantener la duración en **20h** (en vez de 22h), es indispensable que **`TSK-02.3` (`psinfo`)** y **`TSK-02.4` (`cpuwork`)** se ejecuten en paralelo justo al terminar `TSK-02.2` (Integrante 1 apoyando `TSK-02.3` mientras Integrante 2 implementa `TSK-02.4`, exactamente como sugiere la matriz de roles de la pág. 11 del PDF).

---

## 2. Tabla CPM Completa (Verificada Matemáticamente)

| Orden | Issue | Milestone | Responsable | Dur. | `ES` | `EF` | `LS` | `LF` | Holgura | Ruta Crítica | Blocked by | Blocks |
|---:|---|---|---|---:|---:|---:|---:|---:|---:|---|---|---|
| 1 | `TSK-00.1` | M0 | Todos | 2h | 0h | 2h | 0h | 2h | **0h** | **SÍ** | — | `00.3`, `03.1`, `03.3`, `04.2` |
| 2 | `TSK-00.2` | M0 | Int. 1 | 1h | 0h | 1h | 1h | 2h | 1h | No | — | `00.3`, `03.1`, `03.3` |
| 3 | `TSK-00.3` | M0 | Int. 1 + 2 | 1h | 2h | 3h | 2h | 3h | **0h** | **SÍ** | `00.1`, `00.2` | `01.1`, `02.1` |
| 4 | `TSK-03.1` | M3 | Int. 3 | 2h | 2h | 4h | 7h | 9h | 5h | No | `00.1`, `00.2` | `03.2` |
| 5 | `TSK-03.3` | M3 | Int. 3 | 3h | 2h | 5h | 7h | 10h | 5h | No | `00.1`, `00.2` | `03.4` |
| 6 | `TSK-04.2` | M4 | Int. 3 | 2h | 2h | 4h | 10h | 12h | 8h | No | `00.1` | `04.3` |
| 7 | `TSK-01.1` | M1 | Int. 1 | 2h | 3h | 5h | 5h | 7h | 2h | No | `00.3` | `01.2` |
| 8 | `TSK-02.1` | M2 | Int. 2 | 2h | 3h | 5h | 3h | 5h | **0h** | **SÍ** | `00.3` | `02.2` |
| 9 | `TSK-03.2` | M3 | Int. 3 | 1h | 4h | 5h | 9h | 10h | 5h | No | `03.1` | `03.4` |
| 10 | `TSK-01.2` | M1 | Int. 1 | 2h | 5h | 7h | 7h | 9h | 2h | No | `01.1` | `01.3`, `01.4`, `04.1` |
| 11 | `TSK-02.2` | M2 | Int. 2 | 3h | 5h | 8h | 5h | 8h | **0h** | **SÍ** | `02.1` | `02.3`, `02.4`, `04.1` |
| 12 | `TSK-03.4` | M3 | Int. 3 | 2h | 5h | 7h | 10h | 12h | 5h | No | `03.2`, `03.3` | `04.3` |
| 13 | `TSK-01.3` | M1 | Int. 1 | 2h | 7h | 9h | 9h | 11h | 2h | No | `01.2` | `01.5` |
| 14 | `TSK-01.4` | M1 | Int. 1 | 2h | 7h | 9h | 9h | 11h | 2h | No | `01.2` | `01.5` |
| 15 | `TSK-02.3` | M2 | Int. 1 (apoyo) | 2h | 8h | 10h | 8h | 10h | **0h** | **SÍ** | `02.2` | `02.5` |
| 16 | `TSK-02.4` | M2 | Int. 2 | 2h | 8h | 10h | 8h | 10h | **0h** | **SÍ** | `02.2` | `02.5` |
| 17 | `TSK-04.1` | M4 | Int. 1 + 2 | 3h | 8h | 11h | 9h | 12h | 1h | No | `01.2`, `02.2` | `04.3` |
| 18 | `TSK-01.5` | M1 | Int. 1 | 1h | 9h | 10h | 11h | 12h | 2h | No | `01.3`, `01.4` | `04.3` |
| 19 | `TSK-02.5` | M2 | Int. 2 | 2h | 10h | 12h | 10h | 12h | **0h** | **SÍ** | `02.3`, `02.4` | `04.3` |
| 20 | `TSK-04.3` | M4 | Todos | 2h | 12h | 14h | 12h | 14h | **0h** | **SÍ** | `01.5`, `02.5`, `03.4`, `04.1`, `04.2` | `05.1`, `05.2` |
| 21 | `TSK-05.1` | M5 | Todos | 2h | 14h | 16h | 16h | 18h | 2h | No | `04.3` | `05.3` |
| 22 | `TSK-05.2` | M5 | Todos | 4h | 14h | 18h | 14h | 18h | **0h** | **SÍ** | `04.3` | `05.3` |
| 23 | `TSK-05.3` | M5 | Todos | 2h | 18h | 20h | 18h | 20h | **0h** | **SÍ** | `05.1`, `05.2` | — |

---

## 3. Grafo de Dependencias y Carriles Paralelos

```mermaid
flowchart LR
    subgraph M0["M0: Entry Gate"]
        T001["TSK-00.1 (2h) CRIT"]
        T002["TSK-00.2 (1h)"]
        T003["TSK-00.3 ABI (1h) CRIT"]
        T001 --> T003
        T002 --> T003
    end

    subgraph M1["Carril 1 — M1: Memoria (Int. 1)"]
        T011["TSK-01.1 kfreecount (2h)"]
        T012["TSK-01.2 sys_meminfo (2h)"]
        T013["TSK-01.3 meminfo (2h)"]
        T014["TSK-01.4 memtest (2h)"]
        T015["TSK-01.5 Analisis E1 (1h)"]
        T011 --> T012
        T012 --> T013
        T012 --> T014
        T013 --> T015
        T014 --> T015
    end

    subgraph M2["Carril 2 — M2: Procesos (Int. 2) RUTA CRITICA"]
        T021["TSK-02.1 BCP+sched (2h) CRIT"]
        T022["TSK-02.2 sys_psinfo (3h) CRIT"]
        T023["TSK-02.3 psinfo (2h) CRIT"]
        T024["TSK-02.4 cpuwork (2h) CRIT"]
        T025["TSK-02.5 Analisis E2 (2h) CRIT"]
        T021 --> T022
        T022 --> T023
        T022 --> T024
        T023 --> T025
        T024 --> T025
    end

    subgraph M3["Carril 3 — M3: Archivos y E/S (Int. 3)"]
        T031["TSK-03.1 fileinfo (2h)"]
        T032["TSK-03.2 6 pruebas (1h)"]
        T033["TSK-03.3 iotest (3h)"]
        T034["TSK-03.4 Analisis E3 (2h)"]
        T031 --> T032
        T032 --> T034
        T033 --> T034
    end

    subgraph M4["M4: Seguridad, Distribuidos y Gate"]
        T041["TSK-04.1 sectest (3h)"]
        T042["TSK-04.2 Distribuidos (2h)"]
        T043["TSK-04.3 Gate M4 (2h) CRIT"]
    end

    subgraph M5["M5: Cierre"]
        T051["TSK-05.1 README/GitHub (2h)"]
        T052["TSK-05.2 Informe PDF (4h) CRIT"]
        T053["TSK-05.3 Sustentacion (2h) CRIT"]
        T051 --> T053
        T052 --> T053
    end

    T003 --> T011
    T003 --> T021
    T001 --> T031
    T002 --> T031
    T001 --> T033
    T002 --> T033
    T001 --> T042

    T012 --> T041
    T022 --> T041

    T015 --> T043
    T025 --> T043
    T034 --> T043
    T041 --> T043
    T042 --> T043

    T043 --> T051
    T043 --> T052
```

---

## 4. Plan de Ejecución por Olas Paralelas (3 Integrantes sin Tiempos Muertos)

| Ola | Ventana | Integrante 1 (Memoria) | Integrante 2 (Procesos) | Integrante 3 (Archivos / E/S / Dist.) |
|---|---|---|---|---|
| **Ola 0** | `0h – 2h` | `TSK-00.2` (gobernanza) + `TSK-00.1` | `TSK-00.1` (entorno + Evidencia 0) | `TSK-00.1` (entorno + Evidencia 0) |
| **Ola 1** | `2h – 3h` | `TSK-00.3` (contrato ABI syscalls) | `TSK-00.3` (contrato ABI syscalls) | **`TSK-03.1`** (`fileinfo` — arranca ya!) |
| **Ola 2** | `3h – 5h` | `TSK-01.1` (`kfreecount`) | **`TSK-02.1`** (`struct proc` + `scheduler`) | `TSK-03.1` → `TSK-03.2` (6 pruebas `fileinfo`) |
| **Ola 3** | `5h – 8h` | `TSK-01.2` (`sys_meminfo`) → `TSK-01.3` (`meminfo`) | **`TSK-02.2`** (`sys_psinfo` — 3h) | `TSK-03.3` (`iotest` — 3h) |
| **Ola 4** | `8h – 10h` | `TSK-01.4` (`memtest`) y apoyo **`TSK-02.3`** (`psinfo`) | **`TSK-02.4`** (`cpuwork`) | `TSK-03.4` (experimentos `iotest` + análisis `bio.c`) |
| **Ola 5** | `10h – 12h` | `TSK-01.5` (análisis E1) + `TSK-04.1` (`sectest`) | **`TSK-02.5`** (experimentos `CPUS=1/3` + análisis E2) | `TSK-04.2` (cuadro `xv6` vs `Linux`) + apoyo `TSK-04.1` |
| **Ola 6** | `12h – 14h` | **`TSK-04.3`** (Gate M4: `usertests` + `crash` + CI) | **`TSK-04.3`** (Gate M4) | **`TSK-04.3`** (Gate M4) |
| **Ola 7** | `14h – 18h` | `TSK-05.1` (`README`/GitHub) + **`TSK-05.2`** (PDF) | **`TSK-05.2`** (Informe Técnico PDF) | **`TSK-05.2`** (Informe Técnico PDF) |
| **Ola 8** | `18h – 20h` | **`TSK-05.3`** (Slides + demo + video) | **`TSK-05.3`** (Slides + demo + video) | **`TSK-05.3`** (Slides + demo + video) |

> **Observación realista sobre capacidad individual:** Aunque `TSK-01.3` y `TSK-01.4` son paralelizables en el DAG (ambas dependen solo de `TSK-01.2`), si Integrante 1 ejecuta `TSK-01.3` y luego `TSK-01.4` secuencialmente (9h..11h) e Integrante 3 apoya con `TSK-04.1` (tiene 5h de holgura tras `TSK-03.4`), **el proyecto igual mantiene la entrega en 20h sin sobrecargar a nadie**.

---

## 5. Auditoría de Riesgos de Dependencias y Archivos Compartidos en `xv6`

Para evitar bloqueos de merge o dependencias mal planteadas, se auditaron los **6 archivos compartidos** de `xv6-riscv`:

| Archivo compartido | Issues que lo tocan | Riesgo si no se coordina | Mitigación implementada en el DAG |
|---|---|---|---|
| `kernel/syscall.h` | `TSK-00.3` | Colisión de números de syscall (incluyendo `SYS_sync = 22` en xv6 base) | **`TSK-00.3` congela `SYS_meminfo=23` y `SYS_psinfo=24` antes de `M1` y `M2`.** |
| `kernel/sysinfo.h` | `TSK-00.3` | Desajuste de campos entre kernel y user | **`TSK-00.3` congela `struct meminfo` y `struct procinfo` en un único header.** |
| `kernel/syscall.c` | `TSK-01.2`, `TSK-02.2` | Conflicto menor de líneas adyacentes en arreglo `syscalls[]` | Rebase rápido contra `origin/main` antes del PR (conflicto trivial de 2 líneas). |
| `kernel/sysproc.c` | `TSK-01.2`, `TSK-02.2` | Conflicto menor al final del archivo | Cada syscall se agrega al final en función separada; rebase limpio antes del PR. |
| `user/usys.pl` y `user/user.h` | `TSK-00.3`, `TSK-01.2`, `TSK-02.2` | Firmas faltantes o duplicadas | Firmas congeladas en `TSK-00.3`; solo se agregan `entry(...)` en `usys.pl`. |
| `Makefile` (`UPROGS`) | `TSK-01.3`, `TSK-01.4`, `TSK-02.3`, `TSK-02.4`, `TSK-03.1`, `TSK-03.3`, `TSK-04.1` | Conflictos frecuentes en `UPROGS` | Mantener orden alfabético en `UPROGS` y hacer `git rebase origin/main` antes de abrir cada PR. |

### Regla de integridad sobre dependencias verificadas
1. **Ningún carril depende de un archivo que no existe aún:** `M1` y `M2` esperan `TSK-00.3`; `M3` no toca `kernel/` y arranca libremente tras `TSK-00.1` + `TSK-00.2`.
2. **Seguridad (`TSK-04.1`) no espera el análisis teórico ni `M3`:** arranca apenas existen las dos syscalls (`TSK-01.2` y `TSK-02.2`), evitando descubrir bugs de kernel demasiado tarde en el cierre.
3. **Si `TSK-04.1` detecta y corrige un bug en `sys_meminfo` o `sys_psinfo`:** se deben revalidar rápidamente las salidas de `TSK-01.5` y/o `TSK-02.5` antes de cerrar `TSK-04.3` (Gate M4).
