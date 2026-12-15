# Casos de Uso — Evaluación de Producto U02 (`xv6-riscv-unjbg`)

Este documento establece de manera exhaustiva todos los **Casos de Uso (CU-01 a CU-14)** derivados de `docs/26-II SO Evaluación de producto U02 .pdf`. Cada caso de uso sirve como base directa para la definición de Issues (`docs/planning/ISSUES.md`), Milestones (`docs/planning/MILESTONES.md`), pruebas de aceptación y evidencias del informe técnico.

---

## Matriz Resumen de Casos de Uso

| ID | Nombre del Caso de Uso | Fase / Entregable | Actor Principal | Issues Vinculadas |
|---|---|---|---|---|
| `CU-01` | Preparación de entorno, compilación y arranque base de xv6 | Fase Previa (M0) | Equipo (3 integrantes) | `TSK-00.1` |
| `CU-02` | Inspección dinámica de memoria del sistema y del proceso (`meminfo`) | Entregable 1 (M1) | Usuario xv6 / Integrante 1 | `TSK-00.3`, `TSK-01.1`, `TSK-01.2`, `TSK-01.3`, `TSK-01.5` |
| `CU-03` | Experimentación de reserva, escritura por página y liberación de memoria (`memtest`) | Entregable 1 (M1) | Usuario xv6 / Integrante 1 | `TSK-01.4`, `TSK-01.5` |
| `CU-04` | Inspección de procesos activos y despachos del planificador (`psinfo`) | Entregable 2 (M2) | Usuario xv6 / Integrante 2 | `TSK-00.3`, `TSK-02.1`, `TSK-02.2`, `TSK-02.3`, `TSK-02.5` |
| `CU-05` | Experimentación de carga intensiva de CPU en 1 vs 3 procesadores (`cpuwork`) | Entregable 2 (M2) | Usuario xv6 / Integrante 2 | `TSK-02.4`, `TSK-02.5` |
| `CU-06` | Inspección de metadatos de archivo, inodos y enlaces físicos (`fileinfo`) | Entregable 3 (M3) | Usuario xv6 / Integrante 3 | `TSK-03.1`, `TSK-03.2`, `TSK-03.4` |
| `CU-07` | Experimentación de E/S con múltiples tamaños de búfer y análisis de caché (`iotest`) | Entregable 3 (M3) | Usuario xv6 / Integrante 3 | `TSK-03.3`, `TSK-03.4` |
| `CU-08` | Validación de seguridad, aislamiento usuario/núcleo y manejo de errores (`sectest`) | Entregable 4A (M4) | Usuario xv6 / Equipo | `TSK-00.3`, `TSK-01.2`, `TSK-02.2`, `TSK-04.1` |
| `CU-09` | Análisis comparativo xv6 vs Linux y requisitos de sistemas distribuidos | Entregable 4B (M4) | Integrante 3 / Equipo | `TSK-04.2` |
| `CU-10` | Verificación de integración total y no regresión de xv6 base | Integración (M4) | Equipo / CI GitHub | `TSK-04.3` |
| `CU-11` | Consolidación de análisis teórico-experimental e Informe Técnico PDF | Cierre (M5) | Equipo (3 integrantes) | `TSK-01.5`, `TSK-02.5`, `TSK-03.4`, `TSK-04.2`, `TSK-05.2` |
| `CU-12` | Publicación, gobernanza y auditoría del repositorio GitHub del equipo | Fase Previa / Cierre (M0, M5) | Equipo (3 integrantes) | `TSK-00.2`, `TSK-05.1` |
| `CU-13` | Sustentación oral del proyecto y video de respaldo | Cierre (M5) | Equipo (3 integrantes) | `TSK-05.3` |
| `CU-14` | *(Opcional)* Extensión adicional tras completar obligatorios (`syscount`/`vmmap`) | Opcional (M6) | Equipo (opcional) | `TSK-06.1` |

---

## Especificación Detallada de Casos de Uso

