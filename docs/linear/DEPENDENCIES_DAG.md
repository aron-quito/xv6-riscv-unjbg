# Grafo de Dependencias para Linear (`Sysell` — `xv6-riscv UNJBG — SO U02`)

Este documento define el orden topológico exacto y todas las relaciones `blockedBy` / `blocks` que deben vincularse al cargar `issues_payload.json` en Linear.

- **Validación DAG:** Acíclico (0 ciclos verificados automáticamente).
- **Issues obligatorias:** 23 (47 h esfuerzo total, 20 h Ruta Crítica CPM) + 1 opcional (`TSK-06.1`).

## Tabla de Creación Topológica y Relaciones `blockedBy`

| Orden | Local ID | Milestone | Prioridad | Est. | Labels Clave | `blockedBy` (Linear) | `blocks` (Inversa) |
|---:|---|---|---:|---:|---|---|---|
| 1 | `TSK-00.1` | M0 | P1 Urgent | 2h | `devops`, `critical-path` | — | `TSK-00.3`, `TSK-03.1`, `TSK-03.3`, `TSK-04.2` |
| 2 | `TSK-00.2` | M0 | P2 High | 1h | `devops`, `xv6-docs`, `parallel-safe` | — | `TSK-00.3`, `TSK-03.1`, `TSK-03.3` |
| 3 | `TSK-00.3` | M0 | P1 Urgent | 1h | `xv6-kernel`, `critical-path` | `TSK-00.1`, `TSK-00.2` | `TSK-01.1`, `TSK-02.1` |
| 4 | `TSK-03.1` | M3 | P3 Medium | 2h | `xv6-user`, `parallel-safe` | `TSK-00.1`, `TSK-00.2` | `TSK-03.2` |
| 5 | `TSK-03.3` | M3 | P3 Medium | 3h | `xv6-user`, `qa`, `parallel-safe` | `TSK-00.1`, `TSK-00.2` | `TSK-03.4` |
| 6 | `TSK-04.2` | M4 | P3 Medium | 2h | `xv6-docs`, `parallel-safe` | `TSK-00.1` | `TSK-04.3` |
| 7 | `TSK-01.1` | M1 | P2 High | 2h | `xv6-kernel`, `parallel-safe` | `TSK-00.3` | `TSK-01.2` |
| 8 | `TSK-02.1` | M2 | P1 Urgent | 2h | `xv6-kernel`, `critical-path` | `TSK-00.3` | `TSK-02.2` |
| 9 | `TSK-03.2` | M3 | P3 Medium | 1h | `qa`, `parallel-safe` | `TSK-03.1` | `TSK-03.4` |
| 10 | `TSK-01.2` | M1 | P2 High | 2h | `xv6-kernel`, `xv6-security`, `parallel-safe` | `TSK-01.1` | `TSK-01.3`, `TSK-01.4`, `TSK-04.1` |
| 11 | `TSK-02.2` | M2 | P1 Urgent | 3h | `xv6-kernel`, `xv6-security`, `critical-path` | `TSK-02.1` | `TSK-02.3`, `TSK-02.4`, `TSK-04.1` |
| 12 | `TSK-03.4` | M3 | P3 Medium | 2h | `xv6-docs`, `parallel-safe` | `TSK-03.2`, `TSK-03.3` | `TSK-04.3` |
| 13 | `TSK-01.3` | M1 | P2 High | 2h | `xv6-user`, `parallel-safe` | `TSK-01.2` | `TSK-01.5` |
| 14 | `TSK-01.4` | M1 | P2 High | 2h | `xv6-user`, `qa`, `parallel-safe` | `TSK-01.2` | `TSK-01.5` |
| 15 | `TSK-02.3` | M2 | P1 Urgent | 2h | `xv6-user`, `critical-path` | `TSK-02.2` | `TSK-02.5` |
| 16 | `TSK-02.4` | M2 | P1 Urgent | 2h | `xv6-user`, `qa`, `critical-path` | `TSK-02.2` | `TSK-02.5` |
| 17 | `TSK-04.1` | M4 | P2 High | 3h | `xv6-security`, `qa`, `parallel-safe` | `TSK-01.2`, `TSK-02.2` | `TSK-04.3` |
| 18 | `TSK-01.5` | M1 | P2 High | 1h | `xv6-docs`, `parallel-safe` | `TSK-01.3`, `TSK-01.4` | `TSK-04.3` |
| 19 | `TSK-02.5` | M2 | P1 Urgent | 2h | `xv6-docs`, `critical-path` | `TSK-02.3`, `TSK-02.4` | `TSK-04.3` |
| 20 | `TSK-04.3` | M4 | P1 Urgent | 2h | `qa`, `devops`, `critical-path` | `TSK-01.5`, `TSK-02.5`, `TSK-03.4`, `TSK-04.1`, `TSK-04.2` | `TSK-05.1`, `TSK-05.2` |
| 21 | `TSK-05.1` | M5 | P2 High | 2h | `xv6-docs`, `parallel-safe` | `TSK-04.3` | `TSK-05.3` |
| 22 | `TSK-05.2` | M5 | P1 Urgent | 4h | `xv6-docs`, `critical-path` | `TSK-04.3` | `TSK-05.3` |
| 23 | `TSK-05.3` | M5 | P1 Urgent | 2h | `xv6-docs`, `critical-path` | `TSK-05.1`, `TSK-05.2` | — |
| 24 | `TSK-06.1` | M6 | P4 Low | 3h | `opcional`, `parallel-safe`, `xv6-kernel`, `xv6-user` | `TSK-04.3` | — |

## Verificación de Integridad para la Carga en Linear

1. **Paso 1:** Crear las 24 issues con `save_issue` respetando la columna `Orden` (1..24) y guardar el diccionario `localId -> SYS-xxx`.
2. **Paso 2:** Para las 22 issues que tienen `blockedBy` distinto de `—`, invocar `save_issue(id=SYS-id, blockedBy=[...])`.
3. **Verificación final:** Confirmar en la vista de proyecto de Linear que las 10 issues con label `critical-path` forman una cadena continua desde `TSK-00.1` hasta `TSK-05.3` sin saltos ni huérfanas.
