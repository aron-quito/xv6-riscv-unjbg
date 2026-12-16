# Extensión Opcional `M6` — Contador Global de Syscalls `syscount` (`TSK-06.1`)

## 1. Trazabilidad

- **Tarea:** `[TSK-06.1]` *(Opcional)* Implementar extensión adicional (`syscount`)
- **Issue Linear:** `SYS-96` · **Milestone:** `M6 — Extensión Opcional (Post-Gate M4)`
- **Caso de Uso:** `CU-14` (ejecutada únicamente después de cerrar `TSK-04.3` / Gate M4 al 100%)
- **Rama Git:** `feat/24-optional-extension`
- **Responsable:** Luis Fernando Condori Caljaro (`@lfcondoric`)

> **Nota de alcance:** `syscount` es una **extensión opcional** añadida tras completar todos los entregables obligatorios (`E1`–`E4` y Gate `M4`). No modifica ni sustituye ninguna funcionalidad obligatoria ni los comandos originales de `xv6-riscv`.

---

## 2. Diseño Técnico y Seguridad

- **Contrato ABI compartido (`kernel/syscall.h`, `kernel/sysinfo.h`, `user/user.h`, `user/usys.pl`):**
  - Se reserva `#define SYS_syscount 25` inmediatamente después de `SYS_psinfo = 24`.
  - `struct syscount_info` expone `uint64 counts[NSYSCALLS]` (`NSYSCALLS = 26`) y `uint64 total`.
- **Instrumentación segura en núcleo (`kernel/syscall.c`, `kernel/main.c`, `kernel/defs.h`):**
  - Estructura `syscount_stats` protegida por un `spinlock` hoja (`syscountinit()` invocado una sola vez en `main()` en `cpuid() == 0`).
  - En `syscall()`, antes de despachar cualquier syscall válida (`0 < num < NELEM(syscalls)`), se adquiere `syscount_stats.lock`, se incrementa `counts[num]` y `total`, y se libera el lock inmediatamente antes de invocar la función de la syscall (cero riesgo de deadlock).
  - En `sys_syscount()`, se valida `addr != 0`, `addr < p->sz`, `addr + sizeof(info) <= p->sz` y ausencia de overflow `uint64`; se copia la instantánea bajo lock a un `struct syscount_info` local previamente limpiado con `memset`, y se **libera el `spinlock` antes de llamar a `copyout()`**.
- **Comando de usuario (`user/syscount.c`, registrado en `Makefile` `UPROGS`):**
  - `syscount` — muestra tabla alineada (`NUM`, `SYSCALL`, `INVOCACIONES`) de las llamadas al sistema activas (`count > 0`) y el total acumulado.
  - `syscount -a` — muestra las 25 syscalls registradas (incluyendo las que tienen `0` invocaciones).
  - `syscount -t` — ejecuta autoprueba de seguridad (puntero nulo, dirección kernel `0xffffffffffffffff`, página de texto solo lectura, búfer truncado `sbrk(0)-4` e incremento monotónico de `getpid`/`syscount`).

---

## 3. Evidencia de Ejecución y Validación (`CPUS=1` y `CPUS=3`)

### Captura real en `make qemu` (`CPUS=3`: `syscount` y `syscount -t`)

![Evidencia M6 — Extensión opcional syscount y autoprueba de seguridad](evidencia-m6-syscount.png)

### Transcripción observada

```text
$ syscount
ESTADISTICAS DE LLAMADAS AL SISTEMA (Extension Opcional M6)
NUM  SYSCALL     INVOCACIONES
1    fork        2
3    wait        2
5    read        9
7    exec        2
10   dup         2
12   sbrk        1
15   open        3
16   write       19
17   mknod       1
21   close       1
25   syscount    1
Syscalls listadas  : 11
Total invocaciones : 43

$ syscount -t
=== SYSCOUNT SELF-TEST (Seguridad y Consistencia) ===
[01] PASS - syscount(0) [puntero nulo] -> -1
[02] PASS - syscount(0xffffffffffffffff) [addr kernel] -> -1
[03] PASS - syscount(texto RO) [solo lectura] -> -1
[04] PASS - syscount(sbrk(0)-4) [bufer truncado] -> -1
[05] PASS - Incremento monotonico (getpid: 0 -> 1, total: 682 -> 684)
RESUMEN SYSCOUNT-TEST: 5/5 PASS (0 errores, 0 panic)
```

---

## 4. Compuerta de Calidad y No Regresión (`TSK-06.1`)

- [x] `make fmt && git diff --exit-code` → **PASS**
- [x] `make clean && make kernel/kernel fs.img` → compilación limpia con `0` warnings (`-Wall -Werror`)
- [x] `syscount`, `syscount -a` y `syscount -t` (`5/5 PASS`, `0 panic`) verificados en `CPUS=1` y `CPUS=3`
- [x] `python3 scripts/test-u02.py --cpus 1,3` → **16/16 `[PASS]`** (todos los comandos obligatorios sin regresión)
- [x] `./test-xv6.py -q usertests` → **`ALL TESTS PASSED`**
- [x] `./test-xv6.py crash` → **3/3 `OK`**