### `CU-01`: Preparación de entorno, compilación y arranque base de xv6
- **Actor:** Integrante del equipo (host Linux/VM Debian).
- **Objetivo:** Verificar que el toolchain RISC-V, QEMU >= 7.2 y el código fuente base de `xv6-riscv` compilan y ejecutan sin errores antes de introducir cambios.
- **Precondiciones:**
  - Repositorio clonado en rama `main` sincronizada con `origin/main`.
  - Herramientas instaladas: `git`, `make`, `riscv64-linux-gnu-gcc`, `binutils-riscv64-linux-gnu`, `qemu-system-riscv64` (>= 7.2), `gdb-multiarch`, `bc`.
- **Flujo principal:**
  1. Registrar el commit base mediante `git rev-parse HEAD` (`fa2ddcb7ca87a77af579380a6eafd5aff163b44f`).
  2. Verificar versiones de `git`, `riscv64-linux-gnu-gcc` y `qemu-system-riscv64`.
  3. Ejecutar `make` y confirmar generación de `kernel/kernel` y `fs.img` sin errores.
  4. Ejecutar `make qemu` y esperar el prompt `$ ` del shell de xv6.
  5. Ejecutar la secuencia smoke: `ls`, `echo Hola XV6`, `cat README`, `mkdir pruebas`, `ls`.
  6. Salir limpiamente del emulador con `Ctrl + A` seguido de `X`.
- **Flujos alternos / de error:**
  - **E1 (QEMU < 7.2):** `make check-qemu-version` aborta con `ERROR: Need qemu version >= 7.2`. Se debe instalar QEMU >= 7.2 (en nuestra VM Debian 11 ARM64 resuelto con `xPack QEMU 9.2.4` en `~/.local/bin/qemu-system-riscv64`).
  - **E2 (Toolchain faltante):** `Makefile` reporta ausencia de `riscv64-*-gcc`. Instalar paquete `gcc-riscv64-linux-gnu`.
- **Postcondiciones:** Entorno validado, commit base documentado y **Evidencia 0** (captura de pantalla) lista para el informe.
- **Criterios de aceptación:** `make check-qemu-version` y `make kernel/kernel fs.img` devuelven código `0`; los 5 comandos smoke funcionan dentro de xv6 y `pruebas` aparece en el segundo `ls`.

---

### `CU-02`: Inspección dinámica de memoria (`meminfo`)
- **Actor:** Usuario en el shell `$` de xv6 (o programa de usuario invocando la syscall).
- **Objetivo:** Consultar en tiempo real las métricas de memoria física libre y espacio virtual del proceso actual desde el núcleo.
- **Precondiciones:** Syscall `sys_meminfo` registrada en kernel y espacio de usuario; comando `meminfo` compilado e incluido en `UPROGS`.
- **Flujo principal:**
  1. El usuario ejecuta `$ meminfo`.
  2. `user/meminfo.c` invoca la syscall `meminfo(&info)` pasando la dirección de un `struct meminfo` válido en espacio de usuario.
  3. El núcleo lee el puntero con `argaddr(0)`, consulta dinámicamente:
     - `page_size = PGSIZE` (4096 bytes),
     - `free_pages = kfreecount()` recorriendo `kmem.freelist` bajo `acquire(&kmem.lock)` / `release(&kmem.lock)`,
     - `free_mem = free_pages * PGSIZE`,
     - `proc_sz = myproc()->sz`.
  4. El núcleo copia la estructura al espacio de usuario usando `copyout(p->pagetable, addr, (char *)&info, sizeof(info))`.
  5. El comando imprime la salida con formato claro (tamaño de página en bytes, marcos libres, memoria física libre en KiB/bytes, memoria del proceso en bytes) y retorna `0`.
- **Flujos alternos / de error:**
  - **E1 (Dirección de usuario inválida en syscall):** `copyout` falla; el núcleo devuelve `-1` sin `panic`, y `meminfo` reporta error y termina con código distinto de `0`.
  - **E2 (Argumentos inesperados):** El comando ignora o informa uso correcto sin bloquearse.
- **Postcondiciones:** Ningún lock queda retenido; las métricas reflejan el estado real y dinámico de `kmem.freelist` y `myproc()->sz`.
- **Criterios de aceptación:** Salida coincide con la estructura referencial del enunciado; ningún valor dinámico está hardcodeado; sin warnings bajo `-Wall -Werror`.

