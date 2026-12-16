# Evidencia Gate M4 — Compuerta de Integración Final y No Regresión (`TSK-04.3`)

## 1. Trazabilidad

- **Tarea:** `[TSK-04.3]` Compuerta de Integración Final y No Regresión (Gate M4)
- **Linear Issue:** `SYS-92` · **Milestone:** `M4 — Entregable 4: Seguridad, Distribuidos y Gate`
- **Caso de Uso:** `CU-10`
- **Responsables:** Equipo completo — Aron Rene Cachicatari Quito (`@aron-quito`), Luis Fernando Condori Caljaro (`@lfcondoric`) y Johan Anibal Mamani Catacora (`@jsondev999`)
- **Rama Git:** `test/20-integration-regression-gate`
- **Commit `main` auditado:** `b1960a8077de38346a68570654d083054a8e26bc`
- **Commit base oficial de xv6:** `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`
- **Workflow CI verificado en `main`:** [Run `#49732426215` — CI — xv6-riscv U02](https://github.com/aron-quito/xv6-riscv-unjbg/actions/runs/49732426215) (**`success`**, 4/4 jobs en verde)

---

## 2. Resumen de Validación de la Compuerta (`CU-10`)

Todos los entregables obligatorios (`M0`, `M1`, `M2`, `M3`, `M4A` y `M4B`) están fusionados en `main` y fueron sometidos a doble verificación independiente:
1. **Entorno local:** Debian 11 ARM64 (UTM), `riscv64-linux-gnu-gcc 10.2.1`, xPack QEMU `9.2.4`.
2. **Integración Continua oficial (GitHub Actions):** `ubuntu-26.04`, `clang-format >= 19`, `gcc-riscv64-linux-gnu`, `qemu-system-riscv`.

| # | Criterio de Compuerta (`CU-10` / DoD `SYS-92`) | Verificación Local (Debian ARM64) | Verificación CI GitHub (`main` `b1960a8`) | Estado |
|---|---|---|---|---|
| 1 | Formato C: `make fmt && git diff --exit-code` | Alineado con `.clang-format` | `Verify C formatting (clang-format)` — 4 s | **PASS** |
| 2 | Compilación limpia `-Wall -Werror` (`make clean && make kernel/kernel fs.img`) | 0 warnings (`1240/4000` bloques en `fs.img`) | `Clean build kernel and filesystem image` — 4 s | **PASS** |
| 3 | Preservación de `LICENSE` MIT y validación DAG Linear | Intacto (`LICENSE` y `README` MIT preservados) | `PR Hygiene, License & Docs Validation` — 4 s | **PASS** |
| 4 | Suite integrada U02 (`CPUS=1` y `CPUS=3`): `base-smoke`, `meminfo`, `memtest`, `psinfo`, `cpuwork`, `fileinfo`, `iotest`, `sectest` | **16/16 PASS** (0 omitidos, 0 panics) | `Run progressive U02 test suite (CPUS=1 and CPUS=3)` — 14 s | **PASS** |
| 5 | Regresión oficial `usertests` (`./test-xv6.py usertests`) | `-q usertests`: `ALL TESTS PASSED` | **`./test-xv6.py usertests` completo** (sin `-q`): `ALL TESTS PASSED` — 3m20s | **PASS** |
| 6 | Regresión de recuperación ante fallos (`./test-xv6.py crash`) | `log: OK`, `forphan: OK`, `dorphan: OK` | `Run filesystem crash recovery tests` — 52 s | **PASS** |

---

## 3. Evidencia Visual de la Compuerta Integrada

![Evidencia Gate M4 — Compilación limpia, suite integrada U02 (16/16 PASS en CPUS=1 y CPUS=3), usertests y crash](./evidencia-gate-m4-suite.png)

---

## 4. Detalle de la Suite Integrada U02 (16/16 PASS en `main`)

Ejecución de `python3 scripts/test-u02.py --cpus 1,3` sobre `main` (`b1960a8`), verificando todos los comandos originales de xv6 (`ls`, `echo`, `cat README`, `mkdir`) junto con los **7 programas implementados por el equipo**:

```text
=== U02 Test Summary ===
  [PASS] base-smoke (CPUS=1)
  [PASS] meminfo (CPUS=1)
  [PASS] memtest (CPUS=1)
  [PASS] psinfo (CPUS=1)
  [PASS] cpuwork (CPUS=1)
  [PASS] fileinfo (CPUS=1)
  [PASS] iotest (CPUS=1)
  [PASS] sectest (CPUS=1)
  [PASS] base-smoke (CPUS=3)
  [PASS] meminfo (CPUS=3)
  [PASS] memtest (CPUS=3)
  [PASS] psinfo (CPUS=3)
  [PASS] cpuwork (CPUS=3)
  [PASS] fileinfo (CPUS=3)
  [PASS] iotest (CPUS=3)
  [PASS] sectest (CPUS=3)
```

---

## 5. Detalle del Run de CI en GitHub Actions (`main` @ `b1960a8`)

- **Workflow:** `.github/workflows/ci-u02.yml`
- **Run ID:** `49732426215` · **URL:** https://github.com/aron-quito/xv6-riscv-unjbg/actions/runs/49732426215
- **Jobs completados (4/4 `success`):**
  1. `Detect Code Changes` — `success` (6 s)
  2. `PR Hygiene, License & Docs Validation` — `success` (4 s)
  3. `Build, Format & Progressive U02 Tests` — `success` (58 s, incluye `clang-format`, build limpio y `test-u02.py --cpus 1,3`)
  4. `xv6 Official Regression (usertests & crash)` — `success` (4m33s, incluye `./test-xv6.py usertests` completo y `./test-xv6.py crash`)

---

## 6. Dictamen de Salida de Gate M4

Se certifica el **cumplimiento del 100 % de los criterios de la Compuerta de Integración Final y No Regresión (`TSK-04.3` / `CU-10`)**. La rama `main` compila limpia, cumple el formato oficial, mantiene intactas todas las funcionalidades originales de `xv6-riscv` y ejecuta satisfactoriamente los 4 entregables obligatorios en configuraciones uniprocesador (`CPUS=1`) y multiprocesador (`CPUS=3`).

Queda oficialmente habilitada la transición al **Milestone `M5` (Cierre: Auditoría final de GitHub `TSK-05.1`, Informe Técnico PDF `TSK-05.2` y Sustentación `TSK-05.3`)**.
