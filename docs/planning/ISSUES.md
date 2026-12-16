# Backlog de Issues Detalladas — Evaluación de Producto U02 (`xv6-riscv-unjbg`)

Cada Issue está trazada a sus **Casos de Uso (`CU-xx`)**, **Milestone (`M0`–`M6`)**, **responsable**, **rama sugerida**, **dependencias exactas (`Blocked by` / `Blocks`)**, **métricas CPM verificadas (`ES/EF/LS/LF/Holgura`)** y **pruebas concretas de aceptación** que debe superar antes del merge a `main`.

> **Convención de prioridades (alineada con Linear `Sysell`):**
> - `P1 (Urgent)`: Ruta Crítica CPM (`Holgura = 0h`).
> - `P2 (High)`: Carril paralelo cercano a crítico (`Holgura = 1h–3h`) o habilitador clave.
> - `P3 (Medium)`: Carril paralelo con holgura amplia (`Holgura >= 5h`).
> - `P4 (Low)`: Extensión opcional post-obligatorios (`M6`).

---

## Milestone `M0` — Entry Gate y Contrato Base

### `[TSK-00.1]` Validar entorno RISC-V + QEMU >= 7.2, compilación base y Evidencia 0
- **Milestone:** `M0 — Entry Gate y Contrato Base` · **Casos de Uso:** `CU-01`
- **Responsable:** Todos (3 integrantes en sus máquinas / VM)
- **Rama:** `chore/01-env-verification-evidence` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `2h`
- **CPM:** `ES=0h · EF=2h · LS=0h · LF=2h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `—` · **Blocks:** `TSK-00.3`, `TSK-03.1`, `TSK-03.3`, `TSK-04.2`
- **Alcance técnico:**
  - Verificar `git --version`, `riscv64-linux-gnu-gcc --version`, `qemu-system-riscv64 --version` (>= 7.2), `gdb-multiarch --version` y `bc`.
  - Registrar `git rev-parse HEAD` (`fa2ddcb7ca87a77af579380a6eafd5aff163b44f`) para `README.md` e informe técnico.
  - Compilar xv6 limpio (`make clean && make`) y arrancar `make qemu`.
  - Ejecutar la secuencia smoke obligatoria: `ls`, `echo Hola XV6`, `cat README`, `mkdir pruebas`, `ls`.
  - Guardar captura de pantalla (**Evidencia 0**) en `docs/evidencias/` (o registro del informe).
- **Pruebas y verificación para pasar:**
  - [ ] `make check-qemu-version` termina con exit code `0` (`QEMU >= 7.2`).
  - [ ] `make kernel/kernel fs.img` compila sin errores ni warnings.
  - [ ] Dentro de `make qemu`, los 5 comandos smoke funcionan y `pruebas` aparece en el segundo `ls`.
  - [ ] Captura de **Evidencia 0** archivada y hash base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f` documentado.

