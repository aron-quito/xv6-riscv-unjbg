## Resumen
<!-- Descripción breve y clara de qué cambia este PR y por qué -->

## Trazabilidad
- **Entregable / Milestone:** <!-- Ej: M1 — Entregable 1: Gestión e Inspección de Memoria -->
- **Issue relacionado:** Closes #<!-- numero-de-issue -->
- **Caso(s) de uso:** <!-- Ej: CU-02, CU-03 -->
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

## Checklist obligatorio antes de merge a `main`
- [ ] Rama creada desde `main` y actualizada con `origin/main` sin conflictos
- [ ] Commits siguen *Conventional Commits* con identidad Git correcta (`user.name`/`user.email`)
- [ ] Sin archivos temporales ni binarios generados (`*.o`, `fs.img`, `kernel/kernel`, `user/_*`)
- [ ] Formato validado: `make fmt && git diff --exit-code` (cumple `.clang-format` y `.editorconfig`)
- [ ] Compila limpio con `make clean && make kernel/kernel fs.img` (cero warnings bajo `-Wall -Werror`)
- [ ] Pruebas funcionales del entregable ejecutadas en `make qemu` (incluyendo `CPUS=1` y `CPUS=3` si aplica)
- [ ] Sin regresiones en comandos originales ni en `./test-xv6.py usertests` y `./test-xv6.py crash`
- [ ] Si toca `kernel/`: parámetros validados, solo `copyout`/`copyin`, `spinlock` liberados en todos los caminos, sin `panic` ante entradas inválidas
- [ ] Documentación / evidencias actualizadas según corresponda
