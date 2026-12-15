# Guía de Carga a Linear — Workspace `Sysell` (`xv6-riscv-unjbg`)

Esta carpeta contiene el paquete estructurado y validado para subir el **Proyecto**, **Labels**, **Milestones**, **Issues** y **Relaciones de Dependencia (`blockedBy` / `blocks`)** al workspace **Sysell** de Linear, siguiendo exactamente el mismo formato CPM utilizado previamente en `P-SYS-1` (`SYSELL Web v2.0`).

---

## 1. Datos del Workspace Destino (Verificados en Linear)

- **Workspace / Team:** `Sysell`
- **Team ID:** `12ed9fbc-d5a1-4b85-b4a4-f4d37b665897`
- **Team Key:** `SYS`
- **Proyecto a crear:** `xv6-riscv UNJBG — SO U02`
- **Estados disponibles en el equipo:** `Backlog`, `Todo`, `In Progress`, `Done`, `Canceled`, `Duplicate`
- **Labels ya existentes en `Sysell` que se reutilizan:**
  - `task` (`9f5685bd-7be3-4ee5-8bd3-b5b8167e6f59`) — Tarea técnica del backlog CPM
  - `critical-path` (`bdffda87-03c8-4065-80ea-6463dfc5b737`) — Ruta Crítica CPM (Holgura = 0h)
  - `parallel-safe` (`c67caf0b-c632-46f7-a14a-9d90e5b3c420` / nombre `parallel-safe`) — Carril paralelo con holgura (> 0h)
  - `qa` (`e6b69db1-1faf-4ed3-b6b8-b9680b5d3f31`) — Pruebas y validación
  - `devops` (`383415da-11dd-4bd9-90f5-570cef46da6e`) — Entorno, CI/CD, GitHub
  - `impediment` (`6f5e7124-2c4a-4490-95c8-a5b33fffeee9`) — Bloqueo técnico > 2h
- **Labels nuevas específicas de xv6 a crear** (definidas en `project_and_milestones.json`):
  - `xv6-kernel`, `xv6-user`, `xv6-docs`, `xv6-security`, `E1-memoria`, `E2-procesos`, `E3-archivos-io`, `E4-seguridad-dist`, `U02-cierre`, `opcional`

---

## 2. Archivos del Paquete

| Archivo | Propósito |
|---|---|
| `project_and_milestones.json` | Definición del proyecto en `Sysell`, labels nuevas a crear y los 7 Milestones (`M0`–`M6`). |
| `issues_payload.json` | Las 24 Issues (`TSK-00.1` a `TSK-06.1`) con título, descripción en formato CPM `Sysell`, prioridad, estimación, labels, milestone, rama Git sugerida y dependencias (`blockedByLocalIds` / `blocksLocalIds`). |
| `DEPENDENCIES_DAG.md` | Tabla de dependencias exactas, orden topológico de creación y verificación de 0 ciclos. |

---

## 3. Procedimiento de Carga Ordenada a Linear (MCP o API)

Para garantizar que ninguna relación `blockedBy` quede rota, la carga se ejecuta en **5 pasos estrictos**:

1. **Crear Proyecto (`save_project`):**
   - Leer `project` desde `project_and_milestones.json` y crearlo en `teams: ["Sysell"]`. Guardar el `projectId` retornado.
2. **Crear Labels faltantes (`create_issue_label`):**
   - Iterar sobre `newLabels` en `project_and_milestones.json` dentro del team `Sysell` (omitir si ya existen por nombre).
3. **Crear Milestones (`save_milestone`):**
   - Iterar sobre `milestones` (`M0` a `M6`) pasando `project: <projectId>`, `name` y `description`.
4. **Paso 1 de Issues — Creación (`save_issue`):**
   - Iterar sobre `issues_payload.json` en orden `cpmOrder` (`1..24`), llamando `save_issue` con:
     - `team: "Sysell"`
     - `project: <projectId>`
     - `milestone: <milestoneName>`
     - `title`, `description`, `priority`, `estimate`, `labels`, `state: "Todo"` (o `"Backlog"` para `TSK-06.1`)
   - Guardar en un mapa local `localId -> linearIdentifier` (ej. `TSK-00.1 -> SYS-80`).
5. **Paso 2 de Issues — Vinculación de Dependencias (`save_issue` actualización):**
   - Para cada issue con `blockedByLocalIds` no vacío, traducir cada `localId` a su identificador real `SYS-xxx` y llamar `save_issue(id: <SYS-issue>, blockedBy: [<SYS-blocker-1>, ...])`.
   - *(Linear crea automáticamente la relación inversa `blocks`, dejando el grafo completo sincronizado).*

---

## 4. Reglas de Mapeo de Prioridades y Estados

| Prioridad Linear | Valor numérico | Criterio en este proyecto |
|---|---:|---|
| Urgent | `1` | Issues en **Ruta Crítica** (`Holgura = 0h`, label `critical-path`) |
| High | `2` | Issues en carril paralelo con holgura baja (`1h–3h`) |
| Medium | `3` | Issues en carril paralelo con holgura amplia (`>= 5h`) |
| Low | `4` | Extensión opcional (`M6` / `TSK-06.1`) |