### `[TSK-00.2]` Configurar gobernanza Git, convenciones PR y cuentas del equipo
- **Milestone:** `M0 — Entry Gate y Contrato Base` · **Casos de Uso:** `CU-12`
- **Responsable:** Integrante 1 (con verificación de Integrante 2 y 3)
- **Rama:** `docs/u02-planning-conventions-linear` · **Prioridad:** `P2 (High)` · **Estimación:** `1h`
- **CPM:** `ES=0h · EF=1h · LS=1h · LF=2h · Holgura=1h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `—` · **Blocks:** `TSK-00.3`, `TSK-03.1`, `TSK-03.3`
- **Alcance técnico:**
  - Publicar `docs/REQUISITOS_U02.md`, `docs/CONVENCIONES_GIT_PR.md`, `docs/planning/*`, `docs/linear/*` y `.github/pull_request_template.md` mediante PR hacia `main`.
  - Verificar que los 3 integrantes tienen acceso al repo, `git config user.name` y `user.email` vinculados a sus cuentas GitHub, y acceso docente habilitado.
- **Pruebas y verificación para pasar:**
  - [ ] PR de documentación revisado y fusionado en `main`.
  - [ ] `.github/pull_request_template.md` se carga automáticamente al abrir un PR nuevo en GitHub.
  - [ ] Todos los enlaces/referencias apuntan a la rama `main` (sin residuos de `riscv`).

### `[TSK-00.3]` Definir contrato ABI de syscalls y structs compartidos (`meminfo` y `psinfo`)
- **Milestone:** `M0 — Entry Gate y Contrato Base` · **Casos de Uso:** `CU-02`, `CU-04`, `CU-08`
- **Responsable:** Integrante 1 + Integrante 2
- **Rama:** `feat/03-syscall-abi-contract` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `1h`
- **CPM:** `ES=2h · EF=3h · LS=2h · LF=3h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-00.1`, `TSK-00.2` · **Blocks:** `TSK-01.1`, `TSK-02.1`
- **Alcance técnico (habilitador crítico de paralelismo sin colisiones):**
  - Crear `kernel/sysinfo.h` (incluible desde kernel y espacio de usuario) definiendo:
    - `struct meminfo { uint64 page_size; uint64 free_pages; uint64 free_bytes; uint64 proc_sz; };`
    - `struct procinfo { int pid; int state; uint64 dispatches; char name[16]; };`
  - Reservar de forma fija los números de syscall en `kernel/syscall.h` *(después de `SYS_sync = 22` existente en xv6 base)*:
    - `#define SYS_meminfo 23`
    - `#define SYS_psinfo  24`
  - Declarar firmas de usuario en `user/user.h`:
    - `int meminfo(struct meminfo *);`
    - `int psinfo(struct procinfo *, int);`
  - Acordar semántica de errores: retorno `-1` en cualquier puntero inválido, `max_procs <= 0` o fallo de `copyout()`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` en verde.
  - [ ] `make clean && make kernel/kernel fs.img` compila limpio sin warnings (`-Wall -Werror`).
  - [ ] Fusionado en `main` antes de abrir las ramas de `M1` y `M2` para evitar colisiones de IDs y structs.

---

## Milestone `M1` — Entregable 1: Gestión e Inspección de Memoria

### `[TSK-01.1]` Implementar `kfreecount()` dinámico y seguro en `kernel/kalloc.c`
- **Milestone:** `M1 — Entregable 1: Memoria` · **Casos de Uso:** `CU-02`
- **Responsable:** Integrante 1
- **Rama:** `feat/04-kalloc-free-count` · **Prioridad:** `P2 (High)` · **Estimación:** `2h`
- **CPM:** `ES=3h · EF=5h · LS=5h · LF=7h · Holgura=2h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-00.3` · **Blocks:** `TSK-01.2`
- **Archivos a modificar:** `kernel/kalloc.c`, `kernel/defs.h`.
- **Alcance técnico:**
  - Implementar `uint64 kfreecount(void)` en `kernel/kalloc.c` adquiriendo `kmem.lock`, recorriendo la lista enlazada `kmem.freelist` para contar los marcos libres reales dinámicamente, y liberando `kmem.lock` antes de retornar.
  - Declarar prototipo `uint64 kfreecount(void);` en `kernel/defs.h` bajo la sección `kalloc.c`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` en verde.
  - [ ] `make clean && make kernel/kernel fs.img` compila sin warnings (`-Wall -Werror`).
  - [ ] Revisión de código confirma `acquire(&kmem.lock)` y `release(&kmem.lock)` pareados sin posibilidad de deadlock.
  - [ ] `make qemu` arranca sin `panic` y `./test-xv6.py usertests` pasa sin regresiones.

### `[TSK-01.2]` Implementar syscall `sys_meminfo` con validación y `copyout`
- **Milestone:** `M1 — Entregable 1: Memoria` · **Casos de Uso:** `CU-02`, `CU-08`
- **Responsable:** Integrante 1
- **Rama:** `feat/05-syscall-meminfo` · **Prioridad:** `P2 (High)` · **Estimación:** `2h`
- **CPM:** `ES=5h · EF=7h · LS=7h · LF=9h · Holgura=2h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-01.1` · **Blocks:** `TSK-01.3`, `TSK-01.4`, `TSK-04.1`
- **Archivos a modificar:** `kernel/sysproc.c`, `kernel/syscall.c`, `user/usys.pl` (y validar `kernel/syscall.h` / `kernel/sysinfo.h`).
- **Alcance técnico:**
  - Implementar `uint64 sys_meminfo(void)` en `kernel/sysproc.c`:
    - Leer dirección destino con `argaddr(0, &addr)`.
    - Validar `addr != 0`.
    - Poblar `struct meminfo info` en kernel: `page_size = PGSIZE`, `free_pages = kfreecount()`, `free_bytes = free_pages * PGSIZE`, `proc_sz = p->sz`.
    - Copiar al espacio de usuario con `copyout(p->pagetable, addr, (char *)&info, sizeof(info))`; si `< 0`, retornar `-1`.
  - Conectar `extern uint64 sys_meminfo(void);` y `[SYS_meminfo] sys_meminfo,` en `kernel/syscall.c`.
  - Agregar `entry("meminfo");` en `user/usys.pl`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` en verde.
  - [ ] `make clean && make kernel/kernel fs.img` compila sin warnings.
  - [ ] Invocación con puntero válido retorna `0` y llena `page_size == 4096`, `free_pages > 0`, `free_bytes == free_pages * 4096`, `proc_sz > 0`.
  - [ ] Invocación con puntero nulo `0` o dirección inválida retorna `-1` sin `panic`.

### `[TSK-01.3]` Implementar comando de usuario `meminfo`
- **Milestone:** `M1 — Entregable 1: Memoria` · **Casos de Uso:** `CU-02`
- **Responsable:** Integrante 1
- **Rama:** `feat/06-user-meminfo` · **Prioridad:** `P2 (High)` · **Estimación:** `2h`
- **CPM:** `ES=7h · EF=9h · LS=9h · LF=11h · Holgura=2h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-01.2` · **Blocks:** `TSK-01.5`
- **Archivos a modificar:** `user/meminfo.c` (nuevo), `Makefile` (`UPROGS`).
- **Alcance técnico:**
  - Implementar `user/meminfo.c` llamando a `meminfo(&info)`.
  - Si retorna `< 0`, mostrar error en fd 2 y salir con `exit(1)`.
  - Imprimir salida con el formato referencial del enunciado:
    - `Tamano de pagina : <N> bytes`
    - `Marcos libres : <N>`
    - `Memoria fisica libre : <N> KiB` (`free_bytes / 1024`)
    - `Memoria del proceso : <N> bytes`
  - Registrar `$U/_meminfo` en `UPROGS` del `Makefile`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] Ejecutar `$ meminfo` en `make qemu`: muestra los 4 campos dinámicos con formato claro y consistente (`free_bytes / 1024 == free_pages * 4`).
  - [ ] Ejecutar `$ meminfo` dos veces consecutivas y validar coherencia de valores.

### `[TSK-01.4]` Implementar programa de prueba `memtest`
- **Milestone:** `M1 — Entregable 1: Memoria` · **Casos de Uso:** `CU-03`
- **Responsable:** Integrante 1 *(o Integrante 2 en paralelo con `TSK-01.3`)*
- **Rama:** `test/07-user-memtest` · **Prioridad:** `P2 (High)` · **Estimación:** `2h`
- **CPM:** `ES=7h · EF=9h · LS=9h · LF=11h · Holgura=2h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-01.2` · **Blocks:** `TSK-01.5`
- **Archivos a modificar:** `user/memtest.c` (nuevo), `Makefile` (`UPROGS`).
- **Alcance técnico:**
  - Implementar los 5 pasos exigidos por el enunciado:
    1. Consultar e imprimir estado inicial vía `meminfo()`.
    2. Solicitar un bloque multi-página (ej. 16 páginas = 65536 bytes, o parámetro opcional) con `sbrk()` o `malloc()`.
    3. Escribir datos distintos en cada una de las páginas solicitadas (verificando lectura de vuelta).
    4. Consultar e imprimir estado de memoria nuevamente vía `meminfo()` mostrando delta de `Marcos libres` y `Memoria del proceso`.
    5. Liberar memoria (`sbrk(-n)` / `free()`) y volver a consultar `meminfo()` (además permitir verificar con `$ meminfo` tras finalizar `memtest` la recuperación total).
  - Registrar `$U/_memtest` en `UPROGS`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] En `make qemu`, `memtest` muestra disminución real de `Marcos libres` y aumento de `Memoria del proceso` tras reservar y escribir, y recuperación de marcos al liberar/salir.
  - [ ] Ejecutar `$ meminfo` antes y después de `$ memtest`: los marcos libres vuelven al valor inicial (sin memory leaks).

### `[TSK-01.5]` Experimentación, evidencias y análisis teórico de Memoria (E1)
- **Milestone:** `M1 — Entregable 1: Memoria` · **Casos de Uso:** `CU-02`, `CU-03`, `CU-11`
- **Responsable:** Integrante 1
- **Rama:** `docs/08-entregable1-analisis` · **Prioridad:** `P2 (High)` · **Estimación:** `1h`
- **CPM:** `ES=9h · EF=10h · LS=11h · LF=12h · Holgura=2h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-01.3`, `TSK-01.4` · **Blocks:** `TSK-04.3`
- **Alcance técnico:**
  - Ejecutar `meminfo` y `memtest`, capturar pantallas limpias y construir tabla comparativa (Antes / Post-asignación+escritura / Post-liberación y salida).
  - Redactar en `docs/analisis/E1_MEMORIA.md` las 4 respuestas obligatorias: (1) página vs marco, (2) administración física en xv6, (3) por qué memoria virtual != memoria física asignada, (4) si xv6 implementa swapping y diferencias con otros SO.
- **Pruebas y verificación para pasar:**
  - [ ] Capturas legibles y numeradas vinculadas a Entregable 1.
  - [ ] Tabla comparativa con valores consistentes con las capturas reales.
  - [ ] Las 4 preguntas teóricas respondidas citando archivos reales de xv6 (`kalloc.c`, `vm.c`, `riscv.h`).

---

## Milestone `M2` — Entregable 2: Inspección y Planificación de Procesos *(Carril Crítico)*

### `[TSK-02.1]` Instrumentar BCP (`struct proc`) y planificador con contador de despachos
- **Milestone:** `M2 — Entregable 2: Procesos` · **Casos de Uso:** `CU-04`
- **Responsable:** Integrante 2
- **Rama:** `feat/09-proc-dispatch-counter` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `2h`
- **CPM:** `ES=3h · EF=5h · LS=3h · LF=5h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-00.3` · **Blocks:** `TSK-02.2`
- **Archivos a modificar:** `kernel/proc.h`, `kernel/proc.c`.
- **Alcance técnico:**
  - Agregar campo `uint64 dispatches;` a `struct proc` en `kernel/proc.h` (protegido por `p->lock`).
  - Inicializar `p->dispatches = 0;` en `allocproc()` (y limpiar en `freeproc()`).
  - Incrementar `p->dispatches++;` dentro de `scheduler()` justo cuando `p->state == RUNNABLE` pasa a `p->state = RUNNING` (con `p->lock` adquirido) antes de `swtch()`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia (`-Wall -Werror`).
  - [ ] Arranque limpio en `make qemu CPUS=1` y `make qemu CPUS=3` sin deadlocks ni `panic`.
  - [ ] `./test-xv6.py usertests` pasa sin regresiones en creación/destrucción de procesos (`forktest`).

### `[TSK-02.2]` Implementar syscall `sys_psinfo` con exclusión mutua y `copyout` seguro
- **Milestone:** `M2 — Entregable 2: Procesos` · **Casos de Uso:** `CU-04`, `CU-08`
- **Responsable:** Integrante 2
- **Rama:** `feat/10-syscall-psinfo` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `3h`
- **CPM:** `ES=5h · EF=8h · LS=5h · LF=8h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-02.1` · **Blocks:** `TSK-02.3`, `TSK-02.4`, `TSK-04.1`
- **Archivos a modificar:** `kernel/proc.c`, `kernel/defs.h`, `kernel/sysproc.c`, `kernel/syscall.c`, `user/usys.pl`.
- **Alcance técnico:**
  - Implementar helper en `kernel/proc.c`: `int get_psinfo(uint64 user_addr, int max_procs)`:
    - Validar `user_addr != 0` y `max_procs > 0` (limitar tope seguro `limit = min(max_procs, NPROC)`).
    - Recorrer `proc[NPROC]`: adquirir `p->lock`, si `p->state != UNUSED` copiar `pid`, `state`, `dispatches`, `name` a un `struct procinfo` en pila/búfer kernel local, **liberar `p->lock` ANTES de invocar `copyout()`** (regla crítica de xv6 para evitar deadlock/sleep con spinlock tomado).
    - Invocar `copyout()` al arreglo de usuario y retornar el número de procesos copiados o `-1` ante error.
  - Exponer `sys_psinfo` en `kernel/sysproc.c`, registrar `[SYS_psinfo] sys_psinfo,` en `kernel/syscall.c` y `entry("psinfo");` en `user/usys.pl`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] Revisión exhaustiva: ningún `copyout()` se ejecuta sosteniendo `p->lock`; todos los `acquire` tienen su `release`.
  - [ ] Validación con `user_addr == 0`, dirección inválida y `max_procs <= 0` retorna `-1` sin `panic`.
  - [ ] Validación con `max_procs == 1` copia exactamente 1 entrada sin desbordar.

### `[TSK-02.3]` Implementar comando de usuario `psinfo`
- **Milestone:** `M2 — Entregable 2: Procesos` · **Casos de Uso:** `CU-04`
- **Responsable:** Integrante 1 *(apoyo planificado en matriz oficial, en paralelo con `TSK-02.4`)* o Integrante 2
- **Rama:** `feat/11-user-psinfo` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `2h`
- **CPM:** `ES=8h · EF=10h · LS=8h · LF=10h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-02.2` · **Blocks:** `TSK-02.5`
- **Archivos a modificar:** `user/psinfo.c` (nuevo), `Makefile` (`UPROGS`).
- **Alcance técnico:**
  - Invocar `psinfo(table, NPROC)` y verificar retorno `>= 0`.
  - Imprimir encabezado `PID  NOMBRE  ESTADO  DESPACHOS` y una fila alineada por cada proceso devuelto, traduciendo estado numérico a `UNUSED`, `USED`, `SLEEPING`, `RUNNABLE`, `RUNNING`, `ZOMBIE`.
  - Registrar `$U/_psinfo` en `UPROGS`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] En `make qemu`, `$ psinfo` muestra `init` (`SLEEPING`), `sh` (`SLEEPING`) y `psinfo` (`RUNNING`) con contadores `DESPACHOS >= 1`.
  - [ ] Ejecutar `$ psinfo` varias veces seguidas y comprobar que `DESPACHOS` de `sh` aumenta.

### `[TSK-02.4]` Implementar programa de carga multiprocesador `cpuwork`
- **Milestone:** `M2 — Entregable 2: Procesos` · **Casos de Uso:** `CU-05`
- **Responsable:** Integrante 2 *(en paralelo con `TSK-02.3`)*
- **Rama:** `test/12-user-cpuwork` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `2h`
- **CPM:** `ES=8h · EF=10h · LS=8h · LF=10h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-02.2` · **Blocks:** `TSK-02.5`
- **Archivos a modificar:** `user/cpuwork.c` (nuevo), `Makefile` (`UPROGS`).
- **Alcance técnico:**
  - Crear mediante `fork()` **al menos 3 procesos hijos** (configurable o fijo a 3) ejecutando cargas intensivas de CPU idénticas (`volatile` para evitar eliminación por `-O`).
  - Registrar `t0 = uptime()` al inicio.
  - Mientras los hijos están activos (antes de que terminen), consultar estadísticas con `psinfo()` desde el padre (p. ej. tras breve pausa con `pause()`/`sleep` o en punto intermedio) e imprimir tabla con `PID`, `NOMBRE`, `ESTADO` y `DESPACHOS` de los procesos activos.
  - Esperar a todos los hijos con `wait()`, registrar `t1 = uptime()` e imprimir tiempo total en ticks y resumen final.
  - Registrar `$U/_cpuwork` en `UPROGS`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] Ejecutar `$ cpuwork` en `make qemu CPUS=1` y `make qemu CPUS=3`: genera >= 3 hijos, captura sus despachos antes de que finalicen, imprime ticks > 0 y no deja procesos zombis.
  - [ ] La duración es suficientemente clara (ej. >= 15–30 ticks en `CPUS=1`) para evidenciar la aceleración al pasar a `CPUS=3`.

### `[TSK-02.5]` Experimentación `CPUS=1` vs `CPUS=3` (>= 3 reps), evidencias y análisis (E2)
- **Milestone:** `M2 — Entregable 2: Procesos` · **Casos de Uso:** `CU-05`, `CU-11`
- **Responsable:** Integrante 2
- **Rama:** `docs/13-entregable2-analisis` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `2h`
- **CPM:** `ES=10h · EF=12h · LS=10h · LF=12h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-02.3`, `TSK-02.4` · **Blocks:** `TSK-04.3`
- **Alcance técnico:**
  - Ejecutar `cpuwork` y `psinfo` **mínimo 3 veces** en `make qemu CPUS=1` y **mínimo 3 veces** en `make qemu CPUS=3`.
  - Registrar ticks (`uptime()`), estados simultáneos y despachos en una tabla comparativa con promedios.
  - Guardar capturas y redactar `docs/analisis/E2_PROCESOS.md` respondiendo las 4 preguntas obligatorias: (1) política Round Robin en xv6, (2) diferencia entre `RUNNABLE`, `RUNNING` y `SLEEPING`, (3) comparación 1 vs 3 CPUs, (4) diferencia con planificación en tiempo real.
- **Pruebas y verificación para pasar:**
  - [ ] Mínimo 3 mediciones reproducibles en `CPUS=1` y 3 en `CPUS=3`.
  - [ ] Capturas legibles mostrando procesos en ejecución en ambas configuraciones.
  - [ ] Las 4 preguntas respondidas con referencia a `kernel/proc.c` y `kernel/trap.c`.

---

## Milestone `M3` — Entregable 3: Gestión de Archivos y Entrada/Salida

### `[TSK-03.1]` Implementar comando de usuario `fileinfo`
- **Milestone:** `M3 — Entregable 3: Archivos y E/S` · **Casos de Uso:** `CU-06`
- **Responsable:** Integrante 3
- **Rama:** `feat/14-user-fileinfo` · **Prioridad:** `P3 (Medium)` · **Estimación:** `2h`
- **CPM:** `ES=2h · EF=4h · LS=7h · LF=9h · Holgura=5h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-00.1`, `TSK-00.2` · **Blocks:** `TSK-03.2`
- **Archivos a modificar:** `user/fileinfo.c` (nuevo), `Makefile` (`UPROGS`). *(No modifica `kernel/`).*
- **Alcance técnico:**
  - Validar `argc == 2`; si no, imprimir uso en fd 2 y `exit(1)`.
  - Usar `open(path, O_RDONLY)`, `fstat(fd, &st)`, `close(fd)` (importando `kernel/stat.h`, `kernel/fs.h`, `kernel/fcntl.h`).
  - Traducir `st.type` (`T_FILE`, `T_DIR`, `T_DEVICE`).
  - Calcular bloques estimados: `uint64 blocks = (st.size == 0) ? 0 : (st.size + BSIZE - 1) / BSIZE;`.
  - Imprimir salida con el formato referencial (`Archivo`, `Tipo`, `Inodo`, `Tamano`, `Enlaces`, `Tamano de bloque`, `Bloques de datos`).
  - Registrar `$U/_fileinfo` en `UPROGS`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] Archivo de 0 bytes → `0 (estimado)`; 1..1024 bytes → `1 (estimado)`; 1025..2048 bytes → `2 (estimado)`.
  - [ ] Funciona en archivo regular (`README`), directorio (`.`) y dispositivo (`console`).
  - [ ] Archivo inexistente imprime error limpio en fd 2 y termina con `exit(1)` sin `panic`.

### `[TSK-03.2]` Ejecutar suite de 6 pruebas funcionales de `fileinfo` y capturar evidencias
- **Milestone:** `M3 — Entregable 3: Archivos y E/S` · **Casos de Uso:** `CU-06`
- **Responsable:** Integrante 3
- **Rama:** `test/15-fileinfo-evidences` · **Prioridad:** `P3 (Medium)` · **Estimación:** `1h`
- **CPM:** `ES=4h · EF=5h · LS=9h · LF=10h · Holgura=5h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-03.1` · **Blocks:** `TSK-03.4`
- **Alcance técnico:**
  - Ejecutar exactamente las 6 operaciones del enunciado dentro de `make qemu`:
    1. `echo Sistemas Operativos > datos.txt` + `fileinfo datos.txt`
    2. `echo Unidad II >> datos.txt` + `fileinfo datos.txt`
    3. `ln datos.txt copia.txt`
    4. `fileinfo datos.txt` y `fileinfo copia.txt`
    5. `rm copia.txt` + `fileinfo datos.txt`
    6. `fileinfo inexistente.txt`
  - Capturar evidencias numeradas verificando variación de tamaño, coincidencia de inodo y contador `Enlaces` (`1 -> 2 -> 1`).
- **Pruebas y verificación para pasar:**
  - [ ] Los 6 casos evidenciados con capturas claras y valores coherentes.

### `[TSK-03.3]` Implementar programa de experimentación `iotest` (búferes 1 B, 128 B, 1024 B)
- **Milestone:** `M3 — Entregable 3: Archivos y E/S` · **Casos de Uso:** `CU-07`
- **Responsable:** Integrante 3
- **Rama:** `test/16-user-iotest` · **Prioridad:** `P3 (Medium)` · **Estimación:** `3h`
- **CPM:** `ES=2h · EF=5h · LS=7h · LF=10h · Holgura=5h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-00.1`, `TSK-00.2` · **Blocks:** `TSK-03.4`
- **Archivos a modificar:** `user/iotest.c` (nuevo), `Makefile` (`UPROGS`). *(No modifica `kernel/`).*
- **Alcance técnico:**
  - Escribir y leer exactamente la misma carga (base `64 KiB` = 65536 bytes; permitir repeticiones internas o argumento para ampliar carga si ticks de 1024 B resultan en `0`, respetando límite de archivo en xv6 `MAXFILE * BSIZE = 268 KiB`).
  - Probar los 3 tamaños de búfer obligatorios: `1 byte`, `128 bytes` y `1024 bytes`.
  - Registrar e imprimir para cada tamaño: tamaño de búfer, total de bytes, número exacto de llamadas `write()` y `read()`, ticks de escritura y ticks de lectura mediante `uptime()`.
  - Limpiar archivo temporal con `unlink()` al finalizar cada corrida.
  - Registrar `$U/_iotest` en `UPROGS`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] Para 64 KiB: `write`/`read` cuentan exactamente `65536` (1 B), `512` (128 B) y `64` (1024 B) llamadas (o múltiplo exacto si se usan `R` pasadas).
  - [ ] Diferencia medible y consistente en ticks entre `1 B`, `128 B` y `1024 B`.
  - [ ] No deja archivos basura en el sistema de archivos de xv6.

### `[TSK-03.4]` Experimentación E/S (>= 3 reps), análisis de `bio.c` y documentación (E3)
- **Milestone:** `M3 — Entregable 3: Archivos y E/S` · **Casos de Uso:** `CU-07`, `CU-11`
- **Responsable:** Integrante 3
- **Rama:** `docs/17-entregable3-analisis` · **Prioridad:** `P3 (Medium)` · **Estimación:** `2h`
- **CPM:** `ES=5h · EF=7h · LS=10h · LF=12h · Holgura=5h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-03.2`, `TSK-03.3` · **Blocks:** `TSK-04.3`
- **Alcance técnico:**
  - Ejecutar `iotest` al menos **3 veces** en condiciones equivalentes, registrar resultados en tabla comparativa (llamadas, ticks de lectura, ticks de escritura y promedios).
  - Revisar `kernel/bio.c` (`bcache`, lista doblemente enlazada MRU/LRU en `bget`/`brelse`) y `kernel/virtio_disk.c`.
  - Redactar `docs/analisis/E3_ARCHIVOS_IO.md` respondiendo las 5 preguntas obligatorias: (1) qué es un inodo y qué almacena, (2) relación archivo–enlaces–bloques, (3) comparación entre búferes 1/128/1024 B, (4) búfer de usuario vs caché de bloques del SO, (5) política de reutilización LRU en `kernel/bio.c`.
- **Pruebas y verificación para pasar:**
  - [ ] Tabla comparativa con >= 3 repeticiones por tamaño de búfer y capturas adjuntas.
  - [ ] Las 5 preguntas respondidas citando estructuras reales (`struct dinode`, `struct inode`, `struct buf`, `bcache`).

---

## Milestone `M4` — Entregable 4: Seguridad, Protección, Sistemas Distribuidos e Integración

### `[TSK-04.1]` Auditoría de seguridad en syscalls + programa de pruebas negativas `sectest`
- **Milestone:** `M4 — Entregable 4: Seguridad y Distribuidos` · **Casos de Uso:** `CU-08`
- **Responsable:** Integrante 1 + Integrante 2 (validación cruzada)
- **Rama:** `test/18-security-validation-sectest` · **Prioridad:** `P2 (High)` · **Estimación:** `3h`
- **CPM:** `ES=8h · EF=11h · LS=9h · LF=12h · Holgura=1h` · **Ruta Crítica:** No *(cercana a crítica: Holgura 1h)*
- **Blocked by:** `TSK-01.2`, `TSK-02.2` · **Blocks:** `TSK-04.3`
- **Archivos a modificar:** `user/sectest.c` (nuevo), `Makefile` (`UPROGS`), y correcciones defensivas en `kernel/sysproc.c`/`kernel/proc.c` si se detectara algún fallo.
- **Alcance técnico:**
  - Auditar `sys_meminfo` y `sys_psinfo` contra los 5 requisitos de Seguridad del Entregable 4A: validación de parámetros, uso estricto de `copyout`/`copyin`, prohibición de desreferenciar memoria de usuario, exclusión mutua con `spinlock` y no interrupción del SO.
  - Implementar `user/sectest.c` ejecutando casos negativos:
    - `meminfo(0)` (puntero nulo) → espera `-1`
    - `meminfo((struct meminfo *)0xffffffffffffffffULL)` (dirección kernel/inválida) → espera `-1`
    - `meminfo((struct meminfo *)(sbrk(0) - 4))` (búfer truncado fuera del límite de usuario) → espera `-1`
    - `psinfo(0, 10)` (puntero nulo) → espera `-1`
    - `psinfo((struct procinfo *)0xdeadbeef0000ULL, 10)` (dirección inválida) → espera `-1`
    - `psinfo(buf, 0)` y `psinfo(buf, -1)` (tamaño inválido) → espera `-1`
    - `psinfo(small_buf, 1)` (búfer pequeño válido de 1 slot) → espera retorno `1` sin corrupción de memoria (verificar guard bytes)
    - Verificación final de salud llamando `meminfo` y `psinfo` válidos tras los ataques.
  - Capturar evidencias de ejecución de `sectest`.
- **Pruebas y verificación para pasar:**
  - [ ] `make fmt && git diff --exit-code` y compilación limpia.
  - [ ] 100% de subpruebas de `$ sectest` pasan (`PASS`) en `CPUS=1` y `CPUS=3` con 0 `panic`.
  - [ ] Si se corrige alguna syscall, confirmar que `meminfo`, `memtest`, `psinfo` y `cpuwork` siguen funcionando intactos.

### `[TSK-04.2]` Análisis comparativo `xv6` vs `Linux` y brechas de Sistemas Distribuidos (E4B)
- **Milestone:** `M4 — Entregable 4: Seguridad y Distribuidos` · **Casos de Uso:** `CU-09`, `CU-11`
- **Responsable:** Integrante 3 (coordina) + revisión de Integrante 1 y 2
- **Rama:** `docs/19-entregable4-distribuidos` · **Prioridad:** `P3 (Medium)` · **Estimación:** `2h`
- **CPM:** `ES=2h · EF=4h · LS=10h · LF=12h · Holgura=8h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-00.1` · **Blocks:** `TSK-04.3`
- **Alcance técnico:**
  - Redactar `docs/analisis/E4_SEGURIDAD_DISTRIBUIDOS.md` con:
    - Cuadro comparativo riguroso `xv6` vs `Linux` en los 5 ejes obligatorios (IPC, redes, procesamiento distribuido, control de acceso/protección, mecanismos de seguridad).
    - Lista justificada de funcionalidades faltantes para usar xv6 como nodo de un sistema distribuido (NIC/pila TCP-IP, sockets, identidad/permisos multiusuario, sincronización de relojes, RPC/mensajería, tolerancia a fallos).
- **Pruebas y verificación para pasar:**
  - [ ] Cubre explícitamente los 5 aspectos solicitados en Sección 4B del enunciado.
  - [ ] Revisado por los 3 integrantes y coherente con el código real de xv6.

### `[TSK-04.3]` Compuerta de Integración Final y No Regresión (Gate M4)
- **Milestone:** `M4 — Entregable 4: Seguridad y Distribuidos` · **Casos de Uso:** `CU-10`
- **Responsable:** Todos (3 integrantes)
- **Rama:** `test/20-integration-regression-gate` (o validación final sobre `main`) · **Prioridad:** `P1 (Urgent)` · **Estimación:** `2h`
- **CPM:** `ES=12h · EF=14h · LS=12h · LF=14h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-01.5`, `TSK-02.5`, `TSK-03.4`, `TSK-04.1`, `TSK-04.2` · **Blocks:** `TSK-05.1`, `TSK-05.2`
- **Alcance técnico:**
  - Verificar en `main` con todos los PRs fusionados la batería completa de integración y regresión del proyecto y del MIT.
- **Pruebas y verificación para pasar (Gate obligatorio):**
  - [ ] `make fmt && git diff --exit-code` devuelve `0`.
  - [ ] `make clean && make kernel/kernel fs.img` compila con `0` warnings.
  - [ ] En `make qemu`: pasan todos los comandos nuevos (`meminfo`, `memtest`, `psinfo`, `cpuwork`, `fileinfo`, `iotest`, `sectest`) y los comandos originales (`ls`, `cat`, `echo`, `mkdir`, `ln`, `rm`).
  - [ ] `./test-xv6.py usertests` pasa 100% (`ALL TESTS PASSED`).
  - [ ] `./test-xv6.py crash` pasa 100%.
  - [ ] GitHub Actions (`.github/workflows/test.yml`) en verde sobre `main`.

---

## Milestone `M5` — Cierre: Informe Técnico PDF, Repositorio GitHub y Sustentación

### `[TSK-05.1]` Auditoría final del Repositorio GitHub y `README.md` completo
- **Milestone:** `M5 — Cierre y Sustentación` · **Casos de Uso:** `CU-12`
- **Responsable:** Todos (3 integrantes)
- **Rama:** `docs/21-final-readme-audit` · **Prioridad:** `P2 (High)` · **Estimación:** `2h`
- **CPM:** `ES=14h · EF=16h · LS=16h · LF=18h · Holgura=2h` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-04.3` · **Blocks:** `TSK-05.3`
- **Alcance técnico:**
  - Actualizar `README.md` en la raíz con: nombres de los 3 integrantes, descripción del proyecto, requisitos de software, instrucciones de compilación y ejecución, ejemplos de uso de todos los comandos implementados y commit base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`.
  - Verificar conservación de `LICENSE` y avisos de autoría del MIT, visibilidad/acceso al docente y `git shortlog -sn` evidenciando participación de los 3 integrantes.
- **Pruebas y verificación para pasar:**
  - [ ] `README.md` verificado ítem por ítem contra Sección 6.2 del enunciado.
  - [ ] `LICENSE` sin alteraciones y acceso del docente confirmado.
  - [ ] `git shortlog -sn` muestra commits de los 3 integrantes.

### `[TSK-05.2]` Redactar y compilar Informe Técnico PDF (11 secciones)
- **Milestone:** `M5 — Cierre y Sustentación` · **Casos de Uso:** `CU-11`
- **Responsable:** Todos (3 integrantes)
- **Rama:** `docs/22-informe-tecnico-u02` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `4h`
- **CPM:** `ES=14h · EF=18h · LS=14h · LF=18h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-04.3` · **Blocks:** `TSK-05.3`
- **Alcance técnico:**
  - Consolidar `E1_MEMORIA.md`, `E2_PROCESOS.md`, `E3_ARCHIVOS_IO.md`, `E4_SEGURIDAD_DISTRIBUIDOS.md`, Evidencia 0 y evidencias de `sectest` en el Informe Técnico PDF con las **11 secciones obligatorias**:
    1. Portada · 2. Introducción · 3. Objetivos · 4. Descripción del entorno (incluyendo commit base) · 5. Funcionalidades implementadas · 6. Fragmentos relevantes de código explicados · 7. Pruebas y evidencias numeradas · 8. Análisis y discusión · 9. Conclusiones · 10. Referencias bibliográficas · 11. Enlace al repositorio GitHub.
- **Pruebas y verificación para pasar:**
  - [ ] Checklist de las 11 secciones al 100%.
  - [ ] Todas las figuras/tablas numeradas, descritas y referenciadas a su entregable.
  - [ ] PDF exportado y revisado sin cortes de tabla ni enlaces rotos.

### `[TSK-05.3]` Preparar Sustentación Oral (<= 10 slides, 15 min) y Video de Respaldo
- **Milestone:** `M5 — Cierre y Sustentación` · **Casos de Uso:** `CU-13`
- **Responsable:** Todos (3 integrantes)
- **Rama:** `docs/23-sustentacion-deck` · **Prioridad:** `P1 (Urgent)` · **Estimación:** `2h`
- **CPM:** `ES=18h · EF=20h · LS=18h · LF=20h · Holgura=0h` · **Ruta Crítica:** SÍ (`critical-path`)
- **Blocked by:** `TSK-05.1`, `TSK-05.2` · **Blocks:** `—`
- **Alcance técnico:**
  - Crear presentación con **máximo 10 diapositivas**, repartiendo tiempos entre los 3 integrantes para no exceder **15 minutos**.
  - Ensayar demo en vivo de `meminfo`, `memtest`, `psinfo`, `cpuwork`, `fileinfo`, `iotest` y `sectest` + explicación del código modificado + preguntas técnicas.
  - Grabar video de respaldo de **3 a 5 minutos** mostrando la demo funcional.
- **Pruebas y verificación para pasar:**
  - [ ] <= 10 diapositivas y ensayo cronometrado <= 15 minutos con participación de los 3 integrantes.
  - [ ] Video de respaldo de 3–5 minutos reproducible sin fallos.
  - [ ] Vestimenta formal y entorno de demo confirmados.

---

## Milestone `M6` *(Opcional — Solo tras cerrar `TSK-04.3`)*

### `[TSK-06.1]` *(Opcional)* Implementar extensión adicional (`syscount` o `vmmap`)
- **Milestone:** `M6 — Extensión Opcional` · **Casos de Uso:** `CU-14`
- **Responsable:** Equipo (opcional)
- **Rama:** `feat/24-optional-extension` · **Prioridad:** `P4 (Low)` · **Estimación:** `3h`
- **CPM:** `Post-Gate M4 (no afecta Ruta Crítica obligatoria)` · **Ruta Crítica:** No (`parallel-safe`)
- **Blocked by:** `TSK-04.3` · **Blocks:** `—`
- **Alcance técnico:** Implementar una de las 5 alternativas del enunciado (`syscount`, `trace`, `iostat`, `vmmap` o planificador alternativo) con pruebas, validación de seguridad y documentación explícita como extensión opcional.
- **Pruebas y verificación para pasar:**
  - [ ] Misma compuerta que `TSK-04.3` (`make fmt`, compilación sin warnings, `usertests`, `crash`).
