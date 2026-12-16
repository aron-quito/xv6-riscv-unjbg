# Entregable 3 — Experimentación y Análisis de Archivos y Entrada/Salida (`TSK-03.4`)

## 1. Trazabilidad

- **Tarea:** `[TSK-03.4]` Experimentación E/S (>= 3 reps), análisis de `bio.c` y documentación (E3)
- **Linear Issue:** `SYS-84` · **Milestone:** `M3 — Entregable 3: Archivos y E/S`
- **Casos de Uso:** `CU-06`, `CU-07`, `CU-11`
- **Responsable:** Johan Anibal Mamani Catacora (`@jsondev999`, Integrante 3)
- **Rama Git:** `docs/17-entregable3-analisis`
- **Componentes evaluados:**
  - Comandos de usuario y shell: [`user/fileinfo.c`](../../user/fileinfo.c), [`user/sh.c`](../../user/sh.c) ([PR #8](https://github.com/aron-quito/xv6-riscv-unjbg/pull/8)), [`user/iotest.c`](../../user/iotest.c) ([PR #19](https://github.com/aron-quito/xv6-riscv-unjbg/pull/19))
  - Evidencias funcionales de `fileinfo`: [`docs/evidencias/evidencia-e3-fileinfo.md`](../evidencias/evidencia-e3-fileinfo.md) ([PR #16](https://github.com/aron-quito/xv6-riscv-unjbg/pull/16))
  - Subsistema de archivos, caché y disco en núcleo: [`kernel/fs.h`](../../kernel/fs.h), [`kernel/file.h`](../../kernel/file.h), [`kernel/file.c`](../../kernel/file.c), [`kernel/log.c`](../../kernel/log.c), [`kernel/buf.h`](../../kernel/buf.h), [`kernel/bio.c`](../../kernel/bio.c), [`kernel/virtio_disk.c`](../../kernel/virtio_disk.c)

---

## 2. Metodología Experimental (`iotest`)

Para evaluar el impacto del tamaño del búfer de espacio de usuario sobre el número de llamadas al sistema y el tiempo de ejecución en ticks, se ejecutaron **3 repeticiones consecutivas** de `iotest` en condiciones equivalentes dentro de **QEMU (`make qemu CPUS=3`)**, seguidas de `ls` para verificar la limpieza del sistema de archivos:

```sh
iotest
iotest
iotest
ls
```

Cada corrida de `iotest` (`user/iotest.c`) realiza en orden:
1. **Carga idéntica por fase:** escribe y luego lee exactamente **`1 KiB` (`1024 bytes`)** con tres tamaños de búfer obligatorios: **`1 B`**, **`128 B`** y **`1024 B`**.
   - *Justificación de la carga por defecto:* en xv6 (`kernel/file.c` / `kernel/log.c`), cada llamada individual a `write()` sobre un archivo regular abre y cierra una transacción síncrona completa del registro WAL (`begin_op()` … `end_op()` → `commit()`). Usar `1 KiB` (`1024` commits síncronos en el caso de `1 B`) produce una diferencia muy marcada en ticks (~`140` ticks frente a `0`–`2` ticks) manteniendo cada ejecución bajo ~`30 s`; `user/iotest.c` también admite `iotest [kib (1-256)] [reps (1-10)]` para pruebas ampliadas respetando el límite `MAXFILE * BSIZE = 268 KiB`.
2. **Instrumentación:** contabiliza cada invocación exitosa a `write()` y `read()`, y mide el intervalo en ticks del temporizador mediante `uptime()` antes y después de cada fase.
3. **Limpieza:** elimina el archivo temporal `iotest.tmp` mediante `unlink()` al terminar cada caso para no dejar residuos en el directorio raíz.

---

## 3. Evidencias Visuales Reales

1. **Tres repeticiones consecutivas de `iotest` en `make qemu` (`CPUS=3`):**

   ![Evidencia E3 — 3 repeticiones de iotest en make qemu (CPUS=3)](../evidencias/evidencia-e3-03-iotest-3reps.png)

2. **Verificación posterior con `ls` (confirmando ausencia de `iotest.tmp`):**

   ![Evidencia E3 — Verificación de limpieza con ls tras iotest](../evidencias/evidencia-e3-04-iotest-ls.png)

*(Las evidencias visuales y transcripción de las 6 pruebas funcionales de `fileinfo` — creación, anexado con `>>`, `ln`, verificación de inodo compartido `25` y `Enlaces : 1 → 2 → 1`, `rm` y manejo de archivo inexistente — se encuentran documentadas en [`docs/evidencias/evidencia-e3-fileinfo.md`](../evidencias/evidencia-e3-fileinfo.md)).*

---

## 4. Resultados Experimentales y Tablas Comparativas

### 4.1. Detalle por repetición (`make qemu CPUS=3`, carga = `1024 bytes`)

| Búfer (`B`) | Repetición | Bytes por fase | Llamadas `write()` | Ticks escritura (`uptime()`) | Llamadas `read()` | Ticks lectura (`uptime()`) |
|---:|---|---:|---:|---:|---:|---:|
| **`1 B`** | Rep 1 | `1024` | `1024` | **`140`** | `1024` | **`1`** |
| **`1 B`** | Rep 2 | `1024` | `1024` | **`140`** | `1024` | **`1`** |
| **`1 B`** | Rep 3 | `1024` | `1024` | **`141`** | `1024` | **`0`** |
| **`128 B`** | Rep 1 | `1024` | `8` | **`2`** | `8` | **`0`** |
| **`128 B`** | Rep 2 | `1024` | `8` | **`2`** | `8` | **`0`** |
| **`128 B`** | Rep 3 | `1024` | `8` | **`2`** | `8` | **`0`** |
| **`1024 B`** | Rep 1 | `1024` | `1` | **`1`** | `1` | **`0`** |
| **`1024 B`** | Rep 2 | `1024` | `1` | **`0`** | `1` | **`0`** |
| **`1024 B`** | Rep 3 | `1024` | `1` | **`0`** | `1` | **`0`** |

### 4.2. Tabla comparativa consolidada (promedios de 3 repeticiones)

| Tamaño de búfer | Llamadas `write()` | Llamadas `read()` | Reducción de syscalls vs `1 B` | Promedio ticks escritura | Promedio ticks lectura | Aceleración escritura vs `1 B` |
|---:|---:|---:|---:|---:|---:|---|
| **`1 B`** | `1024` | `1024` | `1×` (base) | **`140.33`** (`140, 140, 141`) | **`0.67`** (`1, 1, 0`) | Base (`100%` del costo) |
| **`128 B`** | `8` | `8` | **`128×` menos** | **`2.00`** (`2, 2, 2`) | **`0.00`** (`0, 0, 0`) | **`70.2×` más rápido** (**`-98.6%`**) |
| **`1024 B`** | `1` | `1` | **`1024×` menos** | **`0.33`** (`1, 0, 0`) | **`0.00`** (`0, 0, 0`) | **`~421×` más rápido** (**`-99.8%`**, `6.0×` vs `128 B`) |

---

## 5. Análisis Teórico (Entregable 3)

### 5.1. ¿Qué es un inodo y qué información almacena?

Un **inodo** (*index node*) es la estructura de metadatos que representa de forma única a un archivo, directorio o dispositivo dentro del sistema de archivos de xv6, separando sus atributos y ubicación física de su nombre legible. En xv6 existen dos representaciones complementarias:

1. **En disco (`struct dinode` en [`kernel/fs.h`](../../kernel/fs.h#L32-L39)):**
   - `type` (`short`): tipo de archivo (`T_DIR = 1`, `T_FILE = 2`, `T_DEVICE = 3`, o `0` si el inodo está libre).
   - `major`, `minor` (`short`): identificadores de controlador para dispositivos (`T_DEVICE`).
   - `nlink` (`short`): contador de enlaces físicos (entradas de directorio) que apuntan a este inodo.
   - `size` (`uint`): tamaño del archivo en bytes.
   - `addrs[NDIRECT + 1]` (`uint[13]`): arreglo con **`12` direcciones de bloques directos** (`NDIRECT = 12`) más **1 bloque indirecto simple** (`NINDIRECT = BSIZE / sizeof(uint) = 256` entradas), permitiendo archivos de hasta `MAXFILE = 268` bloques (`268 KiB` con `BSIZE = 1024`).
2. **En memoria (`struct inode` en [`kernel/file.h`](../../kernel/file.h#L17-L30)):**
   - Replica los campos de `struct dinode` cuando el inodo está activo en la tabla en memoria (`NINODE = 50`), añadiendo `dev` (dispositivo), `inum` (número de inodo), `ref` (referencias activas en memoria desde descriptores o directorios de trabajo), `lock` (`struct sleeplock` para exclusión mutua) y `valid` (indica si ya se leyó desde disco).

> **Observación clave:** el **nombre del archivo NO se almacena en el inodo**, sino en las entradas de directorio (`struct dirent` en [`kernel/fs.h`](../../kernel/fs.h#L58-L61), compuestas por `ushort inum` y `char name[DIRSIZ]` con `DIRSIZ = 14`).

### 5.2. Relación entre un archivo, sus enlaces físicos y sus bloques de almacenamiento

La arquitectura del sistema de archivos en xv6 separa claramente tres niveles:

```text
Directorio (struct dirent)          Inodo (struct dinode)              Bloques de datos (BSIZE = 1024 B)
┌─────────────────────────┐         ┌───────────────────────────┐      ┌──────────────────────────────┐
│ "datos.txt"  -> inum=25 ├────────▶│ ino = 25                  │─────▶│ Bloque físico (addrs[0])     │
└─────────────────────────┘         │ type = T_FILE             │      └──────────────────────────────┘
┌─────────────────────────┐         │ nlink = 2                 │
│ "copia.txt"  -> inum=25 ├────────▶│ size = 29 bytes           │
└─────────────────────────┘         └───────────────────────────┘
```

- **Archivo vs. enlaces físicos:** un enlace físico (*hard link*, creado con `ln datos.txt copia.txt`) no duplica el inodo ni los bloques de datos; simplemente agrega una nueva entrada `struct dirent` en el directorio apuntando al **mismo número de inodo** (`25`) e incrementa `nlink`. Esto se comprobó directamente en `TSK-03.2`: tanto `fileinfo datos.txt` como `fileinfo copia.txt` reportaron `Inodo : 25`, `Tamano : 29 bytes` y `Enlaces : 2`.
- **Ciclo de vida al eliminar:** al ejecutar `rm copia.txt`, `unlink` borra la entrada del directorio y decrementa `nlink` (`2 → 1`). Los bloques de datos e inodo **solo se liberan cuando `nlink == 0` y `ref == 0`** (ningún directorio lo referencia y ningún proceso lo mantiene abierto).
- **Bloques de almacenamiento:** aunque el archivo creció de `19` a `29 bytes`, el sistema de archivos asigna espacio en unidades discretas de **`BSIZE = 1024 bytes`**. Por ello `fileinfo` estima `ceil(size / BSIZE)`: cualquier archivo de `1` a `1024` bytes ocupa `1` bloque completo (fragmentación interna), mientras que `0` bytes ocupa `0` bloques y `1025` bytes ya requiere `2` bloques.

### 5.3. Comparación de los resultados obtenidos con búferes de `1 B`, `128 B` y `1024 B`

1. **Sobrecarga de cambios de contexto / llamadas al sistema (`ecall`):**
   - Transferir `1024` bytes con búfer de `1 B` exige **`1024` transiciones usuario ↔ núcleo**, frente a **`8`** con `128 B` (`128×` menos) y **`1`** con `1024 B` (`1024×` menos).
2. **Impacto del registro de escritura (*Write-Ahead Logging*) en `write()`:**
   - En [`kernel/file.c`](../../kernel/file.c#L161-L166), cada invocación a `filewrite()` sobre `FD_INODE` ejecuta `begin_op()` … `writei()` … `end_op()`. Como `iotest` es el único proceso escribiendo, `log.outstanding` llega a `0` al final de **cada `write()`**, disparando `commit()` en [`kernel/log.c`](../../kernel/log.c#L203-L212) (`write_log()`, `write_head()`, `install_trans()`, `write_head()`).
   - Esto multiplica la diferencia en escritura: `1024` llamadas de `1 B` generaron **`1024` transacciones síncronas a disco** (`140.33` ticks en promedio), mientras que `128 B` redujo a `8` transacciones (`2.00` ticks, `-98.6%`) y `1024 B` a **una sola transacción alineada al bloque** (`0.33` ticks, `-99.8%`).
3. **Comportamiento asimétrico en lectura (`READ_TICKS` = `0`–`1`):**
   - Al leer inmediatamente después de escribir el mismo archivo, el bloque recién modificado ya permanece en la caché de bloques (`bcache`) en RAM, por lo que `bread()` devuelve un **acierto en caché (`b->valid == 1`)** sin acceder al disco VirtIO. Por ello las lecturas de `128 B` (`8` syscalls) y `1024 B` (`1` syscall) completan en `< 1` tick (`0.00` promedio), y con `1 B` (`1024` syscalls) apenas alcanzan `0.67` ticks por el puro costo de las `1024` llamadas al sistema y copias `copyout()`.

### 5.4. Diferencia entre el búfer de un programa de usuario y la caché de bloques del SO

| Aspecto | Búfer de usuario (`wbuf` / `rbuf` en `user/iotest.c`) | Caché de bloques del SO (`bcache` en [`kernel/bio.c`](../../kernel/bio.c)) |
|---|---|---|
| **Ubicación y espacio** | Memoria virtual privada del proceso (en `.bss` o *heap* de usuario). | Memoria física fija del núcleo (`struct buf buf[NBUF]`, con `NBUF = 30` en [`kernel/param.h`](../../kernel/param.h#L11)). |
| **Propósito** | Agrupar bytes en espacio de usuario para **reducir el número de syscalls** `read()`/`write()`. | Almacenar bloques de disco (`1024 B`) en RAM para **reducir accesos lentos al disco físico** y sincronizar procesos concurrentes. |
| **Visibilidad y compartición** | Privado a un único proceso; desaparece al terminar el proceso. | Global y compartido por **todos los procesos** del sistema operativo. |
| **Tamaño y unidad** | Arbitrario según el programador (`1 B`, `128 B`, `1024 B`, `4096 B`, etc.). | Fijo al tamaño de bloque del sistema de archivos (`uchar data[BSIZE]` = `1024` bytes en [`kernel/buf.h`](../../kernel/buf.h#L10)). |
| **Sincronización** | Sin sincronización de kernel; se transfiere vía `copyin`/`copyout`. | Protegido por `bcache.lock` (`spinlock`) para la lista y `b->lock` (`sleeplock`) por cada búfer individual. |

### 5.5. Política de reutilización de búferes de xv6 (`bcache` / LRU) y mecanismos de `virtio_disk.c`

Al inspeccionar [`kernel/bio.c`](../../kernel/bio.c) y [`kernel/virtio_disk.c`](../../kernel/virtio_disk.c), se identifican los mecanismos que reducen las operaciones físicas de disco:

1. **Estructura de `bcache` (`kernel/bio.c`):**
   - `bcache` mantiene un arreglo estático de `NBUF = 30` búferes (`struct buf` en `kernel/buf.h`) enlazados en una **lista doblemente enlazada circular** con nodo centinela `bcache.head` (`binit()`, líneas `43–51`).
   - El orden de la lista codifica la recencia de uso: **`bcache.head.next`** apunta al bloque usado **más recientemente (MRU)** y **`bcache.head.prev`** apunta al bloque usado **menos recientemente (LRU)**.
2. **Búsqueda y reemplazo LRU en `bget()` (`kernel/bio.c`, líneas `58–88`):**
   - **Acierto en caché (*Cache Hit*):** recorre desde `bcache.head.next` hacia adelante buscando `(b->dev == dev && b->blockno == blockno)`. Si lo encuentra, incrementa `b->refcnt++`, libera `bcache.lock`, adquiere `b->lock` (`acquiresleep`) y lo retorna sin tocar el disco si `b->valid == 1` en `bread()`.
   - **Fallo de caché (*Cache Miss*) y reemplazo LRU:** si no está en caché, recorre la lista **en sentido inverso desde `bcache.head.prev` (extremo LRU)** buscando el primer búfer libre (`b->refcnt == 0`). Reasigna `dev` y `blockno`, marca `b->valid = 0` para forzar su lectura desde disco en `bread()`, fija `refcnt = 1` y toma `b->lock`. *(Nota: los bloques modificados dentro de una transacción activa del log quedan fijados temporalmente con `bpin()`/`bunpin()` aumentando `refcnt` para impedir que sean desalojados antes del commit).*
3. **Actualización de recencia en `brelse()` (`kernel/bio.c`, líneas `117–137`):**
   - Cuando un proceso termina de usar el bloque y llama a `brelse(b)`, libera `b->lock` y decrementa `b->refcnt--`. Cuando `b->refcnt == 0`, **desenlaza el nodo de su posición actual y lo inserta al frente (`bcache.head.next`, posición MRU)**.
   - **Relación con la teoría:** esto implementa exactamente la política **LRU (*Least Recently Used*)**, explotando el **principio de localidad temporal** (bloques críticos como el superbloque, mapa de bits de bloques libres, bloques de inodos y directorios frecuentemente consultados permanecen cerca de `head.next`, mientras que bloques antiguos sin uso migran hacia `head.prev` para ser reciclados primero).
4. **Mecanismo de E/S en `kernel/virtio_disk.c` (`virtio_disk_rw()` / `virtio_disk_intr()`):**
   - Solo se invoca desde `bread()` cuando `b->valid == 0` (evitando lecturas redundantes) o desde `bwrite()` al confirmar transacciones del log.
   - Arma una cadena de **3 descriptores VirtIO** (`alloc3_desc()`): cabecera de operación (`VIRTIO_BLK_T_IN` o `VIRTIO_BLK_T_OUT` y sector `b->blockno * (BSIZE / 512)`), puntero directo al búfer `b->data` (`BSIZE` bytes) y byte de estado.
   - Notifica al dispositivo MMIO (`*R(VIRTIO_MMIO_QUEUE_NOTIFY) = 0`) y suspende al proceso solicitante con `sleep()` (`while (b->disk == 1)`) liberando la CPU para otros procesos hasta que la interrupción de disco (`virtio_disk_intr()`) marca `b->disk = 0` y ejecuta `wakeup(b)`.

---

## 6. Criterios de Aceptación (`TSK-03.4`)

- [x] Al menos 3 repeticiones de `iotest` ejecutadas en condiciones equivalentes y documentadas con capturas reales (`evidencia-e3-03-iotest-3reps.png` y `evidencia-e3-04-iotest-ls.png`).
- [x] Tablas comparativas con detalle por repetición y promedios para búferes de `1 B`, `128 B` y `1024 B`.
- [x] Las 5 preguntas teóricas del Entregable 3 respondidas con rigor citando las estructuras y funciones reales del núcleo (`struct dinode`, `struct inode`, `struct dirent`, `struct buf`, `bcache`, `bget`, `bread`, `brelse`, `virtio_disk_rw`, `filewrite`, `commit`).
