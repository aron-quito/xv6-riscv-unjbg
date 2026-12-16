# Evidencia E3 — Suite de 6 Pruebas Funcionales de `fileinfo` (`TSK-03.2`)

## 1. Trazabilidad

- **Tarea:** `[TSK-03.2]` Ejecutar suite de 6 pruebas funcionales de `fileinfo` y capturar evidencias
- **Issue Linear:** `SYS-81`
- **Milestone:** `M3 — Entregable 3: Archivos y E/S`
- **Caso de Uso:** `CU-06` — Inspección de metadatos de archivo con `fileinfo`
- **Rama Git:** `test/15-fileinfo-evidences`
- **Responsable:** Johan Anibal Mamani Catacora (`@jsondev999`)
- **Implementación base verificada:** [`user/fileinfo.c`](../../user/fileinfo.c) y [`user/sh.c`](../../user/sh.c) ([PR #8](https://github.com/aron-quito/xv6-riscv-unjbg/pull/8))

---

## 2. Resumen de las 6 Pruebas Funcionales Obligatorias

Ejecutadas dentro del shell `$` de `xv6-riscv` en `make qemu` (`CPUS=3`):

| # | Operación ejecutada | Resultado observado | Estado |
|---|---|---|---|
| 1 | `echo Sistemas Operativo > datos.txt` + `fileinfo datos.txt` | `Tipo : Archivo regular`, `Inodo : 25`, `Tamano : 19 bytes`, `Enlaces : 1`, `Tamano de bloque : 1024 bytes`, `Bloques de datos : 1 (estimado)` | **PASS** |
| 2 | `echo Unidad II >> datos.txt` + `fileinfo datos.txt` | `Inodo : 25`, `Tamano : 29 bytes` (`+10 bytes` anexados con `>>`), `Enlaces : 1`, `Bloques de datos : 1 (estimado)` | **PASS** |
| 3 | `ln datos.txt copia.txt` | Enlace físico creado correctamente apuntando al mismo inodo `25` | **PASS** |
| 4 | `fileinfo datos.txt` y `fileinfo copia.txt` | Ambos reportan `Inodo : 25`, `Tamano : 29 bytes` y `Enlaces : 2` | **PASS** |
| 5 | `rm copia.txt` + `fileinfo datos.txt` | Elimina el enlace `copia.txt`, preserva el archivo `datos.txt` (`Inodo : 25`, `Tamano : 29 bytes`) y reduce `Enlaces : 1` | **PASS** |
| 6 | `fileinfo inexistente.txt` | Imprime `fileinfo: no se puede abrir 'inexistente.txt'` en `stderr` (`exit(1)`), sin `panic` ni cuelgue | **PASS** |

---

## 3. Capturas Reales de Ejecución en `make qemu` (`CPUS=3`)

1. **Pruebas 1 y 2 — Creación de `datos.txt`, anexado con `>>` y verificación de variación de tamaño (`19 bytes` → `29 bytes`):**

   ![Evidencia E3 (1/2) — Creación, anexado con >> y variación de tamaño en fileinfo](evidencia-e3-01-fileinfo-crear-anexar.png)

2. **Pruebas 3, 4, 5 y 6 — Enlaces físicos (`ln`/`rm`), coincidencia de inodo (`25`), variación de `Enlaces` (`2` → `1`) y manejo de error en archivo inexistente:**

   ![Evidencia E3 (2/2) — Enlaces físicos (ln/rm), inodo compartido y manejo de archivo inexistente](evidencia-e3-02-fileinfo-enlaces-error.png)

---

## 4. Transcripción Íntegra de la Sesión (`make qemu`, `CPUS=3`)

```text
xv6 kernel is booting

hart 2 starting
hart 1 starting
init: starting sh
$ echo Sistemas Operativo > datos.txt
$ fileinfo datos.txt
Archivo          : datos.txt
Tipo             : Archivo regular
Inodo            : 25
Tamano           : 19 bytes
Enlaces          : 1
Tamano de bloque : 1024 bytes
Bloques de datos : 1 (estimado)
$ echo Unidad II >> datos.txt
$ fileinfo datos.txt
Archivo          : datos.txt
Tipo             : Archivo regular
Inodo            : 25
Tamano           : 29 bytes
Enlaces          : 1
Tamano de bloque : 1024 bytes
Bloques de datos : 1 (estimado)
$ ln datos.txt copia.txt
$ fileinfo datos.txt
Archivo          : datos.txt
Tipo             : Archivo regular
Inodo            : 25
Tamano           : 29 bytes
Enlaces          : 2
Tamano de bloque : 1024 bytes
Bloques de datos : 1 (estimado)
$ fileinfo copia.txt
Archivo          : copia.txt
Tipo             : Archivo regular
Inodo            : 25
Tamano           : 29 bytes
Enlaces          : 2
Tamano de bloque : 1024 bytes
Bloques de datos : 1 (estimado)
$ rm copia.txt
$ fileinfo datos.txt
Archivo          : datos.txt
Tipo             : Archivo regular
Inodo            : 25
Tamano           : 29 bytes
Enlaces          : 1
Tamano de bloque : 1024 bytes
Bloques de datos : 1 (estimado)
$ fileinfo inexistente.txt
fileinfo: no se puede abrir 'inexistente.txt'
$
```

---

## 5. Criterios de Aceptación (`TSK-03.2`)

- [x] Los 6 casos obligatorios de `fileinfo` ejecutados en `make qemu` y evidenciados con capturas claras y legibles en `docs/evidencias/`.
- [x] Variación de tamaño verificada tras anexar contenido con `>>` (`19 bytes` → `29 bytes`).
- [x] Coincidencia de inodo (`25`) y variación coherente del contador de enlaces físicos (`1` → `2` → `1`) comprobadas entre `datos.txt` y `copia.txt`.
- [x] Manejo de error ante archivo inexistente verificado limpiamente sin `panic` del núcleo.