---

### `CU-03`: Experimentación de asignación, escritura y liberación de memoria (`memtest`)
- **Actor:** Usuario / evaluador en el shell `$` de xv6.
- **Objetivo:** Demostrar experimentalmente cómo cambian los marcos físicos libres y el tamaño virtual del proceso antes, durante y después de reservar, escribir y liberar memoria.
- **Precondiciones:** `CU-02` operativo (`sys_meminfo` y `meminfo`).
- **Flujo principal:**
  1. El usuario ejecuta `$ meminfo` (opcionalmente antes) y `$ memtest`.
  2. **Paso 1:** `memtest` consulta e imprime el estado inicial de memoria vía syscall `meminfo()`.
  3. **Paso 2:** Solicita múltiples páginas (ej. `N` páginas, como 10 o 16 páginas = 40–64 KiB) mediante `sbrk()` o `malloc()`.
  4. **Paso 3:** Escribe datos reales (ej. patrón distinto por página) en cada página solicitada para asegurar que la memoria física sea utilizada y verificable.
  5. **Paso 4:** Consulta nuevamente la memoria vía `meminfo()` y verifica que `proc_sz` aumentó y `free_pages` disminuyó proporcionalmente (considerando páginas de datos y posibles páginas de tablas de páginas).
  6. **Paso 5:** Libera la memoria (`sbrk(-n)` / `free()`) o finaliza el proceso, y se verifica posteriormente (dentro de `memtest` y/o ejecutando `$ meminfo` al terminar) la recuperación de los marcos físicos libres.
- **Flujos alternos / de error:**
  - **E1 (Solicitud excesiva sin memoria disponible):** `sbrk()`/`malloc()` retorna fallo (`(char*)-1` / `0`); `memtest` informa error limpiamente sin `panic`.
- **Postcondiciones:** Todos los marcos físicos reservados por `memtest` son recuperados al liberar/finalizar el proceso.
- **Criterios de aceptación:** Se documenta tabla comparativa (Inicial vs Tras reserva+escritura vs Post-liberación/salida), capturas de pantalla y las 4 respuestas de análisis teórico del Entregable 1.

---

### `CU-04`: Inspección de procesos activos y despachos del planificador (`psinfo`)
- **Actor:** Usuario en el shell `$` de xv6.
- **Objetivo:** Visualizar los procesos existentes en la tabla `proc[NPROC]` junto con su PID, nombre, estado y número de veces que fueron seleccionados por el planificador.
- **Precondiciones:** Campo `dispatches` (o equivalente) en `struct proc` inicializado en `0` en `allocproc()` e incrementado bajo `p->lock` en `scheduler()`; syscall `sys_psinfo` y comando `psinfo` operativos.
- **Flujo principal:**
  1. El usuario ejecuta `$ psinfo`.
  2. `user/psinfo.c` reserva un arreglo local `struct procinfo table[NPROC]` e invoca `psinfo(table, NPROC)`.
  3. El núcleo valida los argumentos (`argaddr(0)` y `argint(1)` > 0), recorre `proc[NPROC]` adquiriendo `p->lock` por cada entrada, copia a un búfer local en kernel (o copia segura fuera del `spinlock` para nunca llamar `copyout` sosteniendo un `spinlock`!) las entradas cuyo estado sea `!= UNUSED`: `pid`, `name`, `state`, `dispatches`.
  4. Transfiere los registros recopilados al espacio de usuario con `copyout()` y retorna la cantidad de procesos copiados.
  5. `user/psinfo.c` imprime la tabla formateada (`PID`, `NOMBRE`, `ESTADO`, `DESPACHOS`) traduciendo `enum procstate` a texto legible (`SLEEPING`, `RUNNABLE`, `RUNNING`, `ZOMBIE`, `USED`).
- **Flujos alternos / de error:**
  - **E1 (Capacidad insuficiente / negativa):** `max_procs <= 0` → syscall retorna `-1`; si hay más procesos activos que `max_procs`, copia como máximo `max_procs` sin desbordar el búfer de usuario.
  - **E2 (Puntero inválido):** `copyout` falla → syscall retorna `-1` sin `panic` y sin dejar locks tomados.
