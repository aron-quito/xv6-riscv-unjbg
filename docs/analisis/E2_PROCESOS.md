# Entregable 2 — Experimentación y Análisis de Procesos y Planificación (`TSK-02.5`)

## 1. Trazabilidad

- **Tarea:** `[TSK-02.5]` Experimentación `CPUS=1` vs `CPUS=3` (>= 3 reps), evidencias y análisis (E2)
- **Linear Issue:** `SYS-91` · **Milestone:** `M2 — Entregable 2: Procesos y Planificación`
- **Casos de Uso:** `CU-04`, `CU-05`, `CU-11`
- **Responsable:** Luis Fernando Condori Caljaro (`@lfcondoric`, Integrante 2)
- **Rama Git:** `docs/13-entregable2-analisis`
- **Componentes evaluados:**
  - Instrumentación BCP y planificador: `kernel/proc.h`, `kernel/proc.c` (`TSK-02.1`)
  - Syscall segura `sys_psinfo`: `kernel/proc.c`, `kernel/sysproc.c`, `kernel/syscall.c`, `user/usys.pl` (`TSK-02.2`)
  - Comandos de usuario: `user/psinfo.c` (`TSK-02.3`), `user/cpuwork.c` (`TSK-02.4`)

---

## 2. Metodología Experimental

Para evaluar de manera reproducible el comportamiento del planificador de `xv6-riscv` en entorno uniprocesador frente a multiprocesador, se ejecutaron exactamente las mismas pruebas en **QEMU 10.2.1** (`Ubuntu 26.04.1 LTS ARM64`) bajo dos configuraciones de hardware virtual:

1. **Configuración uniprocesador:** `make qemu CPUS=1` (`-smp 1`)
2. **Configuración multiprocesador:** `make qemu CPUS=3` (`-smp 3`)

En cada sesión se ejecutó secuencialmente dentro del shell `$` de xv6:

```sh
psinfo
cpuwork
cpuwork
cpuwork
```

Cada ejecución de `cpuwork` (`user/cpuwork.c`):
- Registra `t0 = uptime()`.
- Crea **3 procesos hijos** mediante `fork()`, cada uno ejecutando una carga intensiva determinística e idéntica de **`600,000,000` iteraciones** sobre un acumulador `volatile uint64` (evitando la eliminación de código muerto por `-O`).
- Espera `5` ticks (`pause(5)`) mientras los hijos están activos e invoca la syscall `psinfo()` para capturar una instantánea real de `PID`, `NOMBRE`, `ESTADO` y `DESPACHOS`.
- Recolecta todos los hijos mediante `wait(0)` (cero procesos zombis huérfanos) y registra `t1 = uptime()` para reportar `Ticks totales = t1 - t0`.

---

## 3. Evidencias Visuales Reales

### 3.1. Parte A — Ejecución con 1 procesador (`make qemu CPUS=1`)

1. **Arranque (`-smp 1`), `psinfo` inicial y Repetición 1 de `cpuwork`:**

   ![Evidencia E2 — CPUS=1: psinfo inicial y Repetición 1](../evidencias/evidencia-e2-cpus1-01-psinfo-rep1.png)

2. **Repeticiones 2 y 3 de `cpuwork` en `CPUS=1`:**

   ![Evidencia E2 — CPUS=1: Repeticiones 2 y 3](../evidencias/evidencia-e2-cpus1-02-rep2-rep3.png)

### 3.2. Parte B — Ejecución con 3 procesadores (`make qemu CPUS=3`)

3. **Arranque (`-smp 3`, `hart 1/2 starting`), `psinfo` inicial y Repetición 1 de `cpuwork`:**

   ![Evidencia E2 — CPUS=3: psinfo inicial y Repetición 1](../evidencias/evidencia-e2-cpus3-01-psinfo-rep1.png)

4. **Repeticiones 2 y 3 de `cpuwork` en `CPUS=3`:**

   ![Evidencia E2 — CPUS=3: Repeticiones 2 y 3](../evidencias/evidencia-e2-cpus3-02-rep2-rep3.png)

