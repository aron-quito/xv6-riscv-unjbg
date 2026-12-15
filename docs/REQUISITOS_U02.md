# Desglose de Requisitos — Evaluación de Producto U02 (`xv6-riscv`)

- **Institución:** Universidad Nacional Jorge Basadre Grohmann (UNJBG) — Facultad de Ingeniería, E.P. de Ingeniería en Informática y Sistemas
- **Asignatura:** Sistemas Operativos — Ciclo VI — Semestre 2026-II
- **Documento fuente:** `docs/26-II SO Evaluación de producto U02 .pdf`
- **Repositorio de trabajo:** `https://github.com/aron-quito/xv6-riscv-unjbg.git`
- **Rama base:** `main` (renombrada desde `riscv` original de MIT)
- **Commit base oficial de xv6 (`git rev-parse HEAD`):** `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`

---

## 1. Propósito y Alcance del Proyecto

Analizar, modificar y extender el núcleo y espacio de usuario de **xv6-riscv** (sistema operativo educativo del MIT inspirado en UNIX v6, escrito en C para arquitectura RISC-V), sin desarrollar un SO desde cero, aplicando los fundamentos de:

1. Gestión de memoria (paginación, memoria virtual y asignación física).
2. Planificación de procesos (uniprocesador y multiprocesador).
3. Gestión de archivos y entrada/salida (inodos, enlaces físicos, caché de bloques).
4. Seguridad, protección (frontera usuario/núcleo) y análisis comparativo hacia sistemas distribuidos.
5. Trabajo colaborativo con control de versiones (Git/GitHub) y documentación técnica.

> **Restricción crítica de integridad:** Ninguna funcionalidad implementada debe romper o afectar el funcionamiento normal de los comandos ni servicios originales de xv6 (incluyendo `usertests` y `crash`).

---

## 2. Fase Previa (Antes de las Implementaciones)

Todo lo que debe estar preparado, verificado y evidenciado **antes** de comenzar a programar los entregables:

### 2.1. Entorno de Desarrollo y Requerimientos de Software

| Requisito según enunciado | Estado actual en esta VM (Debian 11 ARM64) | Acción requerida |
|---|---|---|
| SO recomendado: Ubuntu 24.04 LTS (nativo, VM o WSL 2) | Debian 11 (`bullseye`, `aarch64`) en UTM | Funcional para desarrollo, salvo versión de QEMU (ver fila siguiente) |
| Compilador cruzado GCC para RISC-V (`gcc-riscv64-linux-gnu` + `binutils-riscv64-linux-gnu`) | Instalado: `riscv64-linux-gnu-gcc 10.2.1` | Verificar compilación limpia (`make kernel/kernel fs.img`) |
| **Emulador QEMU >= 7.2** (`qemu-system-riscv64`) | **Resuelto:** instalado `xPack QEMU 9.2.4` en `~/.local/bin/qemu-system-riscv64` (`make check-qemu-version` pasa) | Listo (`make qemu` y smoke test verificados) |
| Git | Instalado: `git 2.30.2` | Configurar `user.name` y `user.email` por integrante |
| GDB para depuración (`gdb-multiarch`) | Instalado: `GNU gdb 10.1` | Listo |
| `bc` y `build-essential` (`make`) | Instalados (`/usr/bin/bc`, `/usr/bin/make`) | Listo |
| Editor de código (ej. VS Code) | A elección de cada integrante | Alinear con `.editorconfig` y `.clang-format` del repo |

### 2.2. Clonación, Registro de Commit Base y Configuración del Repositorio

1. Clonar/sincronizar el repositorio basado en `mit-pdos/xv6-riscv`.
2. Identificar y registrar obligatoriamente en el **informe técnico** y en el **`README.md`** el commit base de xv6:
   - `git rev-parse HEAD` → `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`
3. Asegurar que el repositorio en GitHub:
   - Sea **accesible para el docente**.
   - Conserve el archivo `LICENSE` y los avisos de autoría originales del MIT.
   - Tenga el flujo de ramas y convenciones definidas (ver `docs/CONVENCIONES_GIT_PR.md`) para que el historial refleje la participación real de los 3 integrantes, integrando todo hacia `main`.

### 2.3. Compilación Inicial, Ejecución Base y Evidencia 0