- **Postcondiciones:** Estado de la tabla de procesos intacto; conteo de despachos monótonamente creciente para cada proceso desde su creación.
- **Criterios de aceptación:** Muestra `init`, `sh`, `psinfo` y cualquier proceso concurrente con sus despachos > 0; sin deadlocks ni `panic` bajo `CPUS=1` y `CPUS=3`.

---

### `CU-05`: Experimentación multiprocesador de carga intensiva (`cpuwork`)
- **Actor:** Evaluador en el host (iniciando QEMU con `CPUS=1` y `CPUS=3`) y en el shell `$` de xv6.
- **Objetivo:** Evaluar el comportamiento del planificador Round Robin de xv6 con 1 vs 3 procesadores virtuales midiendo ticks (`uptime()`) y despachos.
- **Precondiciones:** `CU-04` operativo (`psinfo` y contador de despachos).
- **Flujo principal:**
  1. Desde el host, iniciar xv6 con `make qemu CPUS=1`.
  2. Ejecutar `$ cpuwork`.
  3. `cpuwork` registra `t_inicio = uptime()`, crea mediante `fork()` **al menos 3 procesos hijos** que ejecutan bucles intensivos de CPU comparables (evitando que el compilador optimice el bucle, p. ej. usando `volatile`).
  4. **Antes de que los hijos finalicen**, se consultan e imprimen las estadísticas mediante la syscall `psinfo()` (o ejecutando `psinfo` en paralelo desde el padre/shell) mostrando `PID`, `NOMBRE`, `ESTADO` (`RUNNABLE`/`RUNNING`) y `DESPACHOS`.
  5. El padre espera a todos los hijos con `wait()`, registra `t_fin = uptime()` y muestra el total de ticks transcurridos.
  6. Repetir el experimento **al menos 3 veces** en `CPUS=1`.
  7. Reiniciar xv6 con `make qemu CPUS=3` y repetir la prueba **al menos 3 veces** bajo exactamente la misma carga.
- **Flujos alternos / de error:**
  - **E1 (Fallo de `fork()`):** Si algún `fork()` retorna `-1`, esperar a los hijos ya creados, informar el error y terminar limpiamente.
  - **E2 (Carga demasiado corta):** Si `t_fin - t_inicio` es demasiado pequeño para distinguir `CPUS=1` vs `CPUS=3`, aumentar el número de iteraciones determinísticamente.
- **Postcondiciones:** Todos los hijos son recolectados con `wait()` (cero procesos zombis huérfanos); datos registrados para tabla comparativa.
- **Criterios de aceptación:** Al menos 3 repeticiones registradas para `CPUS=1` y 3 para `CPUS=3`; diferencia observable en ticks y estados simultáneos `RUNNING`; 4 preguntas teóricas respondidas con evidencias.

---

### `CU-06`: Inspección de metadatos de archivos, inodos y enlaces físicos (`fileinfo`)
- **Actor:** Usuario en el shell `$` de xv6.
- **Objetivo:** Mostrar metadatos reales de un archivo/directorio/dispositivo en el sistema de archivos de xv6 usando exclusivamente syscalls existentes (`open`, `fstat`, `close`).
- **Precondiciones:** Comando `fileinfo` compilado y registrado en `UPROGS`.
- **Flujo principal:**
  1. El usuario ejecuta `$ fileinfo <ruta>`.
  2. `user/fileinfo.c` valida `argc == 2`, abre la ruta con `open(argv[1], O_RDONLY)`, obtiene metadatos con `fstat(fd, &st)` y cierra con `close(fd)`.
  3. Traduce `st.type` (`T_FILE` → `Archivo regular`, `T_DIR` → `Directorio`, `T_DEVICE` → `Dispositivo`).
  4. Calcula bloques estimados redondeando hacia arriba: `bloques = (st.size == 0) ? 0 : (st.size + BSIZE - 1) / BSIZE` (con `BSIZE = 1024`).
  5. Imprime nombre/ruta, tipo, número de inodo (`st.ino`), tamaño en bytes (`st.size`), enlaces físicos (`st.nlink`), tamaño de bloque (`1024 bytes`) y bloques de datos estimados.