---

## 4. Resultados Experimentales y Tablas Comparativas

### 4.1. Detalle por repetición — `CPUS=1` vs `CPUS=3`

| Configuración | Repetición | PIDs hijos `cpuwork` | Estados en instantánea (`padre` + 3 hijos) | `RUNNING` simultáneos | Despachos hijos en instantánea (H1, H2, H3) | Suma despachos hijos (instantánea) | Despachos `sh` | Ticks inicio | Ticks fin | **Ticks totales** |
|---|---:|---|---|---:|---|---:|---:|---:|---:|---:|
| **`CPUS=1`** | Rep 1 | `5, 6, 7` | `RUNNING`, `RUNNABLE`, `RUNNABLE`, `RUNNABLE` | **1** | `2, 2, 2` | `6` | `15` | `66` | `88` | **`22`** |
| **`CPUS=1`** | Rep 2 | `9, 10, 11` | `RUNNING`, `RUNNABLE`, `RUNNABLE`, `RUNNABLE` | **1** | `2, 2, 2` | `6` | `17` | `125` | `148` | **`23`** |
| **`CPUS=1`** | Rep 3 | `13, 14, 15` | `RUNNING`, `RUNNABLE`, `RUNNABLE`, `RUNNABLE` | **1** | `2, 2, 2` | `6` | `19` | `180` | `203` | **`23`** |
| **`CPUS=3`** | Rep 1 | `5, 6, 7` | `RUNNING`, `RUNNING`, `RUNNABLE`, `RUNNING` | **3** | `6, 4, 5` | `15` | `15` | `71` | `80` | **`9`** |
| **`CPUS=3`** | Rep 2 | `9, 10, 11` | `RUNNING`, `RUNNING`, `RUNNING`, `RUNNABLE` | **3** | `6, 5, 4` | `15` | `17` | `134` | `143` | **`9`** |
| **`CPUS=3`** | Rep 3 | `13, 14, 15` | `RUNNING`, `RUNNING`, `RUNNABLE`, `RUNNING` | **3** | `6, 5, 5` | `16` | `19` | `174` | `183` | **`9`** |

> **Observación de trazabilidad de `psinfo`:** en ambas sesiones, los despachos acumulados del proceso `sh` (`PID 2`) crecieron de forma estrictamente monótona con cada comando ejecutado (`13` en `$ psinfo` inicial → `15` en Rep 1 → `17` en Rep 2 → `19` en Rep 3), mientras que `init` (`PID 1`) permaneció en `SLEEPING` con `24` despachos constantes al no haber procesos huérfanos por recolectar.

### 4.2. Tabla comparativa consolidada (promedios)

| Métrica | `CPUS=1` (promedio 3 reps) | `CPUS=3` (promedio 3 reps) | Variación / Aceleración |
|---|---:|---:|---|
| **Tiempo total de ejecución (`ticks`)** | **`22.67` ticks** (`22, 23, 23`) | **`9.00` ticks** (`9, 9, 9`) | **Speedup `2.52×`** (**`-60.3%`** de tiempo) |
| **Eficiencia paralela (`Speedup / 3`)** | `100.0%` (base) | **`84.0%`** | Alta escalabilidad en carga *CPU-bound* |
| **Procesos `RUNNING` simultáneos** | **`1`** | **`3`** | **`3×`** paralelismo real de ejecución |
| **Despachos por hijo en instantánea (`pause(5)`)** | **`2.00`** (`6` totales / 3 hijos) | **`5.11`** (`15.33` totales / 3 hijos) | **`+155.6%`** más turnos de CPU en los primeros 5 ticks |
| **Despachos padre `cpuwork` en instantánea** | `5.67` (`11, 3, 3`) | `10.00` (`15, 8, 7`) | Mayor reactividad al despertar de `pause(5)` |

---

## 5. Análisis Teórico Obligatorio

