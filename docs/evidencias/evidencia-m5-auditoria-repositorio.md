# Evidencia M5 — Auditoría Final del Repositorio GitHub y `README.md` (`TSK-05.1`)

## 1. Trazabilidad

- **Tarea:** `[TSK-05.1]` Auditoría final del Repositorio GitHub y `README.md` completo
- **Linear Issue:** `SYS-93` · **Milestone:** `M5 — Cierre: Informe PDF, GitHub y Sustentación`
- **Caso de Uso:** `CU-12`
- **Responsables:** Equipo completo — Aron Rene Cachicatari Quito (`@aron-quito`), Luis Fernando Condori Caljaro (`@lfcondoric`) y Johan Anibal Mamani Catacora (`@jsondev999`)
- **Rama Git:** `docs/21-final-readme-audit`
- **Commit `main` auditado:** `a7757b5aa04f8393fda0d0abcab3158f4440a146`
- **Commit base oficial de `mit-pdos/xv6-riscv`:** `fa2ddcb7ca87a77af579380a6eafd5aff163b44f`

---

## 2. Matriz de Auditoría (Sección 6.2 del Enunciado y DoD `SYS-93`)

| # | Requisito verificado | Evidencia / Comando ejecutado | Resultado |
|---|---|---|---|
| 1 | `README.md` incluye nombres completos de los 3 integrantes y roles | Sección `Integrantes del Equipo` en `README.md` (`@aron-quito`, `@lfcondoric`, `@jsondev999`) | **PASS** |
| 2 | `README.md` incluye descripción y alcance completo (`M0`–`M6`) | Tabla `Descripción y Alcance del Proyecto` actualizada (incluyendo `M6` opcional) | **PASS** |
| 3 | `README.md` incluye requisitos de software e instalación | Sección `Requisitos de Software` (`gcc-riscv64-linux-gnu`, `QEMU >= 7.2`, `clang-format`, nota Debian ARM64) | **PASS** |
| 4 | `README.md` incluye instrucciones de compilación, ejecución y pruebas | Sección `Compilación, Ejecución y Pruebas` (`make`, `make qemu CPUS=1/3`, `Ctrl+A X`, `test-u02.py`, `usertests`, `crash`) | **PASS** |
| 5 | `README.md` incluye ejemplos reales de uso de todos los comandos implementados | Sección `Comandos Implementados y Ejemplos de Uso` (`meminfo`, `memtest`, `psinfo`, `cpuwork`, `fileinfo`, `iotest`, `sectest`, `syscount`) | **PASS** |
| 6 | `README.md` registra explícitamente el commit base oficial de xv6 | `fa2ddcb7ca87a77af579380a6eafd5aff163b44f` en cabecera y sección `Licencia y Atribución` | **PASS** |
| 7 | `LICENSE` y `README` originales del MIT intactos | `git diff fa2ddcb7ca87a77af579380a6eafd5aff163b44f..HEAD -- LICENSE README` → salida vacía (0 bytes modificados) | **PASS** |
| 8 | Repositorio accesible para el docente en GitHub | `gh repo view aron-quito/xv6-riscv-unjbg` → `visibility: PUBLIC`, `isPrivate: false`, `defaultBranchRef: main` | **PASS** |
| 9 | Historial Git refleja participación real de los 3 integrantes | `git shortlog -sn --no-merges fa2ddcb7..HEAD` → 46 commits propios entre los 3 integrantes (ver Sección 3) | **PASS** |
| 10 | Higiene de archivos rastreados (cero binarios/temporales) | `git ls-files` → `133` archivos rastreados, **`0`** artefactos prohibidos (`*.o`, `*.d`, `*.asm`, `*.sym`, `fs.img`, `kernel/kernel`, `user/_*`, `*.out`) | **PASS** |
| 11 | Integridad de enlaces Markdown internos | Validación automática sobre `README.md`, `docs/analisis/*.md` y `docs/evidencias/*.md` → **64/64 enlaces válidos (`0` rotos)** | **PASS** |
| 12 | Integración Continua en `main` en verde | [Run `#49735159954`](https://github.com/aron-quito/xv6-riscv-unjbg/actions/runs/49735159954) (Gate M4) y [Run `#49737726455`](https://github.com/aron-quito/xv6-riscv-unjbg/actions/runs/49737726455) (`main` actual `a7757b5` con `syscount`): **`success`** | **PASS** |

---

## 3. Evidencia de Participación del Equipo (`git shortlog`)

Salida de `git shortlog -sn --no-merges fa2ddcb7ca87a77af579380a6eafd5aff163b44f..HEAD` sobre `main` (`a7757b5`):

```text
    19  lfcondoric
    18  aron-quito
     8  jsondev999
     1  Kitox
```

- **Luis Fernando Condori Caljaro (`@lfcondoric`):** 19 commits (Evidencia 0, `M2` Procesos/Planificación y extensión opcional `M6` `syscount`).
- **Aron Rene Cachicatari Quito (`@aron-quito`, +1 commit inicial `Kitox` de la misma cuenta GitHub):** 19 commits (gobernanza/CI/Linear `M0`, contrato ABI, `M1` Memoria completo, `M4` seguridad/Gate M4, `FSSIZE = 4000`, auditoría `M5`).
- **Johan Anibal Mamani Catacora (`@jsondev999`):** 8 commits (`M3` `fileinfo` + `iotest` + análisis de `bio.c` y `M4B` sistemas distribuidos `xv6` vs `Linux`).

Todo el trabajo se integró mediante Pull Requests hacia `main` con mensajes en formato *Conventional Commits* y validación automática en `.github/workflows/ci-u02.yml`.

---

## 4. Verificación de Integridad y Limpieza del Repositorio

```text
$ git diff fa2ddcb7ca87a77af579380a6eafd5aff163b44f..HEAD -- LICENSE README
(sin diferencias — archivos MIT intactos)

$ gh repo view aron-quito/xv6-riscv-unjbg --json name,visibility,isPrivate,url,defaultBranchRef
{
  "defaultBranchRef": { "name": "main" },
  "isPrivate": false,
  "name": "xv6-riscv-unjbg",
  "url": "https://github.com/aron-quito/xv6-riscv-unjbg",
  "visibility": "PUBLIC"
}

Verificación automatizada de higiene y documentación:
  LINKS_CHECKED=64 BROKEN=0
  TRACKED_FILES=133 FORBIDDEN_ARTIFACTS=0
```

---

## 5. Conclusión de Auditoría (`TSK-05.1`)

El repositorio `https://github.com/aron-quito/xv6-riscv-unjbg` cumple al **100 %** con todos los requisitos de presentación, atribución MIT, accesibilidad pública para el docente, trazabilidad colaborativa de los 3 integrantes, limpieza de binarios e integridad de enlaces en `README.md` y `docs/`. Queda habilitado como referencia definitiva para el **Informe Técnico PDF (`TSK-05.2`)** y la **Sustentación Oral (`TSK-05.3`)**.