- **Secuencia de validación obligatoria (6 pruebas):**
  1. `echo Sistemas Operativos > datos.txt` → `fileinfo datos.txt`
  2. `echo Unidad II >> datos.txt` → `fileinfo datos.txt` (verificar aumento de tamaño)
  3. `ln datos.txt copia.txt`
  4. `fileinfo datos.txt` y `fileinfo copia.txt` (verificar mismo inodo y `Enlaces : 2`)
  5. `rm copia.txt` → `fileinfo datos.txt` (verificar `Enlaces : 1`)
  6. `fileinfo noexiste.txt` (verificar mensaje de error adecuado y código de salida != 0).
- **Flujos alternos / de error:**
  - **E1 (Falta argumento):** Imprime uso (`Uso: fileinfo <archivo>`) en `stderr` (fd 2) y sale con código `1`.
  - **E2 (Archivo inexistente / fallo de `open` o `fstat`):** Imprime error descriptivo en fd 2, cierra fd si estaba abierto y sale con código `1`.
- **Postcondiciones:** Descriptores de archivo cerrados; sin modificación del archivo consultado.
- **Criterios de aceptación:** Las 6 pruebas pasan con salida clara y consistente con el ejemplo referencial; capturas documentadas.

---

### `CU-07`: Experimentación de E/S con tamaños de búfer y análisis de caché (`iotest`)
- **Actor:** Evaluador en el shell `$` de xv6.
- **Objetivo:** Medir el impacto del tamaño de búfer de usuario (`1 B`, `128 B`, `1024 B`) sobre el número de llamadas al sistema `read()`/`write()` y el tiempo total en ticks, contrastándolo con la caché de bloques (`kernel/bio.c`).
- **Precondiciones:** Programa `iotest` compilado y registrado en `UPROGS`; espacio libre suficiente en `fs.img` (verificando límite de tamaño máximo de archivo en xv6 `MAXFILE * BSIZE`, ~268 KiB).
- **Flujo principal:**
  1. El usuario ejecuta `$ iotest` (o con parámetro opcional de tamaño/repeticiones).
  2. Para cada tamaño de búfer en `{1, 128, 1024}` bytes:
     - Abre/crea un archivo temporal de prueba (`O_CREATE | O_RDWR | O_TRUNC`).
     - Mide ticks iniciales con `uptime()`, escribe la carga total (ej. **64 KiB** = 65536 bytes; o configurable si se requiere más carga para resolución de ticks) contando cada llamada a `write()`, y registra `ticks_escritura` y `llamadas_write`.
     - Cierra y reabre el archivo en modo lectura (`O_RDONLY`).
     - Mide ticks iniciales con `uptime()`, lee la totalidad del archivo con el mismo tamaño de búfer contando cada llamada a `read()`, y registra `ticks_lectura` y `llamadas_read`.
     - Cierra y elimina el archivo temporal con `unlink()`.
  3. Imprime resumen tabular (tamaño de búfer, bytes totales, llamadas `write`, ticks escritura, llamadas `read`, ticks lectura).
  4. Repetir la batería **al menos 3 veces** en condiciones equivalentes.
  5. Revisar `kernel/bio.c` (`bcache`, `bget`, `bread`, `bwrite`, `brelse`) y `kernel/virtio_disk.c` para fundamentar el análisis teórico.
- **Flujos alternos / de error:**
  - **E1 (Resolución insuficiente del reloj):** Si las pruebas de 1024 B dan `0` ticks, incrementar carga o número de pasadas internas manteniendo condiciones equivalentes para los 3 tamaños de búfer.
  - **E2 (Error de creación/escritura/lectura):** Informar error, limpiar archivo temporal y retornar código != 0.
- **Postcondiciones:** Archivos temporales eliminados de `fs.img`; métricas reproducibles registradas.
- **Criterios de aceptación:** Relación esperada de llamadas verificada (65536 vs 512 vs 64 llamadas para 64 KiB); tabla comparativa de >= 3 repeticiones; 5 preguntas del Entregable 3 respondidas (incluyendo política LRU de `bcache`).