### 5.1. Algoritmo y política de planificación de xv6 y su relación con Round Robin

El planificador de `xv6-riscv` implementa una variante **apropiativa (preemptive) de Round Robin sin prioridades** basada en un barrido circular sobre la tabla fija de procesos `proc[NPROC]` (`NPROC = 64` en `kernel/param.h`):

- **Selección circular por CPU (`kernel/proc.c:432-474`, función `scheduler()`):** cada núcleo (*hart* RISC-V) ejecuta su propio bucle infinito `for (;;)` recorriendo `for (p = proc; p < &proc[NPROC]; p++)`. Al encontrar un proceso con `p->state == RUNNABLE`, adquiere `p->lock`, cambia `p->state = RUNNING`, incrementa nuestro contador instrumentado `p->dispatches++`, asigna `c->proc = p` y transfiere el control mediante `swtch(&c->context, &p->context)`. Si recorre toda la tabla sin hallar procesos listos, pone el núcleo en reposo con `asm volatile("wfi")` hasta la próxima interrupción.
- **Apropiación por *quantum* de reloj (`kernel/trap.c:167-216`):** cada *hart* programa una interrupción periódica de temporizador RISC-V en `clockintr()` mediante `w_stimecmp(r_time() + 1000000)` (~0.1 s por *tick*). Cuando `devintr()` detecta `scause == 0x8000000000000005L`, invoca `clockintr()` y retorna `2`. Tanto `usertrap()` (`kernel/trap.c:85-86`) como `kerneltrap()` (`kernel/trap.c:157-158`) comprueban `if (which_dev == 2)` y llaman a `yield()`.
- **Cesión de CPU (`kernel/proc.c:505-512`, función `yield()`):** `yield()` adquiere `p->lock`, devuelve el proceso a `p->state = RUNNABLE` e invoca `sched()` (`kernel/proc.c:484-501`), regresando al bucle de `scheduler()` en el índice siguiente de `proc[]`.

**Relación exacta con Round Robin:**
1. **Equidad por turnos (*time-sharing*):** todos los procesos `RUNNABLE` reciben el mismo *quantum* (1 *tick* del temporizador) y son atendidos en orden circular, como se comprueba en `CPUS=1` donde los 3 hijos acumulan exactamente `2, 2, 2` despachos iguales en la instantánea.
2. **Diferencia frente a Round Robin con cola FIFO explícita:** xv6 no mantiene una lista enlazada de procesos listos (*ready queue* FIFO); en su lugar escanea el arreglo completo `proc[NPROC]` ($O(\text{NPROC})$). Esto simplifica el núcleo educativo, pero implica que la posición de un proceso en `proc[]` determina el orden relativo dentro de cada vuelta, y múltiples CPUs compiten por los `p->lock` individuales durante el barrido.

---

### 5.2. Diferencia entre los estados `RUNNABLE`, `RUNNING` y `SLEEPING`

En `kernel/proc.h:79` se define `enum procstate { UNUSED, USED, SLEEPING, RUNNABLE, RUNNING, ZOMBIE }`. Los tres estados principales del ciclo de vida activo de un proceso son:

