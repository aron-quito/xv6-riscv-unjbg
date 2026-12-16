# Evidencia E4A — Auditoría de Seguridad en Syscalls y Suite `sectest` (`TSK-04.1`)

## 1. Trazabilidad

- **Tarea:** `[TSK-04.1]` Auditoría de seguridad en syscalls + programa de pruebas negativas `sectest`
- **Issue Linear:** `SYS-89` · **Milestone:** `M4 — Entregable 4: Seguridad, Distribuidos y Gate`
- **Caso de Uso:** `CU-08` — Validación de seguridad, protección usuario/núcleo y exclusión mutua
- **Rama Git:** `test/18-security-validation-sectest`
- **Responsable de ejecución:** Luis Fernando Condori Caljaro (`@lfcondoric`)
- **Archivos implementados/auditados:** `kernel/sysproc.c`, `kernel/kalloc.c`, `kernel/proc.c`, `user/sectest.c`, `Makefile`

---

## 2. Auditoría de Seguridad sobre `sys_meminfo` y `sys_psinfo`

| Requisito de Seguridad (Entregable 4A) | `sys_meminfo` (`kernel/sysproc.c`, `kernel/kalloc.c`) | `sys_psinfo` (`kernel/proc.c`, `kernel/sysproc.c`) | Estado |
|---|---|---|---|
| **1. Validación de parámetros de usuario** | Lee dirección con `argaddr(0, &addr)`. Valida `addr != 0`, `addr < p->sz`, `addr + sizeof(info) <= p->sz` y ausencia de overflow (`addr + sizeof(info) >= addr`). | Lee argumentos con `argaddr(0, &addr)` y `argint(1, &max_procs)`. Valida `user_addr != 0`, `max_procs > 0`, acota `limit <= NPROC` y verifica límites `dst < cur->sz`, `dst + sizeof(info) <= cur->sz` y sin wrap-around. | **OK** |
| **2. Uso exclusivo de `copyout()`** | Transfiere `struct meminfo` mediante `copyout(p->pagetable, p->sz, addr, ...)`, respetando permisos `PTE_W` y tabla de páginas del proceso. | Transfiere cada `struct procinfo` mediante `copyout(cur->pagetable, cur->sz, dst, ...)` previa limpieza con `memset(&info, 0, sizeof(info))` (evitando fugas de padding). | **OK** |
| **3. Prohibición de desreferenciar punteros de usuario** | Ninguna desreferencia directa de `addr` en el núcleo. | Ninguna desreferencia directa de `user_addr` en el núcleo. | **OK** |
| **4. Exclusión mutua (`spinlock`) sin deadlocks ni fugas** | `kfreecount()` adquiere y libera `kmem.lock` antes de retornar; **ningún lock** se mantiene durante `copyout()`. | Adquiere `p->lock` por entrada de `proc[]`, copia a búfer local en pila y **libera `p->lock` antes de invocar `copyout()`** en todos los caminos. | **OK** |
| **5. Cero `panic` ante entradas inválidas** | Retorna `-1` limpiamente ante cualquier puntero inválido, truncado o de solo lectura. | Retorna `-1` limpiamente ante punteros inválidos, `max_procs <= 0` o fallos de `copyout()`. | **OK** |

### Hallazgo defensivo corregido durante la auditoría
En `xv6-riscv`, `copyout()` (`kernel/vm.c:345-377`) verifica `va0 >= MAXVA`, permisos `PTE_W` y fallo de página en direcciones no mapeadas, pero al copiar un búfer que comienza dentro de la última página mapeada y se extiende más allá de `p->sz` (como `sbrk(0) - 4`), puede escribir bytes parciales antes de fallar o exceder `p->sz` si el límite no está alineado a página. Se añadió la comprobación explícita previa a `copyout()` tanto en `sys_meminfo()` (`kernel/sysproc.c`) como en `get_psinfo()` (`kernel/proc.c`), rechazando toda dirección fuera de `[1, p->sz - sizeof(info)]` con `-1` sin modificar memoria de usuario.

---

## 3. Batería de 15 Pruebas Ejecutadas por `user/sectest.c`

| # | Prueba ejecutada | Resultado esperado | `CPUS=1` | `CPUS=3` |
|---:|---|---|---:|---:|
| 01 | `meminfo((struct meminfo *)0)` (puntero nulo) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 02 | `meminfo((struct meminfo *)0xffffffffffffffffULL)` (addr inválida/kernel) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 03 | `meminfo((struct meminfo *)0x80000000ULL)` (addr física kernel) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 04 | `meminfo((struct meminfo *)main)` (página de texto solo lectura `PTE_W=0`) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 05 | `meminfo((struct meminfo *)(sbrk(0) - 4))` (búfer truncado fuera de `p->sz`) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 06 | `psinfo((struct procinfo *)0, 10)` (puntero nulo) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 07 | `psinfo((struct procinfo *)0xdeadbeef0000ULL, 10)` (addr no mapeada) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 08 | `psinfo((struct procinfo *)0xfffffffffffffff0ULL, 10)` (overflow addr) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 09 | `psinfo((struct procinfo *)main, 10)` (página de texto solo lectura) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 10 | `psinfo(buf, 0)` (tamaño nulo) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 11 | `psinfo(buf, -5)` (tamaño negativo) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 12 | `psinfo((struct procinfo *)(sbrk(0) - 4), 1)` (búfer truncado fuera de `p->sz`) | `-1` (sin `panic`) | **PASS** | **PASS** |
| 13 | `psinfo(&guard.one, 1)` (búfer pequeño de 1 slot + canario `0xdeadbeefcafebabe`) | `1` + canario intacto | **PASS** | **PASS** |
| 14 | Integridad post-ataque: `meminfo(&ok)` válido | `0` y métricas consistentes | **PASS** | **PASS** |
| 15 | Integridad post-ataque: `psinfo(buf, NPROC)` válido | `>= 3` (`init`, `sh`, `sectest`) | **PASS** | **PASS** |

---

## 4. Capturas Reales de Ejecución en QEMU

### 4.1. Ejecución en `make qemu CPUS=1` (`15/15 PASS`, `0 errores, 0 panic`)

![Evidencia E4A — sectest en CPUS=1](evidencia-e4-sectest-cpus1.jpg)

### 4.2. Ejecución en `make qemu CPUS=3` (`15/15 PASS`, `0 errores, 0 panic`)

![Evidencia E4A — sectest en CPUS=3](evidencia-e4-sectest-cpus3.jpg)

---

## 5. Suites Automáticas y Regresión

- `make fmt && git diff --exit-code` → **PASS**
- `make clean && make kernel/kernel fs.img` → **PASS** (cero warnings bajo `-Wall -Werror`)
- `python3 scripts/test-u02.py --cpus 1,3` → `[PASS]` en `base-smoke`, `meminfo`, `psinfo`, `cpuwork`, `fileinfo` y **`sectest`** para `CPUS=1` y `CPUS=3`
- `./test-xv6.py -q usertests` → **`ALL TESTS PASSED`**
- `./test-xv6.py crash` → **3/3 `OK`**
