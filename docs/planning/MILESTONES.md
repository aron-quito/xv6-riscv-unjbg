# Milestones — Evaluación de Producto U02 (`xv6-riscv-unjbg`)

Los Milestones agrupan las 23 Issues obligatorias (+ 1 opcional) en hitos verificables con criterios claros de entrada, salida y entregables. El diseño se alinea con el flujo de trabajo en Linear (workspace `Sysell`) y GitHub (rama base `main`).

---

## Resumen de Milestones

| Milestone | Nombre | Issues | Esfuerzo | Ventana CPM (`ES–EF`) | En Ruta Crítica | Responsable Principal |
|---|---|---|---|---|---|---|
| **M0** | Entry Gate y Contrato Base | `TSK-00.1` .. `TSK-00.3` (3) | 4 h | `0h – 3h` | **SÍ** (`TSK-00.1`, `TSK-00.3`) | Todos |
| **M1** | Entregable 1 — Gestión e Inspección de Memoria | `TSK-01.1` .. `TSK-01.5` (5) | 9 h | `3h – 10h` | No (Holgura `2h`) | Integrante 1 *(apoya Int. 2)* |
| **M2** | Entregable 2 — Inspección y Planificación de Procesos | `TSK-02.1` .. `TSK-02.5` (5) | 11 h | `3h – 12h` | **SÍ** (todas) | Integrante 2 *(apoya Int. 1)* |
| **M3** | Entregable 3 — Gestión de Archivos y E/S | `TSK-03.1` .. `TSK-03.4` (4) | 8 h | `2h – 7h` | No (Holgura `5h`) | Integrante 3 |
| **M4** | Entregable 4 — Seguridad, Distribuidos e Integración | `TSK-04.1` .. `TSK-04.3` (3) | 7 h | `2h – 14h` | **SÍ** (`TSK-04.3`) | Todos *(coord. Int. 3 en 4B)* |
| **M5** | Cierre — Informe PDF, GitHub y Sustentación | `TSK-05.1` .. `TSK-05.3` (3) | 8 h | `14h – 20h` | **SÍ** (`TSK-05.2`, `TSK-05.3`) | Todos |
| **M6** *(Opc.)* | Extensión Opcional (post-Gate M4) | `TSK-06.1` (1) | 3 h | Post `14h` | No | Opcional / Equipo |

- **Total obligatorio:** 23 Issues · **47 h** de esfuerzo total · **20 h** de duración en Ruta Crítica (CPM).

---

## Detalle de Cada Milestone