---

### `CU-08`: Validación de seguridad, protección usuario/núcleo y exclusión mutua (`sectest`)
- **Actor:** Evaluador / suite de pruebas de seguridad en el shell `$` de xv6.
- **Objetivo:** Comprobar que todas las syscalls implementadas validan entradas, usan `copyout`/`copyin`, protegen estructuras compartidas con locks y nunca provocan `panic` ante entradas maliciosas o erróneas.
- **Precondiciones:** Syscalls `sys_meminfo` y `sys_psinfo` implementadas; programa `sectest` registrado en `UPROGS`.
- **Flujo principal:**
  1. Ejecutar `$ sectest` en xv6.
  2. **Pruebas sobre `meminfo`:**
     - Invocar `meminfo((struct meminfo *)0)` (puntero nulo) → debe retornar `-1`.
     - Invocar `meminfo((struct meminfo *)0xffffffffffffffffULL)` (dirección fuera de espacio de usuario / espacio kernel) → debe retornar `-1`.
     - Invocar `meminfo` con dirección parcialmente fuera del límite de memoria del proceso (`sbrk(0) - 4`) → debe retornar `-1`.
  3. **Pruebas sobre `psinfo`:**
     - Invocar `psinfo(0, 10)` (puntero nulo) → debe retornar `-1`.
     - Invocar `psinfo((struct procinfo *)0xdeadbeef0000ULL, 10)` (dirección inválida) → debe retornar `-1`.
     - Invocar `psinfo(valid_buf, 0)` y `psinfo(valid_buf, -5)` (tamaño de búfer nulo o negativo) → debe retornar `-1`.
     - Invocar `psinfo(small_buf, 1)` (búfer pequeño válido de 1 entrada) → debe copiar como máximo 1 proceso sin desbordar memoria ni provocar fallo.
  4. **Prueba de integridad post-ataque:** Invocar `meminfo(&ok)` y `psinfo(ok_buf, NPROC)` tras todas las pruebas negativas y confirmar que el sistema sigue operativo, sin `panic` ni locks bloqueados.
- **Flujos alternos / de error:**
  - **E1 (Alguna prueba retorna `0` en entrada inválida o provoca `panic`):** La prueba falla explícitamente; bloquea el cierre de `M4` hasta corregir la syscall correspondiente.
- **Postcondiciones:** Sistema operativo estable tras la batería negativa; capturas de evidencia registradas.
- **Criterios de aceptación:** 100% de pruebas negativas devuelven `-1` (o truncamiento seguro controlado en búfer pequeño) y 0 `panic` en `CPUS=1` y `CPUS=3`.

---

### `CU-09`: Análisis comparativo de sistemas distribuidos (`xv6` vs `Linux`)
- **Actor:** Equipo (coordinado por Integrante 3).
- **Objetivo:** Elaborar un análisis técnico riguroso comparando `xv6` frente a `Linux` e identificar las brechas para usar xv6 en un sistema distribuido (sin implementar red).
- **Precondiciones:** Conocimiento verificado del código fuente de xv6 (`pipe.c`, `file.c`, `proc.c`, `vm.c`, `syscall.c`).
- **Flujo principal:**
  1. Comparar `xv6` vs `Linux` en los 5 ejes obligatorios:
     - Comunicación entre procesos (IPC),
     - Comunicación mediante redes,
     - Procesamiento distribuido,
     - Control de acceso y protección de recursos,
     - Mecanismos de seguridad.
  2. Enumerar y justificar las funcionalidades adicionales requeridas para que xv6 opere como nodo de un sistema distribuido (pila TCP/IP + driver NIC, sockets, usuarios/permisos/autenticación, sincronización de relojes, RPC/mensajería, tolerancia a fallos).
  3. Consolidar en documento Markdown (`docs/ANALISIS_SISTEMAS_DISTRIBUIDOS.md`) y trasladar al informe técnico PDF.
- **Criterios de aceptación:** Cuadro comparativo completo con los 5 ejes explícitos y lista justificada de componentes faltantes.

---