1. Compilar xv6 sin errores: `make`
2. Arrancar xv6 en QEMU: `make qemu` *(para salir: `Ctrl + A`, luego `X`)*
3. Ejecutar los comandos de verificación inicial dentro del shell `$` de xv6:
   ```sh
   ls
   echo Hola XV6
   cat README
   mkdir pruebas
   ls
   ```
4. **Evidencia obligatoria (Pre-implementación):** Captura de pantalla mostrando xv6 en ejecución y el resultado de los comandos anteriores.

---

## 3. Desglose de Implementaciones Obligatorias (Entregables 1 al 4)

### Entregable 1: Inspección de la Memoria

#### Implementación requerida
1. **Nueva llamada al sistema** (al menos una) para consultar al núcleo información sobre la memoria física y del proceso actual.
2. **Comando de usuario `meminfo`** que muestre dinámicamente (sin valores hardcodeados, salvo constantes de arquitectura de xv6 como `PGSIZE`):
   - Tamaño de página / marco de página (en bytes).
   - Número de marcos de página disponibles en la lista de memoria física libre (`kmem.freelist`).
   - Cantidad de memoria física libre (en bytes o KiB).
   - Tamaño del espacio de memoria virtual registrado para el proceso actual (`p->sz`).
   - **Formato referencial de salida:**
     ```text
     INFORMACION DE MEMORIA
     Tamano de pagina     : 4096 bytes
     Marcos libres        : 30000
     Memoria fisica libre : 120000 KiB
     Memoria del proceso  : 20480 bytes
     ```
3. **Programa de prueba `memtest`** que ejecute la secuencia completa:
   1. Consultar estado inicial de memoria.
   2. Solicitar memoria con `sbrk()` o `malloc()`.
   3. Escribir datos en diferentes páginas de la memoria solicitada.
   4. Consultar nuevamente el estado de memoria mediante la syscall implementada.
   5. Liberar memoria o finalizar el proceso y comprobar posteriormente la recuperación de recursos.

#### Archivos sugeridos (y de enlace)
- **Núcleo:** `kernel/kalloc.c`, `kernel/vm.c`, `kernel/proc.h`, `kernel/riscv.h`, `kernel/sysproc.c`, `kernel/syscall.c` *(más `kernel/syscall.h` y `kernel/defs.h`)*.
- **Usuario y build:** `user/meminfo.c`, `user/memtest.c`, `user/user.h`, `user/usys.pl`, `Makefile` (`UPROGS`).

#### Análisis teórico y evidencias obligatorias
- Explicar la diferencia entre **página** y **marco de página**.
- Explicar cómo xv6 administra la memoria física disponible (`kalloc`/`kfree` y lista enlazada libre).
- Determinar por qué el tamaño de memoria virtual de un proceso no necesariamente coincide con la memoria física asignada.
- Explicar si xv6 implementa intercambio de páginas (*swapping*) con almacenamiento secundario y en qué se diferencia de otros SO.
- **Evidencia:** Capturas de pantalla de `meminfo` y `memtest` + **tabla comparativa** antes/después de reservar, escribir y liberar memoria.

---

### Entregable 2: Inspección y Planificación de Procesos

#### Implementación requerida
1. **Instrumentación del Bloque de Control de Proceso (BCP) y planificador:**
   - Agregar un contador de despachos en `struct proc`.
   - Inicializar correctamente el contador al crear/asignar un proceso (`allocproc()`).
   - Incrementar el contador cada vez que `scheduler()` seleccione ese proceso para ejecutarse.
2. **Nueva llamada al sistema** para exponer la tabla/estadísticas de procesos desde el núcleo hacia espacio de usuario de forma segura.
3. **Comando de usuario `psinfo`** (o equivalente) que muestre para cada proceso activo:
   - Identificador del proceso (`PID`).
   - Nombre del proceso (`NOMBRE`).
   - Estado del proceso (`ESTADO`: `RUNNABLE`, `RUNNING`, `SLEEPING`, etc.).
   - Número de veces seleccionado por el planificador (`DESPACHOS`).
   - **Formato referencial de salida:**
     ```text
     PID  NOMBRE    ESTADO    DESPACHOS
     1    init      SLEEPING  12
     2    sh        SLEEPING  28
     3    cpuwork   RUNNABLE  35
     4    cpuwork   RUNNING   32
     5    psinfo    RUNNING   1
     ```