| Estado | Significado en xv6 | ¿Usa CPU ahora? | Transiciones principales en `kernel/proc.c` y `kernel/trap.c` | Evidencia observada en las capturas |
|---|---|---|---|---|
| **`RUNNING`** | El proceso está ejecutando instrucciones activamente en un núcleo (`c->proc == p`). | **Sí** (en un *hart* específico) | Entra desde `RUNNABLE` en `scheduler()` (`kernel/proc.c:454`). Sale hacia `RUNNABLE` en `yield()` (`kernel/proc.c:509`), hacia `SLEEPING` en `sleep()` (`kernel/proc.c:572`), o hacia `ZOMBIE` en `kexit()` (`kernel/proc.c:361`). | En `CPUS=1` solo **1** proceso aparece en `RUNNING` a la vez (`cpuwork` padre ejecutando `psinfo`). En `CPUS=3` aparecen **3** procesos en `RUNNING` simultáneamente. |
| **`RUNNABLE`** | El proceso está listo para ejecutarse y tiene trabajo de CPU pendiente, pero espera que algún núcleo lo seleccione. | **No** (esperando turno) | Entra al crearse (`userinit()`, `kfork()` en `kernel/proc.c:304`), al ser apropiado por reloj (`yield()`), o al ser despertado (`wakeup()` en `kernel/proc.c:594`). Sale a `RUNNING` cuando `scheduler()` lo despacha. | En `CPUS=1`, los 3 hijos `cpuwork` aparecen en `RUNNABLE` mientras el padre ocupa el único CPU. En `CPUS=3`, con 4 procesos activos (padre + 3 hijos) sobre 3 CPUs, 3 están `RUNNING` y el 4.º queda `RUNNABLE`. |
| **`SLEEPING`** | El proceso está bloqueado esperando un evento externo o de sincronización (`p->chan != 0`) y **no es candidato** para `scheduler()`. | **No** (bloqueado) | Entra mediante `sleep_prepare(chan)` + `sleep()` (`kernel/proc.c:551-577`), p. ej. esperando E/S de consola/disco, esperando a hijos en `kwait()` (`kernel/proc.c:373`), o esperando ticks en `sys_pause()` (`kernel/sysproc.c:83-85`). Sale a `RUNNABLE` únicamente cuando `wakeup(chan)` coincide con `p->chan`. | En todas las capturas, `init` (`PID 1`, bloqueado en `wait()`) y `sh` (`PID 2`, bloqueado esperando a que termine `cpuwork`) permanecen en `SLEEPING` sin consumir CPU ni incrementar despachos mientras duermen. |

---

### 5.3. Comparación entre `CPUS=1` y `CPUS=3`

Los datos experimentales confirman de manera directa la diferencia entre **concurrencia por multiplexación en el tiempo** (`CPUS=1`) y **paralelismo real multiprocesador** (`CPUS=3`):

1. **Reducción del tiempo total (`22.67` → `9.00` ticks, speedup `2.52×`):**
   - Con `CPUS=1`, los 3 hijos *CPU-bound* ($3 \times 600\text{M} = 1800\text{M}$ iteraciones totales) deben repartirse un único núcleo físico virtual mediante cambios de contexto cada *tick*. El trabajo total se serializa en el tiempo.
   - Con `CPUS=3`, el bucle `scheduler()` corre en paralelo en 3 *harts* (`hart 0`, `hart 1`, `hart 2`), permitiendo que los 3 hijos avancen simultáneamente sobre 3 núcleos distintos.
2. **Simultaneidad observable de estados (`1 RUNNING` vs `3 RUNNING`):**
   - En `CPUS=1`, el invariante $\text{procesos RUNNING} \le 1$ se cumple en todas las capturas: mientras el padre ejecuta `psinfo()`, los 3 hijos están necesariamente en `RUNNABLE`.
   - En `CPUS=3`, en las 3 repeticiones se capturan exactamente **3 procesos `cpuwork` en estado `RUNNING` al mismo tiempo** y el 4.º en `RUNNABLE`, demostrando ejecución paralela real.
3. **Mayor frecuencia de despachos en el mismo intervalo (`2.00` → `5.11` despachos/hijo):**
   - En los primeros `5` ticks (`pause(5)`), con `CPUS=1` el único CPU solo puede conceder ~2 turnos a cada hijo entre los 3 competidores. Con `CPUS=3`, al haber 3 núcleos disponibles, cada hijo entra a ejecutarse casi de inmediato y recibe ~2.5× más despachos en el mismo lapso, reflejando la mayor tasa de progreso.