### `CU-10`: Verificación de integración total y no regresión (`Gate M4`)
- **Actor:** Equipo completo y CI de GitHub Actions (`.github/workflows/test.yml`).
- **Objetivo:** Certificar que la integración final en `main` no rompió ninguna funcionalidad original de xv6 y pasa el formato y las pruebas oficiales del MIT.
- **Precondiciones:** Todos los entregables obligatorios (`M1`, `M2`, `M3`, `M4A`, `M4B`) fusionados en `main` vía PR.
- **Flujo principal:**
  1. Ejecutar `make fmt && git diff --exit-code`.
  2. Ejecutar `make clean && make kernel/kernel fs.img` (cero warnings con `-Wall -Werror`).
  3. Ejecutar todos los comandos nuevos en `make qemu`: `meminfo`, `memtest`, `psinfo`, `cpuwork`, `fileinfo`, `iotest`, `sectest`.
  4. Ejecutar la suite oficial de regresión: `./test-xv6.py usertests` y `./test-xv6.py crash`.
  5. Confirmar ejecución en verde del workflow `.github/workflows/test.yml` en GitHub.
- **Criterios de aceptación:** 100% de pruebas en verde sin regresiones; condición obligatoria de salida de `M4`.

---

### `CU-11`: Consolidación del Informe Técnico PDF (11 secciones)
- **Actor:** Equipo completo (3 integrantes).
- **Objetivo:** Entregar el informe técnico en formato PDF con las 11 secciones obligatorias y todas las evidencias numeradas y vinculadas a cada entregable.
- **Flujo principal:** Redactar Portada, Introducción, Objetivos, Entorno de desarrollo (incluyendo commit base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`), Funcionalidades implementadas, Fragmentos relevantes de código explicados, Pruebas y evidencias numeradas, Análisis y discusión (todas las preguntas de E1–E4 + tablas comparativas), Conclusiones, Referencias bibliográficas y Enlace al repositorio GitHub; exportar y revisar PDF final.
- **Criterios de aceptación:** Contiene las 11 secciones exactas del enunciado, todas las evidencias numeradas/descritas y cero inconsistencias con el código en `main`.

---

### `CU-12`: Publicación y auditoría del repositorio GitHub del equipo
- **Actor:** Equipo completo (3 integrantes).
- **Objetivo:** Garantizar que el repositorio `xv6-riscv-unjbg` cumple todos los requisitos de entrega de la Sección 6.2.
- **Flujo principal:** Actualizar `README.md` (nombres de los 3 integrantes, descripción, requisitos de software, compilación, ejecución, ejemplos de uso de todos los comandos nuevos, commit base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`), verificar que `LICENSE` y autorías del MIT se conservan, confirmar visibilidad/acceso para el docente y auditar `git shortlog -sn` verificando commits genuinos de los 3 integrantes.
- **Criterios de aceptación:** Checklist de Sección 6.2 al 100%, repo limpio y accesible.

---

### `CU-13`: Sustentación oral y video de respaldo
- **Actor:** Equipo completo (3 integrantes, vestimenta formal).
- **Objetivo:** Presentar y defender el proyecto en máx. 15 minutos con máx. 10 diapositivas y demo funcional.
- **Flujo principal:** Elaborar deck <= 10 diapositivas, dividir exposición equitativamente entre los 3 integrantes, ensayar demostración en vivo de todos los comandos y explicación del código, preparar banco de preguntas técnicas del docente y grabar video de respaldo de 3–5 minutos.
- **Criterios de aceptación:** Presentación <= 10 slides, ensayo <= 15 min, video de respaldo de 3–5 min verificado y los 3 integrantes capaces de explicar todo el código.

---

### `CU-14` *(Opcional)*: Extensión adicional post-obligatorios
- **Actor:** Equipo completo (solo tras cerrar `CU-10` al 100%).
- **Objetivo:** Implementar una extensión opcional (candidatas: `syscount`, `trace`, `iostat`, `vmmap` o planificador alternativo) sin afectar la estabilidad de lo obligatorio.
- **Criterios de aceptación:** Se trabaja en rama separada desde `main`, pasa las mismas compuertas de `CU-10` y se documenta claramente como extensión opcional.