4. **Programa de prueba `cpuwork`** (o equivalente):
   - Crear mediante `fork()` **al menos 3 procesos hijos** con cargas intensivas y comparables de CPU.
   - Obtener estadísticas mediante `psinfo` o la syscall correspondiente **antes de que finalicen**.
   - Medir tiempos de ejecución en ticks mediante `uptime()`.

#### Experimentación obligatoria
- Ejecutar las pruebas en dos configuraciones desde el host (no desde xv6):
  - Un procesador virtual: `make qemu CPUS=1`
  - Tres procesadores virtuales: `make qemu CPUS=3`
- Registrar tiempos en ticks (`uptime()`) y despachos observados.
- **Repetir cada prueba al menos 3 veces.**

#### Archivos sugeridos (y de enlace)
- **Núcleo:** `kernel/proc.c`, `kernel/proc.h`, `kernel/trap.c`, `kernel/sysproc.c` *(más `kernel/syscall.c`, `kernel/syscall.h`, `kernel/defs.h`)*.
- **Usuario y build:** `user/psinfo.c`, `user/cpuwork.c`, `user/user.h`, `user/usys.pl`, `Makefile` (`UPROGS`).

#### Análisis teórico y evidencias obligatorias
- Identificar el algoritmo/política de planificación de xv6 y su relación con **Round Robin**.
- Explicar la diferencia entre los estados `RUNNABLE`, `RUNNING` y `SLEEPING`.
- Comparar resultados entre `CPUS=1` y `CPUS=3`.
- Explicar la diferencia entre el planificador de xv6 y los algoritmos de planificación en **tiempo real**.
- **Evidencia:** Capturas de pantalla de los procesos en ejecución y **tabla comparativa** de ambas configuraciones (3 repeticiones mínimo cada una).

---

### Entregable 3: Gestión de Archivos y Entrada/Salida

#### Implementación requerida
1. **Comando de usuario `fileinfo <ruta>`** (utilizando syscalls existentes: `open()`, `fstat()`, `close()`):
   - Mostrar:
     - Nombre o ruta del archivo.
     - Tipo de archivo (`Archivo regular`, `Directorio`, `Dispositivo`).
     - Número de inodo.
     - Tamaño del archivo en bytes.
     - Número de enlaces físicos (`nlink`).
     - Tamaño de bloque del sistema de archivos (`BSIZE = 1024 bytes`).
     - Número estimado de bloques de datos, calculado **redondeando hacia arriba** `ceil(tamaño / tamaño_bloque)` (ej. `(size + BSIZE - 1) / BSIZE`, y `0` si `size == 0`).
   - Manejar adecuadamente el error cuando el archivo no existe o faltan argumentos.
   - **Formato referencial de salida:**
     ```text
     Archivo          : datos.txt
     Tipo             : Archivo regular
     Inodo            : 25
     Tamano           : 1500 bytes
     Enlaces          : 1
     Tamano de bloque : 1024 bytes
     Bloques de datos : 2 (estimado)
     ```
2. **Programa de experimentación `iotest`**:
   - Escribir y leer exactamente la misma cantidad de datos (ej. **64 KiB**, o más si la resolución del reloj en ticks no permite apreciar diferencias) usando **tres tamaños de búfer**:
     - `1 byte`
     - `128 bytes`
     - `1024 bytes`
   - Registrar en cada ejecución:
     - Número de llamadas a `read()` y `write()` realizadas.
     - Tiempo de escritura y tiempo de lectura en ticks (`uptime()`).
     - Tamaño de búfer utilizado.
   - **Repetir cada prueba al menos 3 veces** en condiciones equivalentes.

#### Pruebas funcionales obligatorias para `fileinfo`
1. Crear un archivo (`echo Sistemas Operativos > datos.txt`) y consultar `fileinfo datos.txt`.
2. Agregar contenido (`echo Unidad II >> datos.txt`) y verificar variación de tamaño.
3. Crear un enlace físico (`ln datos.txt copia.txt`).
4. Consultar `fileinfo datos.txt` y `fileinfo copia.txt` (verificar mismo inodo y `Enlaces : 2`).
5. Eliminar uno de los enlaces (`rm copia.txt`) y volver a consultar `fileinfo datos.txt` (`Enlaces : 1`).
6. Consultar un archivo inexistente y comprobar manejo de error sin caída.