4. **¿Por qué el speedup observado (`2.52×`) es menor al ideal teórico (`3.00×`)?**
   - **Fracción secuencial (Ley de Amdahl):** la creación de los 3 hijos mediante `fork()`, la impresión en consola UART y el muestreo `psinfo()` del proceso padre se ejecutan secuencialmente.
   - **Granularidad discreta de `uptime()`:** el reloj de xv6 tiene resolución de `1` tick (~100 ms), introduciendo un error de cuantización de $\pm 1$ tick (en 9 ticks representa ~11%).
   - **Sobrecarga de sincronización y emulación SMP:** en `CPUS=3`, los 3 *harts* compiten por `spinlocks` compartidos (`p->lock` durante `scheduler()` y `get_psinfo()`, `kmem.lock` al reservar memoria en `fork()`), además del costo de emulación multi-hilo de QEMU TCG sobre la VM anfitriona.

---

### 5.4. Diferencia entre el planificador de xv6 y los algoritmos de planificación en tiempo real

Aunque xv6 es apropiativo, **no es un sistema operativo de tiempo real (RTOS)** y no ofrece garantías temporales determinísticas. Las diferencias fundamentales frente a algoritmos de tiempo real como **Rate Monotonic Scheduling (RMS)** o **Earliest Deadline First (EDF)** son:

| Criterio | Planificador de `xv6-riscv` | Planificadores en Tiempo Real (RMS / EDF / RTOS) |
|---|---|---|
| **Objetivo principal** | Equidad (*fairness*) y simplicidad educativa mediante Round Robin. | Cumplimiento estricto de plazos temporales (**deadlines**), especialmente en *Hard Real-Time*. |
| **Prioridades y plazos** | Sin prioridades ni *deadlines*; todos los procesos `RUNNABLE` son equivalentes en `proc[]` (`kernel/proc.c:448`). | Asigna prioridades estáticas según período (**RMS**: menor período = mayor prioridad) o dinámicas según cercanía de vencimiento (**EDF**: *deadline* más próximo primero). |
| **Determinismo y acotamiento (WCET)** | El tiempo de respuesta depende del número de procesos activos ($O(\text{NPROC})$ en `scheduler()`) y del *quantum* fijo (~100 ms en `clockintr()`), sin cota garantizada de latencia. | Garantiza latencia de despacho acotada ($O(1)$ con mapas de bits o colas de prioridad) y pruebas matemáticas de planificabilidad (ej. cota de utilización de Liu & Layland $U \le n(2^{1/n}-1)$ en RMS o $U \le 1$ en EDF). |
| **Inversión de prioridades** | No existe concepto de prioridad ni protocolos de mitigación; los procesos bloqueados en `sleeplock` o compitiendo por `spinlock` esperan sin herencia. | Implementa protocolos como **Herencia de Prioridad (*Priority Inheritance*)** o **Techo de Prioridad (*Priority Ceiling*)** para impedir bloqueos indefinidos de tareas críticas. |
| **Apropiación y latencia de interrupción** | Las interrupciones se deshabilitan (`push_off()` / `intr_off()`) durante toda sección crítica con `spinlock` (`kernel/spinlock.c`) y la apropiación ocurre solo al *tick* (~100 ms) o `yield()`. | Secciones no apropiativas extremadamente cortas y acotadas, interrupciones anidadas por prioridad y apropiación inmediata al activarse una tarea de mayor prioridad o plazo más cercano. |

---

## 6. Conclusiones y Verificación de DoD (`TSK-02.5`)

- [x] Se ejecutaron **3 repeticiones reproducibles** en `make qemu CPUS=1` (`22, 23, 23` ticks; promedio `22.67`) y **3 repeticiones** en `make qemu CPUS=3` (`9, 9, 9` ticks; promedio `9.00`).
- [x] Se archivaron las **4 capturas reales de terminal** en `docs/evidencias/` mostrando `psinfo`, procesos en ejecución simultánea (`1 RUNNING` vs `3 RUNNING`), despachos crecientes y tiempos en ticks.
- [x] Se respondieron las **4 preguntas teóricas obligatorias** con sustento directo en `kernel/proc.h`, `kernel/proc.c` y `kernel/trap.c`.