### `M0` — Entry Gate y Contrato Base
- **Propósito:** Dejar el entorno compilando y arrancando xv6 en QEMU >= 7.2, establecer gobernanza Git/PR sobre `main` y congelar el contrato ABI de syscalls nuevas (`SYS_meminfo`, `SYS_psinfo`, `struct meminfo`, `struct procinfo`) para destrabar el desarrollo paralelo de los 3 integrantes sin colisiones.
- **Issues incluidas:** `TSK-00.1`, `TSK-00.2`, `TSK-00.3`.
- **Criterios de salida (Exit Gate):**
  - `make check-qemu-version`, `make kernel/kernel fs.img` y smoke test de `make qemu` validados con **Evidencia 0**.
  - Commit base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f` registrado.
  - Convenciones, plantilla de PR y planificación fusionadas en `main`.
  - Contrato ABI de `SYS_meminfo` (23) y `SYS_psinfo` (24) fusionado en `main` (respetando `SYS_sync = 22` en xv6 base).

### `M1` — Entregable 1: Gestión e Inspección de Memoria
- **Propósito:** Implementar consulta dinámica de memoria física/virtual (`kfreecount`, `sys_meminfo`, `meminfo`), validar comportamiento con `memtest` y producir tabla comparativa + análisis teórico.
- **Issues incluidas:** `TSK-01.1`, `TSK-01.2`, `TSK-01.3`, `TSK-01.4`, `TSK-01.5`.
- **Criterios de salida (Exit Gate):**
  - `meminfo` y `memtest` fusionados en `main` sin warnings ni regresiones.
  - Capturas, tabla comparativa (inicial / post-asignación+escritura / post-liberación) y 4 preguntas de análisis completas.

### `M2` — Entregable 2: Inspección y Planificación de Procesos *(Carril Crítico)*
- **Propósito:** Instrumentar el contador de despachos en `struct proc` y `scheduler()`, exponer `sys_psinfo` y `psinfo`, ejecutar `cpuwork` (>= 3 hijos) en `CPUS=1` y `CPUS=3` (>= 3 repeticiones cada una) y documentar resultados.
- **Issues incluidas:** `TSK-02.1`, `TSK-02.2`, `TSK-02.3`, `TSK-02.4`, `TSK-02.5`.
- **Criterios de salida (Exit Gate):**
  - `psinfo` y `cpuwork` fusionados en `main`, validados en `CPUS=1` y `CPUS=3` sin deadlocks.
  - Capturas, tabla comparativa (ticks + despachos, >= 3 repeticiones por modo) y 4 preguntas de análisis completas.

### `M3` — Entregable 3: Gestión de Archivos y Entrada/Salida
- **Propósito:** Implementar `fileinfo` (sobre `open`/`fstat`/`close`), ejecutar los 6 casos de prueba con enlaces físicos (`ln`/`rm`), desarrollar y ejecutar `iotest` (búferes `1 B`, `128 B`, `1024 B`, >= 3 repeticiones) y analizar la caché de bloques (`kernel/bio.c`).
- **Issues incluidas:** `TSK-03.1`, `TSK-03.2`, `TSK-03.3`, `TSK-03.4`.
- **Criterios de salida (Exit Gate):**
  - `fileinfo` y `iotest` fusionados en `main`.
  - Evidencias de las 6 pruebas de `fileinfo`, tabla comparativa de E/S y 5 preguntas de análisis (incluyendo política LRU de `bcache`) completas.

### `M4` — Entregable 4: Seguridad, Protección, Sistemas Distribuidos e Integración
- **Propósito:** Auditar y probar la seguridad de todas las syscalls nuevas con entradas inválidas (`sectest`), elaborar el análisis comparativo `xv6` vs `Linux` y ejecutar la compuerta de integración y no regresión (`usertests` + `crash`).
- **Issues incluidas:** `TSK-04.1`, `TSK-04.2`, `TSK-04.3`.
- **Criterios de salida (Exit Gate):**
  - 100% de pruebas negativas en `sectest` pasando sin `panic`.
  - Cuadro comparativo `xv6` vs `Linux` (5 ejes) + requerimientos distribuidos documentados.
  - `make fmt && git diff --exit-code`, `make clean && make kernel/kernel fs.img`, `./test-xv6.py usertests` y `./test-xv6.py crash` en verde en `main`.

### `M5` — Cierre: Informe Técnico PDF, Repositorio GitHub y Sustentación
- **Propósito:** Consolidar el Informe Técnico PDF (11 secciones), dejar el `README.md` y el historial de GitHub auditados para el docente, y preparar la sustentación oral (<= 10 slides, 15 min) + video de respaldo (3–5 min).
- **Issues incluidas:** `TSK-05.1`, `TSK-05.2`, `TSK-05.3`.
- **Criterios de salida (Exit Gate):**
  - Informe PDF revisado con evidencias numeradas y enlace al repositorio.
  - `README.md` completo con commit base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`, `LICENSE` intacta y commits verificables de los 3 integrantes.
  - Diapositivas, guion y video de respaldo listos.

### `M6` *(Opcional)* — Extensión Adicional
- **Propósito:** Implementar una única extensión opcional (ej. `syscount` o `vmmap`) **exclusivamente** si `M0`–`M4` ya cerraron sin observaciones.
- **Issues incluidas:** `TSK-06.1`.
- **Criterios de salida (Exit Gate):** Extensión probada sin romper `usertests`/`crash` y documentada como bono opcional.