#### Revisión de código fuente y archivos sugeridos
- Revisar `kernel/bio.c` (caché de bloques) y `kernel/virtio_disk.c` para identificar los mecanismos que reducen accesos a disco y la política de reutilización de búferes.
- **Archivos sugeridos:** `user/ls.c`, `kernel/stat.h`, `kernel/fs.h`, `kernel/fs.c`, `kernel/file.c`, `kernel/bio.c`, `kernel/virtio_disk.c`.
- **Archivos nuevos/modificados:** `user/fileinfo.c`, `user/iotest.c`, `Makefile` (`UPROGS`).

#### Análisis teórico y evidencias obligatorias
- Explicar qué es un **inodo** y qué información almacena.
- Explicar la relación entre un archivo, sus **enlaces físicos** y sus **bloques de almacenamiento**.
- Comparar los resultados obtenidos con búferes de 1 B, 128 B y 1024 B.
- Explicar la diferencia entre el **búfer de un programa de usuario** y la **caché de bloques del SO**.
- Identificar la **política de reutilización de búferes** de xv6 (`bcache` / LRU) y relacionarla con la teoría vista en clase.
- **Evidencia:** Capturas de pantalla de las operaciones realizadas y **tabla comparativa** de resultados de E/S.

---

### Entregable 4: Seguridad, Protección y Sistemas Distribuidos

#### Parte A: Seguridad y Protección (Transversal a todas las syscalls nuevas)
1. **Requisitos en todas las syscalls implementadas** (Entregables 1 y 2, y cualquier extensión):
   - Validar todos los parámetros recibidos desde espacio de usuario (`argaddr`, `argint`, límites, tamaños mínimos/máximos).
   - Usar exclusivamente los mecanismos provistos por xv6 (`copyout`, `copyin`, etc.) para transferir datos entre núcleo y usuario.
   - **Prohibido** desreferenciar directamente direcciones de memoria de usuario desde el núcleo.
   - Proteger estructuras compartidas con mecanismos de exclusión mutua (`spinlock`: `kmem.lock`, `p->lock`, etc.), liberando los locks en todos los caminos (incluido manejo de error).
   - Garantizar que entradas inválidas devuelvan error (`-1`) y **nunca provoquen `panic`** ni cuelguen el sistema operativo.
2. **Pruebas de validación negativas obligatorias** (programa dedicado o suite de pruebas, ej. `sectest`):
   - Parámetros incorrectos (ej. conteos negativos o nulos).
   - Direcciones inválidas (ej. `0x0`, direcciones fuera del espacio de usuario o direcciones de kernel).
   - Tamaños de búfer insuficientes (según aplique a la firma de cada syscall).

#### Parte B: Sistemas Distribuidos (Solo análisis — NO implementar red)
1. Realizar un **análisis comparativo entre xv6 y Linux** en 5 dimensiones:
   - Comunicación entre procesos (IPC).
   - Comunicación mediante redes.
   - Procesamiento distribuido.
   - Control de acceso y protección de recursos.
   - Mecanismos de seguridad.
2. Identificar qué funcionalidades adicionales necesitaría xv6 para actuar como componente de un sistema distribuido.
3. **Evidencia:** Capturas de pantalla de las pruebas de validación negativa + **cuadro comparativo xv6 vs Linux**.

---

## 4. Extensiones Opcionales (Solo si los 4 Entregables Obligatorios Están Completos)

> No sustituyen ninguno de los entregables obligatorios. Se puede elegir una alternativa si el equipo culmina satisfactoriamente lo obligatorio:

1. **`syscount`:** Contabilizar invocaciones de cada llamada al sistema y mostrar estadísticas.
2. **`trace`:** Registrar selectivamente las llamadas al sistema ejecutadas por un proceso.
3. **`iostat`:** Mostrar estadísticas de solicitudes de lectura de bloques y accesos al dispositivo de almacenamiento.
4. **`vmmap`:** Visualizar información básica sobre las páginas virtuales del proceso actual.
5. **Modificación del planificador:** Implementar una política alternativa de planificación y compararla contra la original.

