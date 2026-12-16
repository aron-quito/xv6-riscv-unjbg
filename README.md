# xv6-riscv UNJBG — Evaluación de Producto U02 (Sistemas Operativos)

Extensiones en núcleo (`kernel/`) y espacio de usuario (`user/`) sobre **xv6-riscv (MIT)** desarrolladas para la **Unidad 02 — Evaluación de Producto** de la asignatura **Sistemas Operativos** (Ciclo VI, Semestre 2026-II).

- **Universidad:** Universidad Nacional Jorge Basadre Grohmann (UNJBG) — Facultad de Ingeniería
- **Escuela Profesional:** Ingeniería en Informática y Sistemas
- **Repositorio GitHub (público):** `https://github.com/aron-quito/xv6-riscv-unjbg`
- **Rama principal:** `main`
- **Commit base oficial de `mit-pdos/xv6-riscv`:** `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`

> **Nota de integridad:** El archivo `README` original (sin extensión) y `LICENSE` del MIT se conservan intactos, tanto por atribución de autoría como porque `Makefile` incluye `README` dentro de `fs.img` (`cat README`).

---

## Integrantes del Equipo

| Rol | Integrante | GitHub | Responsabilidad Principal |
|---|---|---|---|
| Integrante 1 | Aron Rene Cachicatari Quito | [@aron-quito](https://github.com/aron-quito) | Gestión de memoria (`meminfo`, `memtest`), apoyo en `psinfo` y auditoría de seguridad (`sectest`) |
| Integrante 2 | Luis Fernando Condori Caljaro | [@lfcondoric](https://github.com/lfcondoric) | Planificación de procesos (`psinfo`, `cpuwork`), Evidencia 0 y extensión opcional (`syscount`) |
| Integrante 3 | Johan Anibal Mamani Catacora | [@jsondev999](https://github.com/jsondev999) | Archivos y E/S (`fileinfo`, `iotest`), análisis de `bio.c` y sistemas distribuidos |

---

## Descripción y Alcance del Proyecto

El proyecto analiza y extiende `xv6-riscv` sin afectar los comandos ni servicios originales del sistema operativo, implementando herramientas de inspección, experimentación y validación de seguridad en 4 entregables obligatorios, más una extensión opcional post-compuerta:

| Entregable | Milestone | Comandos / Artefactos |
|---|---|---|
| **Fase Previa** | `M0` | Verificación de toolchain + `QEMU >= 7.2`, Evidencia 0, convenciones, CI y contrato ABI (`SYS_meminfo`, `SYS_psinfo`) |
| **E1 — Memoria** | `M1` | `kfreecount()`, syscall `sys_meminfo`, `meminfo`, `memtest` + tabla comparativa y análisis teórico |
| **E2 — Procesos y Planificación** | `M2` | Contador de despachos en `struct proc` / `scheduler()`, syscall `sys_psinfo`, `psinfo`, `cpuwork` (`CPUS=1` vs `CPUS=3`) + análisis |
| **E3 — Archivos y E/S** | `M3` | `fileinfo` (`open`/`fstat`/`close`), 6 pruebas (`ln`/`rm`/inexistente), `iotest` (búferes `1 B`, `128 B`, `1024 B`) + análisis de `bio.c` |
| **E4 — Seguridad y Distribuidos** | `M4` | Validación defensiva (`argaddr`/`copyout`/`spinlock`), pruebas negativas `sectest` (0 `panic`), comparativa `xv6` vs `Linux` + Gate `usertests`/`crash` |
| **Cierre** | `M5` | Auditoría final del repositorio GitHub/`README.md`, Informe técnico PDF (11 secciones) y sustentación oral (`<= 10` slides, 15 min) |
| **Extensión Opcional** | `M6` | Contador global de llamadas al sistema: syscall `sys_syscount` (`SYS_syscount = 25`) y comando `syscount` (`-a`, `-t`) |

---

## Requisitos de Software

Entorno recomendado: **Ubuntu 24.04 LTS** (nativo, VM o WSL 2) o Linux compatible con:

- `gcc-riscv64-linux-gnu` y `binutils-riscv64-linux-gnu` (compilador cruzado RISC-V)
- `qemu-system-riscv64` **versión >= 7.2** (verificado automáticamente por `make check-qemu-version`)
- `build-essential` (`make`), `gdb-multiarch`, `git`, `bc`, `python3` y `clang-format`

### Instalación rápida (Ubuntu 24.04 / Debian reciente)

```bash
sudo apt update
sudo apt install -y git build-essential gdb-multiarch \
  qemu-system-misc gcc-riscv64-linux-gnu \
  binutils-riscv64-linux-gnu bc python3 clang-format
```

Verificar versiones:

```bash
git --version
riscv64-linux-gnu-gcc --version
qemu-system-riscv64 --version
```

*(Nota para Debian 11 ARM64 en UTM: dado que el paquete de sistema trae QEMU 5.2, puede utilizarse `xPack QEMU RISC-V >= 9.2` en `~/.local/bin/qemu-system-riscv64` sin modificar el `Makefile`).*

---

## Compilación, Ejecución y Pruebas

### Compilar y arrancar xv6

```bash
# Compilar núcleo y sistema de archivos
make clean && make kernel/kernel fs.img

# Ejecutar xv6 en QEMU (por defecto CPUS=3)
make qemu

# Ejecutar con 1 o 3 procesadores virtuales (experimentos E1 y E2)
make qemu CPUS=1
make qemu CPUS=3
```

Para salir de QEMU: presionar **`Ctrl + A`** y luego **`X`**.

### Verificación base dentro de xv6 (`CU-01`)

```sh
ls
echo Hola XV6
cat README
mkdir pruebas
ls
```

### Pruebas automáticas (Local y CI)

```bash
# 1. Formato de código C (.clang-format)
make fmt && git diff --exit-code

# 2. Suite integrada U02 (base + comandos implementados en CPUS=1 y CPUS=3)
python3 scripts/test-u02.py --cpus 1,3

# 3. Suite de regresión oficial del MIT
./test-xv6.py -q usertests   # modo rápido
./test-xv6.py usertests      # suite completa
./test-xv6.py crash          # recuperación del log de archivos
```

---

## Comandos Implementados y Ejemplos de Uso

Todos los comandos siguientes están integrados en `main` (`UPROGS` del `Makefile`) y verificados en `CPUS=1` y `CPUS=3`:

### 1. Inspección y prueba de memoria (`M1`)
```sh
$ meminfo
INFORMACION DE MEMORIA
Tamano de pagina     : 4096 bytes
Marcos libres        : 32535
Memoria fisica libre : 130140 KiB
Memoria del proceso  : 16384 bytes

$ memtest        # 16 paginas (64 KiB) por defecto
$ memtest 32     # 32 paginas (128 KiB)
$ memtest 512    # 512 paginas (2 MiB, cruce de tabla L0 Sv39)
```

### 2. Inspección y planificación de procesos (`M2`)
```sh
$ psinfo
PID  NOMBRE      ESTADO    DESPACHOS
1    init        SLEEPING  4
2    sh          SLEEPING  12
3    psinfo      RUNNING   1

$ cpuwork
```

### 3. Gestión de archivos y experimentación de E/S (`M3`)
```sh
$ echo Sistemas Operativos > datos.txt
$ fileinfo datos.txt
$ ln datos.txt copia.txt
$ fileinfo copia.txt
$ rm copia.txt
$ fileinfo datos.txt

$ iotest
```

### 4. Validación de seguridad de llamadas al sistema (`M4`)
```sh
$ sectest
```

### 5. Extensión opcional: contador de llamadas al sistema (`M6` / `TSK-06.1`)
*(Implementada tras cerrar al 100 % los entregables obligatorios y el Gate `M4`.)*
```sh
$ syscount      # syscalls con invocaciones > 0
$ syscount -a   # todas las syscalls registradas (1..25)
$ syscount -t   # autoprueba de seguridad y consistencia monotónica
```

---

## Documentación y Planificación del Proyecto

- [Desglose de Requisitos U02](docs/REQUISITOS_U02.md)
- [Convenciones de Git, Commits, Ramas y Pull Requests](docs/CONVENCIONES_GIT_PR.md)
- [Casos de Uso (`CU-01`–`CU-14`)](docs/planning/CASOS_DE_USO.md)
- [Backlog de Issues Detalladas (`TSK-00.1`–`TSK-06.1`)](docs/planning/ISSUES.md)
- [Milestones (`M0`–`M6`)](docs/planning/MILESTONES.md)
- [Análisis Global, Paralelización y Ruta Crítica (CPM)](docs/planning/RUTA_CRITICA.md)
- [Paquete de Carga a Linear (`Sysell`)](docs/linear/README.md)
- [Evidencia 0 — Validación de Entorno y Arranque Base (`TSK-00.1`)](docs/evidencias/evidencia-0-entorno-base.md)
- [Análisis y Evidencias E1 — Gestión e Inspección de Memoria (`TSK-01.5`)](docs/analisis/E1_MEMORIA.md)
- [Análisis y Evidencias E2 — Procesos y Planificación (`TSK-02.5`)](docs/analisis/E2_PROCESOS.md)
- [Evidencia E3 — Pruebas Funcionales de `fileinfo` (`TSK-03.2`)](docs/evidencias/evidencia-e3-fileinfo.md)
- [Análisis y Evidencias E3 — Archivos y E/S (`TSK-03.4`)](docs/analisis/E3_ARCHIVOS_IO.md)
- [Evidencia E4A — Auditoría de Seguridad y Suite `sectest` (`TSK-04.1`)](docs/evidencias/evidencia-e4-sectest.md)
- [Análisis E4B — Seguridad y Sistemas Distribuidos: `xv6` vs `Linux` (`TSK-04.2`)](docs/analisis/E4_SEGURIDAD_DISTRIBUIDOS.md)
- [Evidencia Gate M4 — Compuerta de Integración Final y No Regresión (`TSK-04.3`)](docs/evidencias/evidencia-gate-m4-integracion.md)
- [Auditoría Final del Repositorio GitHub y `README.md` (`TSK-05.1`)](docs/evidencias/evidencia-m5-auditoria-repositorio.md)
- [Informe Técnico U02 — PDF Compilado (11 secciones, `TSK-05.2`)](docs/informe/informe_u02_xv6.pdf) ([fuente LaTeX](docs/informe/informe_u02_xv6.tex))
- [Extensión Opcional M6 — Contador Global de Syscalls `syscount` (`TSK-06.1`)](docs/evidencias/evidencia-m6-syscount.md)

---

## Flujo de Contribución del Equipo

1. Actualizar `main`: `git checkout main && git pull origin main`
2. Crear rama desde `main`: `git checkout -b <tipo>/<issue>-<descripcion>`
3. Realizar commits atómicos siguiendo *Conventional Commits* (`feat`, `fix`, `test`, `docs`, `ci`, etc.).
4. Abrir Pull Request hacia `main` y verificar que el workflow **`.github/workflows/ci-u02.yml`** pase en verde y cuente con revisión de un compañero.

---

## Licencia y Atribución

Este proyecto se basa en **xv6-riscv** desarrollado por el **Massachusetts Institute of Technology (MIT)** (`https://github.com/mit-pdos/xv6-riscv`, commit base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`). Se conservan íntegramente la licencia MIT ([LICENSE](LICENSE)) y los créditos originales ([README](README)).
