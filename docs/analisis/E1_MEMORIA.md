# Entregable 1 — Experimentación y Análisis de Gestión de Memoria (`TSK-01.5`)

## 1. Trazabilidad

- **Tarea:** `[TSK-01.5]` Experimentación, evidencias y análisis teórico de Memoria (E1)
- **Linear Issue:** `SYS-90` · **Milestone:** `M1 — Entregable 1: Memoria`
- **Casos de Uso:** `CU-02`, `CU-03`, `CU-11`
- **Responsable:** Aron Rene Cachicatari Quito (`@aron-quito`, Integrante 1)
- **Rama Git:** `docs/08-entregable1-analisis`
- **Commit base oficial de xv6:** `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`
- **Componentes evaluados:**
  - Conteo seguro de marcos físicos libres (`kfreecount()`): `kernel/kalloc.c`, `kernel/defs.h` (`TSK-01.1` / `SYS-79`, PR #10)
  - Syscall segura `sys_meminfo` con validación y `copyout()`: `kernel/sysproc.c`, `kernel/syscall.c`, `user/usys.pl` (`TSK-01.2` / `SYS-82`, PR #14)
  - Contrato ABI compartido (`struct meminfo`, `SYS_meminfo = 23`): `kernel/sysinfo.h`, `kernel/syscall.h`, `user/user.h` (`TSK-00.3`)
  - Comando de usuario `meminfo`: `user/meminfo.c`, `Makefile` (`TSK-01.3` / `SYS-85`, PR #17)
  - Programa de prueba `memtest`: `user/memtest.c`, `Makefile` (`TSK-01.4` / `SYS-86`, PR #18)

---

## 2. Metodología Experimental

Las pruebas se ejecutaron en **Debian 11 ARM64** (VM UTM) compilando con `riscv64-linux-gnu-gcc 10.2.1` (`-Wall -Werror`) y emulando sobre **xPack QEMU 9.2.4 (`qemu-system-riscv64`)** con memoria física de 128 MiB (`PHYSTOP = KERNBASE + 128 * 1024 * 1024`).

Para comprobar tanto el funcionamiento determinístico en uniprocesador como la ausencia de condiciones de carrera en el lock `kmem.lock` bajo multiprocesador, se ejecutaron las siguientes secuencias en **`make qemu CPUS=1`** y **`make qemu CPUS=3`**:

```sh
meminfo
memtest
meminfo
memtest 32
meminfo
memtest 512
meminfo
```

Cada ejecución de `memtest` (`user/memtest.c`) ejecuta de forma verificable los **5 pasos obligatorios**:
1. **Consulta inicial:** invoca `meminfo(&m_init)` para capturar el estado base de `page_size`, `free_pages`, `free_bytes` y `proc_sz`.
2. **Reserva de memoria:** solicita `N * PGSIZE` bytes mediante `sbrk(bytes)` (modo *eager*, invocando `growproc()` en el núcleo).
3. **Escritura y verificación multi-página:** escribe tres patrones diferenciados por página (inicio, mitad y final de cada página de 4096 bytes) y verifica su lectura íntegra para comprobar que los marcos físicos respaldan efectivamente cada página virtual.
4. **Reconsulta de memoria:** invoca `meminfo(&m_after)` y verifica que `proc_sz` creció exactamente en `N * 4096` bytes y que `free_pages` disminuyó proporcionalmente.
5. **Liberación y recuperación:** invoca `sbrk(-bytes)` (`uvmdealloc()` -> `kfree()`), reconsulta con `meminfo(&m_freed)` verificando la recuperación inmediata de los marcos de datos y el retorno de `proc_sz` al tamaño original, y finalmente se ejecuta `$ meminfo` desde el shell tras finalizar el proceso para confirmar la recuperación total de recursos (`0` fugas).

---

## 3. Evidencias Visuales Reales

### 3.1. Ejecución base (`CPUS=1`): `meminfo`, `memtest` (16 páginas) y verificación post-salida

![Evidencia E1 — CPUS=1: meminfo inicial, memtest (16 páginas) y recuperación post-salida](../evidencias/evidencia-e1-01-meminfo-memtest16.png)

### 3.2. Escalamiento multi-página (`CPUS=1`): `memtest 32` (128 KiB) y `memtest 512` (2 MiB, frontera Sv39 L0)

![Evidencia E1 — CPUS=1: memtest 32 y memtest 512 demostrando asignación de marco de tabla de páginas L0 Sv39](../evidencias/evidencia-e1-02-memtest32-memtest512.png)

### 3.3. Validación multiprocesador (`CPUS=3`): consistencia de `kmem.lock` en `meminfo` y `memtest`

![Evidencia E1 — CPUS=3: arranque SMP con 3 harts, meminfo y memtest sin condiciones de carrera](../evidencias/evidencia-e1-03-cpus3-concurrencia.png)

---

## 4. Tabla Comparativa de Resultados Experimentales

### 4.1. Comparativa antes, durante y después de reservar, escribir y liberar memoria (`CPUS=1` y `CPUS=3`)

| Escenario / Fase | Tamaño de página (`PGSIZE`) | Marcos libres (`free_pages`) | Memoria física libre (`KiB`) | Memoria virtual del proceso (`proc_sz`) | Variación de marcos vs. inicio de fase |
|---|---:|---:|---:|---:|---|
| **Baseline en shell:** `$ meminfo` (antes de pruebas) | 4096 bytes | **32535** | 130140 KiB | 16384 bytes (4 págs) | Referencia base del sistema |
| **`memtest` (16 págs / 64 KiB)** — Paso 1 (Inicial) | 4096 bytes | 32534 | 130136 KiB | 20480 bytes (5 págs) | −1 marco respecto a `meminfo` (binario +1 pág) |
| **`memtest` (16 págs / 64 KiB)** — Paso 4 (Tras `sbrk` + escritura) | 4096 bytes | **32518** | 130072 KiB | **86016 bytes** (+65536) | **−16 marcos** (−64 KiB) |
| **`memtest` (16 págs / 64 KiB)** — Paso 5 (Tras `sbrk(-65536)`) | 4096 bytes | **32534** | 130136 KiB | **20480 bytes** | **+16 marcos** recuperados (100 %) |
| **Post-salida:** `$ meminfo` tras finalizar `memtest` | 4096 bytes | **32535** | 130140 KiB | 16384 bytes | Recuperación completa (0 fugas) |
| **`memtest 32` (32 págs / 128 KiB)** — Paso 1 (Inicial) | 4096 bytes | 32534 | 130136 KiB | 20480 bytes | Estado inicial idéntico |
| **`memtest 32` (32 págs / 128 KiB)** — Paso 4 (Tras `sbrk` + escritura) | 4096 bytes | **32502** | 130008 KiB | **151552 bytes** (+131072) | **−32 marcos** (−128 KiB) |
| **`memtest 32` (32 págs / 128 KiB)** — Paso 5 (Tras `sbrk(-131072)`) | 4096 bytes | **32534** | 130136 KiB | **20480 bytes** | **+32 marcos** recuperados (100 %) |
| **`memtest 512` (512 págs / 2 MiB)** — Paso 1 (Inicial) | 4096 bytes | 32534 | 130136 KiB | 20480 bytes | Estado inicial idéntico |
| **`memtest 512` (512 págs / 2 MiB)** — Paso 4 (Tras `sbrk` + escritura) | 4096 bytes | **32021** | 128084 KiB | **2117632 bytes** (+2097152) | **−513 marcos** (512 datos + **1 tabla L0 Sv39**) |
| **`memtest 512` (512 págs / 2 MiB)** — Paso 5 (Tras `sbrk(-2097152)`) | 4096 bytes | **32533** | 130132 KiB | **20480 bytes** | **+512 marcos** de datos liberados (1 tabla L0 viva) |
| **Post-salida:** `$ meminfo` tras finalizar `memtest 512` | 4096 bytes | **32535** | 130140 KiB | 16384 bytes | `freewalk()` en `exit()` libera el marco #513 (0 fugas) |

> **Nota sobre `CPUS=1` vs. `CPUS=3`:** En ambos entornos las métricas observadas fueron exactamente idénticas (`32535 → 32534 → 32518 → 32534 → 32535` para 16 páginas y `32534 → 32502 → 32534` para 32 páginas), demostrando la correcta sincronización de `kmem.freelist` mediante `acquire(&kmem.lock)` y `release(&kmem.lock)`.

### 4.2. Observaciones clave de la tabla

1. **Proporcionalidad directa en reservas intra-tabla (16 y 32 páginas):** Como `20480 + 131072 = 151552 bytes < 2 MiB`, todas las páginas solicitadas caen dentro de la misma tabla de páginas hoja (nivel L0 de Sv39, que cubre 512 entradas × 4 KiB = 2 MiB), por lo que el consumo es exactamente `1 marco físico por cada página virtual` (16 y 32 marcos respectivamente).
2. **Evidencia empírica de metadatos de paginación (`memtest 512`):** Al solicitar **512 páginas** (`2097152 bytes`), la dirección virtual máxima (`2117632 bytes`) cruza la frontera de 2 MiB (`0x200000`). En consecuencia, `mappages()` invoca `walk(..., alloc=1)` y reserva **1 marco físico adicional** para una nueva tabla de páginas L0: se consumen **513 marcos** para 512 páginas virtuales. Al ejecutar `sbrk(-2097152)`, `uvmdealloc()` / `uvmunmap()` libera únicamente las **512 páginas hoja** (`32021 → 32533`), dejando esa tabla L0 reservada hasta que el proceso finaliza y `proc_freepagetable()` -> `freewalk()` devuelve el marco #513 a `kmem.freelist` (comprobado al volver a ver `32535` en `$ meminfo`).
3. **Diferencia de tamaño inicial entre `meminfo` y `memtest`:** El proceso `meminfo` ocupa `proc_sz = 16384 bytes` (4 páginas), mientras que `memtest` (que contiene mayor código y lógica de pruebas) ocupa `proc_sz = 20480 bytes` (5 páginas). Por ello, al consultar memoria desde dentro de `memtest`, el sistema reporta exactamente `1 marco libre menos` (`32534` frente a `32535`), confirmando que los valores son completamente dinámicos.

---

## 5. Análisis Teórico Obligatorio (Fundamentado en `xv6-riscv`)

### 5.1. Diferencia entre página (*page*) y marco de página (*page frame*)

- **Página (*page*):** Es la unidad lógica de división del **espacio de direcciones virtuales** de un proceso. En `xv6-riscv`, cada proceso posee su propio espacio virtual independiente que comienza en la dirección virtual `0` y se extiende hasta `p->sz` (más las páginas especiales altas `TRAPFRAME` y `TRAMPOLINE`). El tamaño de página viene definido por arquitectura en `kernel/riscv.h` como `PGSIZE = 4096` bytes (4 KiB).
- **Marco de página (*page frame*):** Es la unidad física de división de la **memoria RAM real** gestionada por el núcleo. En `xv6-riscv` (plataforma QEMU `virt`), la RAM utilizable se extiende desde `KERNBASE` (`0x80000000L`) hasta `PHYSTOP` (`KERNBASE + 128 MiB`, definido en `kernel/memlayout.h`), y el rango libre tras la imagen del kernel (`end` hasta `PHYSTOP`) se particiona en marcos físicos contiguos alineados de `4096` bytes.
- **Relación entre ambos (traducción Sv39):** El hardware MMU de RISC-V (modo **Sv39**, direcciones virtuales de 39 bits con 3 niveles de tablas de páginas: L2 → L1 → L0) traduce cada número de página virtual (*VPN*) a un número de marco físico (*PPN*) mediante entradas de tabla de páginas (*PTE*, 64 bits) gestionadas por `walk()` y `mappages()` en `kernel/vm.c`. Una página virtual puede estar mapeada a cualquier marco físico (no necesitan ser contiguos en RAM), puede no tener marco físico asignado todavía (p. ej. asignación perezosa), o un mismo marco físico podría estar mapeado en múltiples espacios virtuales (como la página de código `TRAMPOLINE`).

---

### 5.2. ¿Cómo administra `xv6` la memoria física disponible (`kalloc`/`kfree` y lista enlazada libre)?

La gestión de marcos físicos en `xv6-riscv` se concentra en `kernel/kalloc.c` y destaca por su simplicidad y eficiencia en espacio:

1. **Inicialización (`kinit()` y `freerange()`):** Durante el arranque del núcleo, `kinit()` inicializa el `spinlock` global `kmem.lock` y llama a `freerange(end, (void *)PHYSTOP)`, donde `end` es el símbolo del enlazador (`kernel.ld`) que marca el primer byte libre después del código y datos del kernel. `freerange()` alinea hacia arriba con `PGROUNDUP(pa_start)` y recorre la RAM en saltos de `PGSIZE`, invocando `kfree(p)` sobre cada marco físico disponible.
2. **Lista enlazada libre *in-place* (`kmem.freelist`):** `xv6` no mantiene un mapa de bits (*bitmap*) ni un arreglo externo para rastrear los marcos libres. En su lugar, aprovecha los primeros 8 bytes de cada marco físico **actualmente libre** para almacenar un nodo `struct run { struct run *next; }`. Así, la estructura de administración tiene **cero sobrecosto de memoria adicional** y opera como una pila **LIFO** (*Last-In, First-Out*) en tiempo $O(1)$:
   - **`kfree(void *pa)`:** Valida que `pa` esté alineada a `PGSIZE` y dentro de `[end, PHYSTOP)` (de lo contrario ejecuta `panic("kfree")`), rellena los 4096 bytes con `1` (`memset(pa, 1, PGSIZE)`) para detectar accesos *use-after-free*, adquiere `kmem.lock`, inserta el marco al inicio de `kmem.freelist` (`r->next = kmem.freelist; kmem.freelist = r;`) y libera el lock.
   - **`kalloc(void)`:** Adquiere `kmem.lock`, extrae el nodo cabeza `r = kmem.freelist`, avanza el puntero `kmem.freelist = r->next`, libera el lock y, si obtuvo un marco, lo rellena con `5` (`memset((char *)r, 5, PGSIZE)`) para detectar lecturas de memoria no inicializada. Si no quedan marcos libres, retorna `0`.
3. **Concurrencia y conteo dinámico (`kfreecount()`):** En entornos multiprocesador (`CPUS > 1`), múltiples *harts* pueden solicitar o liberar páginas simultáneamente. La exclusión mutua está garantizada por `kmem.lock`. Nuestra función `kfreecount()` (`kernel/kalloc.c`, `TSK-01.1`) adquiere `kmem.lock`, recorre la lista enlazada `kmem.freelist` contando los nodos hasta `0` y libera el lock antes de retornar, asegurando una lectura consistente en cualquier número de CPUs.

---

### 5.3. ¿Por qué el tamaño de memoria virtual de un proceso (`p->sz`) no necesariamente coincide con la memoria física asignada?

El campo `p->sz` de `struct proc` (`kernel/proc.h`) solo registra el **límite superior del espacio virtual de usuario** (`[0, p->sz)`), pero la cantidad real de marcos físicos consumidos por el proceso puede ser **mayor** o **menor** que $\lceil p\text{->}sz / \text{PGSIZE} \rceil$ por cuatro razones estructurales en `xv6-riscv`:

1. **Sobrecosto de tablas de páginas Sv39 y estructuras del núcleo (`física > virtual`):** Cada proceso necesita, además de sus páginas de código, datos y pila, marcos físicos para almacenar su propia jerarquía de tablas de páginas (mínimo 3 marcos: raíz L2, L1 y L0, y marcos L0/L1 adicionales cada vez que el espacio virtual supera múltiplos de 2 MiB o 1 GiB). **Esto quedó demostrado experimentalmente en `memtest 512`:** al crecer `p->sz` en 512 páginas virtuales (`+2097152 bytes`), el núcleo consumió **513 marcos físicos** (+1 marco para la nueva tabla L0); y al encoger `p->sz` con `sbrk(-2097152)`, `uvmdealloc()` devolvió solo las 512 páginas de datos, manteniendo esa tabla L0 asignada hasta `freewalk()` en `exit()`.
2. **Páginas de sistema mapeadas fuera de `[0, p->sz)` (`física > virtual`):** Todo proceso en `xv6` tiene asignados marcos físicos adicionales que no se contabilizan en `p->sz`: su página de contexto **`TRAPFRAME`** (1 marco físico por proceso), su pila de núcleo **`KSTACK`** (1 marco físico por proceso asignado en `proc_mapstacks()`), y el mapeo compartido de **`TRAMPOLINE`** (`kernel/memlayout.h`).
3. **Asignación perezosa / paginación por demanda (`física < virtual`):** En esta versión de `xv6-riscv`, la syscall `sys_sbrk` (`kernel/sysproc.c`) soporta el modo `SBRK_LAZY` (invocable desde espacio de usuario con `sbrklazy(n)` en `user/ulib.c`). En ese modo, `sys_sbrk` incrementa `myproc()->sz += n` **sin asignar ningún marco físico**; los marcos solo se reservan bajo demanda en `vmfault()` (`kernel/vm.c`) cuando el proceso efectivamente lee o escribe en cada página. Por tanto, un proceso puede tener un `p->sz` muy grande con pocos marcos físicos realmente ocupados.
4. **Página guarda, alineación y gestor `malloc()` en espacio de usuario:** Al cargar un programa con `exec()` (`kernel/exec.c`), `xv6` reserva una **página guarda** (*guard page*) sin permiso `PTE_U` debajo de la pila de usuario (inaccesible para el proceso pero contabilizada en `p->sz`), y redondea segmentos hacia arriba a múltiplos de `PGSIZE` (fragmentación interna). Además, cuando un programa usa `malloc()` y luego llama a `free()` (`user/umalloc.c`), la memoria liberada se conserva en la lista libre interna de `umalloc` en espacio de usuario **sin llamar a `sbrk(-n)`**, de modo que `p->sz` y los marcos físicos asignados al proceso no disminuyen hasta que el proceso finaliza.

---

### 5.4. ¿Implementa `xv6` intercambio de páginas (*swapping*) con almacenamiento secundario y en qué se diferencia de otros SO?

**No.** `xv6-riscv` **no implementa intercambio de páginas (*swapping*)** ni paginación hacia disco (*page-out* / *page-in* desde almacenamiento secundario):

- El disco virtual `fs.img` (bloque de 1024 bytes, gestionado por `kernel/bio.c`, `kernel/log.c` y `kernel/fs.c`) se utiliza exclusivamente para el **sistema de archivos**, no como respaldo de memoria virtual.
- Todas las páginas físicas asignadas a un proceso permanecen residentes en RAM desde que se asignan hasta que el proceso ejecuta `sbrk(-n)` o termina (`exit()` -> `freeproc()`).
- No existe partición/archivo de *swap*, tabla de respaldo en disco ni algoritmo de reemplazo de páginas (como *Clock*, *LRU* o *Second Chance*). Cuando `kmem.freelist` se vacía (`kalloc()` retorna `0`), las asignaciones simplemente fallan: `sbrk()` devuelve `-1`, `fork()` fracasa o un fallo perezoso en `vmfault()` termina el proceso (`setkilled(p)`).

#### Comparativa: `xv6-riscv` frente a sistemas operativos modernos (p. ej. Linux)

| Aspecto de gestión de memoria | `xv6-riscv` | Sistemas operativos modernos (Linux) |
|---|---|---|
| **Intercambio (*swapping*) a disco** | No implementado; toda página asignada reside en RAM. | Soportado mediante particiones/archivos de *swap* y *zram* comprimido. |
| **Algoritmo de reemplazo de páginas** | Inexistente. | Listas LRU activas/inactivas y *Multi-Gen LRU* (MGLRU) con bit de acceso/sucio (*A/D*) en hardware. |
| **Agotamiento de RAM** | `kalloc()` retorna `0` y la syscall falla (o el proceso muere en `vmfault`). | Reclamo de *page cache*, *swapping*, compactación y, en última instancia, *OOM Killer*. |
| **Asignador físico** | Lista enlazada única LIFO de marcos de 4 KiB (`kalloc.c`) con 1 `spinlock` global. | *Buddy Allocator* (bloques $2^k$ páginas) + asignadores *SLUB* por CPU (sin contención global) + *Huge Pages* (2 MiB / 1 GiB). |
| **Optimización de `fork()` y archivos** | `uvmcopy()` copia página por página inmediatamente; sin `mmap`. | *Copy-on-Write* (COW) en `fork()`, archivos mapeados en memoria (`mmap`) y *page cache* unificada. |
| **Objetivo de diseño** | Claridad pedagógica (~8000 líneas de C) para comprender los mecanismos esenciales. | Máximo rendimiento, escalabilidad en cientos de núcleos y sobreasignación segura de memoria. |

---

## 6. Validación de Seguridad, Integridad y No Regresión

- **Frontera usuario/núcleo:** `sys_meminfo()` valida puntero nulo (`addr == 0`) y transfiere la estructura únicamente mediante `copyout(p->pagetable, p->sz, addr, (char *)&info, sizeof(info))`, devolviendo `-1` sin `panic` ante direcciones inválidas (verificado adicionalmente en la suite de seguridad `sectest` del Entregable 4).
- **Suite automatizada U02 (`scripts/test-u02.py --cpus 1,3`):** `PASS` en `base-smoke`, `meminfo`, `memtest`, `psinfo`, `cpuwork`, `fileinfo`, `iotest` y `sectest` tanto en `CPUS=1` como en `CPUS=3`.
- **Regresión oficial de xv6:** `./test-xv6.py -q usertests` (`ALL TESTS PASSED`) y `./test-xv6.py crash` (`log`, `forphan`, `dorphan`: `OK`) ejecutados sin regresiones en CI (`ci-u02.yml` 4/4 en verde).

---

## 7. Conclusiones

1. Se implementó e integró de extremo a extremo el subsistema de inspección dinámica de memoria de `xv6-riscv` (`kfreecount()`, `sys_meminfo()`, `user/meminfo.c` y `user/memtest.c`), verificando métricas reales en tiempo de ejecución sin valores hardcodeados y sin afectar los servicios base del sistema operativo.
2. Los experimentos en QEMU (`CPUS=1` y `CPUS=3`) confirmaron que los marcos físicos disminuyen exactamente al reservar y escribir páginas con `sbrk()`, y se recuperan íntegramente al liberar con `sbrk(-bytes)` y finalizar el proceso (`32535 → 32518 / 32502 / 32021 → 32535`, cero fugas).
3. El experimento de 512 páginas (`2 MiB`) brindó evidencia directa del costo real de las tablas de páginas Sv39 (513 marcos consumidos para 512 páginas virtuales y liberación diferida del marco L0 en `freewalk()`), conectando la práctica en kernel con los fundamentos teóricos de memoria virtual y física.