---

## 5. Entregables de Presentación y Cierre del Proyecto

### 5.1. Informe Técnico (PDF)
Debe incluir exactamente estas **11 secciones** (con evidencias numeradas, descritas y vinculadas a su entregable):
1. Portada.
2. Introducción.
3. Objetivos.
4. Descripción del entorno de desarrollo.
5. Descripción de las funcionalidades implementadas.
6. Fragmentos relevantes del código fuente y su explicación.
7. Pruebas de funcionamiento y evidencias.
8. Análisis y discusión de los resultados.
9. Conclusiones.
10. Referencias bibliográficas.
11. Enlace al repositorio GitHub.

### 5.2. Repositorio GitHub
Debe contener:
- Código fuente completo de xv6 con todas las modificaciones.
- Todos los programas de prueba (`memtest`, `cpuwork`, `iotest`, pruebas de seguridad).
- **Historial de commits que evidencie participación activa de los 3 integrantes.**
- Archivo `README.md` con:
  - Nombres de los integrantes.
  - Descripción del proyecto.
  - Requisitos de software.
  - Instrucciones de compilación y ejecución.
  - Ejemplos de uso de todos los comandos implementados.
  - Identificador del commit original de xv6 utilizado como base (`fa2ddcb7ca87a77af579380a6eafd5aff163b44f`).
- Visibilidad/acceso habilitado para el docente y conservación de `LICENSE` y avisos de autoría originales.

### 5.3. Sustentación Oral
- Duración máxima sugerida: **15 minutos**.
- Presentación: **máximo 10 diapositivas**.
- Participación obligatoria de **los 3 integrantes** con **vestimenta formal**.
- Contenido obligatorio: demostración en vivo de los comandos, explicación de las modificaciones de código, análisis de resultados y absolución de preguntas del docente.
- Respaldo permitido: **video de 3 a 5 minutos** en caso de inconvenientes técnicos durante la demo.

---

## 6. Organización Recomendada del Equipo (3 Integrantes) y Ética Académica

### Matriz de responsabilidades propuesta por el enunciado

| Actividad | Integrante 1 | Integrante 2 | Integrante 3 |
|---|---|---|---|
| Instalación y configuración de xv6 | Participa | Participa | Participa |
| Gestión de memoria (`meminfo`) | **Responsable** | Apoya | — |
| Experimentación con memoria (`memtest`) | **Responsable** | — | — |
| Planificación de procesos (`psinfo`) | Apoya | **Responsable** | — |
| Experimentación multiprocesador (`cpuwork`) | — | **Responsable** | — |
| Gestión de archivos (`fileinfo`) | — | — | **Responsable** |
| Experimentación con búferes de E/S (`iotest`) | — | — | **Responsable** |
| Seguridad y protección | Participa | Participa | Participa |
| Análisis de sistemas distribuidos | Participa | Participa | Participa |
| Integración y pruebas del sistema | Participa | Participa | Participa |
| Informe técnico y repositorio GitHub | Participa | Participa | Participa |
| Sustentación del proyecto | Participa | Participa | Participa |

### Condiciones y ética académica
- Equipo de **3 estudiantes**, con participación activa verificable en código, documentación y sustentación.
- Cada integrante debe poder explicar el funcionamiento del código implementado.
- Código organizado, documentado y comentado.
- Se permite consultar documentación/referencias externas **siempre que se citen adecuadamente**; copia no atribuida será sancionada según normativa universitaria.

---

## 7. Referencias Citadas en el Documento

- Stallings, W. (2015). *Sistemas operativos: aspectos internos y principios de diseño*. Pearson.
- Cox, R., Kaashoek, F. y Morris, R. *xv6: a simple, Unix-like teaching operating system*. MIT (`https://mit-pdos.github.io/xv6-riscv-book/`).
- MIT. Repositorio oficial de xv6 para RISC-V (`https://github.com/mit-pdos/xv6-riscv`).
- MIT 6.1810 / 6.S081: recursos de xv6, herramientas, laboratorio de llamadas al sistema (`syscall`) y laboratorio de tablas de páginas (`pgtbl`).
