# Convenciones de Git, Commits, Ramas y Pull Requests (`xv6-riscv-unjbg`)

Este documento define las normas de trabajo colaborativo del equipo para mantener la estabilidad de `xv6-riscv`, asegurar calidad de código y garantizar **trazabilidad completa** de aportes entre los 3 integrantes (requisito explícito de la Sección 6.2 de la Evaluación U02).

---

## 1. Estrategia de Ramas (Workflow desde `main`)

Nuestra rama principal de integración es **`main`** *(renombrada desde `riscv` original del repositorio MIT)*.

### Reglas fundamentales
1. **`main` siempre debe estar estable:** compila sin errores ni warnings (`-Wall -Werror`), pasa el formato (`make fmt`) y no rompe `usertests` ni `crash`.
2. **Prohibido trabajar o hacer `git push` directo a `main`:** todo cambio (código, pruebas o documentación) entra mediante una **rama nueva creada desde `main`** y un **Pull Request (PR)** revisado.
3. **Ciclo de vida de cada tarea:**
   ```text
   Issue (#N) en GitHub / Linear (asignado a un integrante dentro de un Milestone)
        │
        ▼
   Crear rama actualizada desde `main`  ──▶  git checkout -b feat/12-syscall-meminfo
        │
        ▼
   Commits atómicos (Conventional Commits) + pruebas locales en xv6
        │
        ▼
   Push de la rama y apertura de Pull Request hacia `main` (referenciando `Closes #N`)
        │
        ▼
   Revisión por al menos 1 compañero + CI en verde (.github/workflows/test.yml)
        │
        ▼
   Merge hacia `main` + eliminación de la rama remota y local
   ```

### Política de Merge para preservar trazabilidad del equipo
- Usar **Merge commit** o **Rebase and merge** cuando un PR contiene varios commits limpios o aportes de más de un integrante (preserva el historial individual en `git log`).
- Usar **Squash and merge** solo si la rama tuvo muchos commits pequeños de corrección intermedia del mismo autor, asegurando que el mensaje final siga *Conventional Commits* e incluya `Co-authored-by:` si colaboró otro integrante.

---

## 2. Convención de Nombres de Ramas

Formato estándar:

```text
<tipo>/<numero-issue>-<descripcion-corta-en-kebab-case>
```

*(Si excepcionalmente no existe Issue todavía, usar `<tipo>/<descripcion-corta>`).*

### Tipos de rama permitidos

| Prefijo | Cuándo usarlo | Ejemplo |
|---|---|---|
| `feat/` | Nueva funcionalidad (syscall, comando de usuario, campo en BCP) | `feat/10-syscall-meminfo` |
| `fix/` | Corrección de bug, fallo de seguridad, leak de lock o error de compilación | `fix/24-psinfo-invalid-ptr` |
| `test/` | Programas de prueba y suites (`memtest`, `cpuwork`, `iotest`, pruebas de seguridad) | `test/11-memtest-program` |
| `docs/` | Documentación técnica, `README.md`, convenciones, tablas de análisis | `docs/01-requisitos-convenciones` |
| `refactor/` | Mejora interna de código sin cambiar comportamiento observable | `refactor/18-kalloc-free-count` |
| `exp/` | Scripts o notas de experimentación (`CPUS=1` vs `CPUS=3`, tamaños de búfer) | `exp/22-cpuwork-benchmarks` |
| `chore/` | Configuración del repo, plantillas GitHub, CI, mantenimiento | `chore/03-pr-template` |

### Reglas de nombrado
- Todo en **minúsculas**, palabras separadas con guion medio (`-`).
- Sin espacios, sin tildes, sin `ñ`, sin caracteres especiales.
- Corta y descriptiva (máx. ~40–50 caracteres).
- **Una rama = un objetivo/Issue concreto** (evitar ramas gigantes que mezclen Entregable 1 y Entregable 2).

---

## 3. Formato de Commits (Conventional Commits 1.0.0)

Todos los commits deben seguir [Conventional Commits](https://www.conventionalcommits.org/):

```text
<tipo>(<alcance>): <descripción corta en imperativo>

[cuerpo opcional: explica el QUÉ y el PORQUÉ, no el CÓMO línea por línea]

[pie opcional: Closes #N | Refs #N | Co-authored-by: Nombre <correo>]
```

### Tipos permitidos

| Tipo | Propósito |
|---|---|
| `feat` | Nueva funcionalidad visible (syscall, comando en `user/`, contador en kernel) |
| `fix` | Corrección de error funcional, de validación o de concurrencia/locks |
| `test` | Añadir o mejorar programas de prueba (`memtest`, `cpuwork`, `iotest`, `sectest`) |
| `docs` | Cambios solo en documentación (`docs/`, `README.md`, comentarios explicativos) |
| `refactor` | Reestructuración de código sin añadir funcionalidad ni corregir bugs |
| `style` | Formato únicamente (`make fmt` / `.clang-format`), sin cambios de lógica |
| `perf` | Mejora de rendimiento |
| `build` | Cambios en `Makefile` o dependencias de compilación |
| `ci` | Cambios en `.github/workflows/` |
| `chore` | Tareas auxiliares (`.gitignore`, plantillas, mantenimiento) |

### Alcances (`scope`) recomendados para este proyecto

| Alcance | Área del repositorio |
|---|---|
| `mem` / `meminfo` / `memtest` | Entregable 1 (`kalloc.c`, `vm.c`, `user/meminfo.c`, `user/memtest.c`) |
| `proc` / `sched` / `psinfo` / `cpuwork` | Entregable 2 (`proc.c`, `proc.h`, `trap.c`, `user/psinfo.c`, `user/cpuwork.c`) |
| `fs` / `io` / `fileinfo` / `iotest` | Entregable 3 (`fs.c`, `bio.c`, `user/fileinfo.c`, `user/iotest.c`) |
| `sec` | Entregable 4 (validaciones de syscalls, `copyout`, pruebas negativas) |
| `syscall` | Tabla y despacho de llamadas al sistema (`syscall.c`, `syscall.h`, `usys.pl`) |
| `kernel` / `user` | Cambios generales en `kernel/` o `user/` |
| `docs` / `build` / `ci` | Documentación, `Makefile` o GitHub Actions |

### Reglas de redacción
- Escribir el resumen en **imperativo** y en **minúscula** al inicio, **sin punto final**, máximo **72 caracteres**.
- **Commits atómicos:** cada commit representa una unidad lógica que idealmente compila por sí sola.
- **Prohibido** mensajes vagos como `"cambios"`, `"avance"`, `"fix"`, `"ahora si"`, `"final2"`.

### Ejemplos válidos
```text
feat(mem): add kfreecount helper to count free physical frames
feat(syscall): expose meminfo syscall with copyout validation
feat(meminfo): implement user command to display memory statistics
test(memtest): add allocation, touch, and release verification program
fix(psinfo): release proc lock on copyout failure
docs(readme): document base xv6 commit and build instructions
```

### Ejemplo con cuerpo y trazabilidad (Issue + Co-autoría)
```text
feat(sched): count scheduler dispatches per process

Add a `dispatches` counter to `struct proc`, initialize it in `allocproc()`,
and increment it under `p->lock` inside `scheduler()` before switching.

Refs #14
Co-authored-by: Nombre Companero <correo@ejemplo.com>
```

---

## 4. Trazabilidad de Equipo (Participación Verificable)

La evaluación exige demostrar con el historial de GitHub que **los 3 integrantes participaron activamente**. Para lograrlo:

1. **Identidad Git correcta en cada equipo/VM** (obligatorio antes del primer commit):
   ```bash
   git config user.name "Nombre Apellido"
   git config user.email "correo-asociado-a-tu-github@ejemplo.com"
   ```
   *(El correo debe coincidir con el configurado en tu cuenta de GitHub para que los commits aparezcan vinculados a tu perfil).*
2. **Enlace obligatorio Issue ↔ Rama ↔ Commits ↔ PR ↔ Milestone:**
   - Cada entregable tendrá su **Milestone** (ej. `M0: Setup`, `M1: Entregable 1 - Memoria`, `M2: Entregable 2 - Procesos`, `M3: Entregable 3 - Archivos y E/S`, `M4: Entregable 4 - Seguridad y Distribuidos`, `M5: Cierre e Informe`).
   - Toda tarea técnica nace como un **Issue** asignado a su responsable.
   - Los commits intermedios usan `Refs #N`; el PR que cierra la tarea usa `Closes #N` en su descripción.
3. **Trabajo en pareja (*pair programming*):** si dos integrantes trabajan en la misma máquina, añadir siempre al final del mensaje del commit:
   ```text
   Co-authored-by: Nombre Completo <correo-github@ejemplo.com>
   ```
4. **Revisión cruzada obligatoria:**
   - Nadie debe fusionar su propio PR sin revisión.
   - Al menos **1 compañero distinto al autor** debe revisar el código, dejar comentarios si corresponde y aprobar el PR antes del merge a `main`.

---

## 5. Estándar y Plantilla de Pull Request

- **Rama destino (base):** `main`
- **Título del PR:** sigue el mismo formato de *Conventional Commits* (ej. `feat(meminfo): implement meminfo syscall and user command`).

### Plantilla de descripción del PR
Copiar y completar en cada Pull Request hacia `main` (también disponible automáticamente en `.github/pull_request_template.md`):

```markdown
## Resumen
<!-- Descripción breve y clara de qué cambia este PR y por qué -->

## Trazabilidad
- **Entregable / Milestone:** <!-- Ej: Entregable 1 - Inspección de Memoria -->
- **Issue relacionado:** Closes #<!-- numero -->
- **Responsable:** @<!-- usuario-github -->

## Archivos principales modificados
- `kernel/...`
- `user/...`
- `docs/...`

## Cómo probarlo
```sh
make clean && make kernel/kernel fs.img
make qemu
# Dentro de xv6:
$ <comando-de-prueba>
```

## Evidencia / Salida observada
<!-- Pegar salida de consola o adjuntar captura de pantalla -->

## Checklist antes de merge
- [ ] Compila limpio con `make kernel/kernel fs.img` (sin warnings con `-Wall -Werror`)
- [ ] Formato verificado con `.clang-format` / `.editorconfig` (`make fmt && git diff --exit-code`)
- [ ] Pruebas funcionales del entregable ejecutadas en `make qemu`
- [ ] Sin regresiones en comandos originales ni en `./test-xv6.py usertests`
- [ ] Validación de seguridad verificada (sin acceso directo a punteros de usuario, locks correctos, manejo de errores)
- [ ] Rama actualizada con `origin/main` y sin conflictos
- [ ] Sin archivos temporales ni binarios compilados en el diff
```

---

## 6. Checklist Obligatorio Antes de Cada Pull Request

Antes de pulsar **"Create Pull Request"** (y antes de aprobar un PR), verificar **todos** los puntos aplicables:

### A. Control de versiones e higiene del repo
- [ ] La rama fue creada desde `main` y está actualizada con los últimos cambios (`git fetch origin && git rebase origin/main` o `git merge origin/main`).
- [ ] El nombre de la rama cumple `<tipo>/<issue>-<descripcion>`.
- [ ] Todos los commits cumplen *Conventional Commits* y tienen el autor (`user.name` / `user.email`) correcto.
- [ ] El diff no incluye archivos generados ni basura (`*.o`, `*.d`, `*.asm`, `*.sym`, `fs.img`, `kernel/kernel`, binarios `_comando`, archivos temporales).
- [ ] `LICENSE` y avisos de autoría del MIT permanecen intactos.

### B. Estilo y calidad de código (reglas del repo)
- [ ] Cumple `.editorconfig` (LF, nueva línea al final, 2 espacios en `.c`/`.h`, tabs en `Makefile`).
- [ ] Cumple `.clang-format` (verificado con `make fmt && git diff --exit-code`, tal como exige `.github/workflows/test.yml`).
- [ ] Código comentado de forma clara y concisa en las modificaciones realizadas (requisito de ética y mantenibilidad).
- [ ] Sin código muerto, `printf` de depuración olvidados ni valores hardcodeados donde el enunciado exige valores dinámicos.

### C. Compilación y pruebas en `xv6-riscv`
- [ ] `make clean && make kernel/kernel fs.img` finaliza con código `0` y **cero warnings** (`CFLAGS` incluye `-Wall -Werror`).
- [ ] Los nuevos comandos de usuario están registrados en `UPROGS` del `Makefile` y se ejecutan correctamente dentro de `make qemu`.
- [ ] Si afecta procesos/planificación: probado tanto con `make qemu CPUS=1` como con `make qemu CPUS=3`.
- [ ] Los comandos originales de xv6 siguen funcionando (`ls`, `cat`, `echo`, `mkdir`, `ln`, `rm`).
- [ ] Pruebas de regresión del repositorio en verde (localmente y/o en GitHub Actions `.github/workflows/test.yml`):
  - `./test-xv6.py usertests`
  - `./test-xv6.py crash`

### D. Seguridad y protección en núcleo (obligatorio si toca `kernel/`)
- [ ] Todos los argumentos de usuario se leen mediante `argint`, `argaddr`, `argstr` y se validan antes de usarlos.
- [ ] Toda transferencia entre kernel y usuario usa `copyout()` / `copyin()` (nunca desreferenciar punteros de usuario directamente).
- [ ] Todas las estructuras compartidas (`kmem`, `proc[]`, etc.) están protegidas con su `spinlock` correspondiente.
- [ ] Todos los `acquire(...)` tienen su `release(...)` garantizado en **todas** las ramas de ejecución (incluyendo retornos por error) y sin causar deadlocks.
- [ ] Probado con entradas inválidas (puntero nulo `0`, dirección fuera de rango, búfer pequeño) verificando que devuelve `-1` y **no produce `panic`**.

### E. Documentación y trazabilidad
- [ ] El PR enlaza el Issue (`Closes #N` o `Refs #N`) y corresponde a un Milestone.
- [ ] Si se añadió un comando nuevo, se documenta o actualiza su uso en `README.md` / `docs/`.
- [ ] Si el entregable requiere evidencias, se registran las capturas/datos reproducibles.

---

## 7. Guía Rápida de Comandos Git para el Equipo

```bash
# 1. Traer últimos cambios de main
git checkout main
git pull origin main

# 2. Crear nueva rama para el Issue #12
git checkout -b feat/12-syscall-meminfo

# 3. Revisar estado y cambios antes de commitear
git status
git diff

# 4. Verificar formato y compilación antes de commitear/subir
make fmt && git diff --exit-code
make clean && make kernel/kernel fs.img

# 5. Hacer commit con Conventional Commits
git add kernel/kalloc.c kernel/defs.h
git commit -m "feat(mem): add kfreecount helper for free physical pages"

# 6. Sincronizar con cambios recientes en main antes del PR
git fetch origin
git rebase origin/main

# 7. Subir rama y abrir Pull Request hacia `main` en GitHub
git push -u origin feat/12-syscall-meminfo
```
