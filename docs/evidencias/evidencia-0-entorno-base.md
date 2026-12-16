# Evidencia 0 — Validación de Entorno RISC-V, Compilación Base y Smoke Test (`TSK-00.1`)

## 1. Trazabilidad

- **Tarea:** `[TSK-00.1]` Validar entorno RISC-V + QEMU >= 7.2, compilación base y Evidencia 0
- **Milestone:** `M0 — Entry Gate y Contrato Base`
- **Caso de Uso:** `CU-01` — Preparación de entorno, compilación y arranque base de xv6
- **Rama Git:** `chore/01-env-verification-evidence`
- **Responsable de ejecución:** Luis Fernando Condori Caljaro (`@lfcondoric`)
- **Commit base oficial de `mit-pdos/xv6-riscv`:** `fa2ddcb7ca87a77af579380a6eafd5aff163b44f` (`usertests: bound the zero-length pipe read regression test`)

---

## 2. Verificación del Entorno y Toolchain

Entorno validado: **Ubuntu 26.04.1 LTS (Resolute Raccoon, `aarch64`)**.

| Herramienta / Verificación | Comando | Resultado observado | Estado |
|---|---|---|---|
| Git | `git --version` | `git version 2.53.0` | OK |
| Compilador cruzado RISC-V | `riscv64-linux-gnu-gcc --version` | `riscv64-linux-gnu-gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0` | OK |
| Emulador QEMU RISC-V (`>= 7.2`) | `qemu-system-riscv64 --version` | `QEMU emulator version 10.2.1 (Debian 1:10.2.1+ds-1ubuntu3.4)` | OK |
| Chequeo de versión en Makefile | `make check-qemu-version` | Exit code `0` (`10.2 >= 7.2`) | OK |
| Depurador multiarquitectura | `gdb-multiarch --version` | `GNU gdb (Ubuntu 17.1-2ubuntu1) 17.1` | OK |
| Formateador C | `clang-format --version` | `Ubuntu clang-format version 21.1.8 (6ubuntu1)` | OK |
| Calculadora `bc` | `bc --version` | `bc 1.07.1` | OK |
| Commit base oficial xv6 | `git log --oneline fa2ddcb7ca87a77af579380a6eafd5aff163b44f -n 1` | `fa2ddcb usertests: bound the zero-length pipe read regression test` | OK |

---

## 3. Verificación de Formato y Compilación Limpia

```bash
make fmt && git diff --exit-code
make clean && make kernel/kernel fs.img
```

- **Formato (`clang-format`):** Exit code `0`, sin diferencias respecto a `.clang-format`.
- **Compilación (`-Wall -Werror`):** Exit code `0`, cero errores y cero advertencias.
- **Imagen de disco (`fs.img`):** Generada correctamente con `mkfs/mkfs` (`nmeta 47 ... blocks 1953 total 2000`, `balloc: first 990 blocks have been allocated`).

---

## 4. Evidencia 0 — Arranque en QEMU y Smoke Test (`CU-01`)

### Capturas reales de ejecución en terminal

1. **Arranque de `xv6-riscv` en QEMU y ejecución inicial (`ls`):**

   ![Evidencia 0 (1/4) — Arranque de xv6-riscv y listado inicial](evidencia-0-01-boot-ls.png)

2. **Salida de `echo Hola XV6` e inicio de `cat README`:**

   ![Evidencia 0 (2/4) — Salida de echo Hola XV6 y cat README](evidencia-0-02-echo-cat-readme.png)

3. **Cierre de `cat README` y retorno al shell:**

   ![Evidencia 0 (3/4) — Fin de cat README y prompt del shell](evidencia-0-03-readme-fin.png)

4. **Verificación de `mkdir` y segundo `ls` mostrando `pruebas` (`1 24 32`) y `PRUEBAS` (`1 25 32`):**

   ![Evidencia 0 (4/4) — Creación de directorio y verificación con ls](evidencia-0-04-mkdir-ls.png)

### Transcripción íntegra de la sesión (`make qemu`, `CPUS=3`)

Comandos obligatorios ejecutados dentro del shell `$` de xv6: `ls`, `echo Hola XV6`, `cat README`, `mkdir pruebas`, `ls`.

```text
qemu-system-riscv64 -machine virt -bios none -kernel kernel/kernel -m 128M -smp 3 -nographic -global virtio-mmio.force-legacy=false -drive file=fs.img,if=none,format=raw,id=x0 -device virtio-blk-device,drive=x0,bus=virtio-mmio-bus.0

xv6 kernel is booting

hart 1 starting
hart 2 starting
init: starting sh
$ ls
.              1 1 1024
..             1 1 1024
README         2 2 2441
cat            2 3 36760
echo           2 4 35624
forktest       2 5 18168
grep           2 6 44216
init           2 7 36008
kill           2 8 35544
ln             2 9 35336
ls             2 10 42912
mkdir          2 11 35600
rm             2 12 35584
sh             2 13 58312
stressfs       2 14 36448
usertests      2 15 213544
grind          2 16 51856
wc             2 17 37760
zombie         2 18 34880
logstress      2 19 37592
forphan        2 20 36384
dorphan        2 21 35832
sync           2 22 34976
console        3 23 0
$ echo Hola XV6
Hola XV6
$ cat README
xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix
Version 6 (v6).  xv6 loosely follows the structure and style of v6,
but is implemented for a modern RISC-V multiprocessor using ANSI C.

ACKNOWLEDGMENTS

xv6 is inspired by John Lions's Commentary on UNIX 6th Edition (Peer
to Peer Communications; ISBN: 1-57398-013-7; 1st edition (June 14,
2000)).  See also https://pdos.csail.mit.edu/6.1810/, which provides
pointers to on-line resources for v6.

The following people have made contributions: Russ Cox (context switching,
locking), Cliff Frey (MP), Xiao Yu (MP), Nickolai Zeldovich, and Austin
Clements.

We are also grateful for the bug reports and patches contributed by
Abhinavpatel00, Takahiro Aoyagi, Marcelo Arroyo, Hirbod Behnam, Silas
Boyd-Wickizer, Anton Burtsev, carlclone, Ian Chen, clivezeng, Dan
Cross, Cody Cutler, Mike CAT, Tej Chajed, Asami Doi,Wenyang Duan,
echtwerner, eyalz800, Nelson Elhage, Saar Ettinger, Alice Ferrazzi,
Nathaniel Filardo, flespark, Peter Froehlich, Yakir Goaron, Shivam
Handa, Matt Harvey, Bryan Henry, jaichenhengjie, Jim Huang, Matúš
Jókay, John Jolly, Alexander Kapshuk, Anders Kaseorg, kehao95,
Wolfgang Keller, Jungwoo Kim, Jonathan Kimmitt, Eddie Kohler, Vadim
Kolontsov, Austin Liew, Bruce Lowekamp, l0stman, Pavan Maddamsetti,
Imbar Marinescu, Yandong Mao, Matan Shabtay, Hitoshi Mitake, Carmi
Merimovich, mes900903, Mark Morrissey, mtasm, Joel Nider, Hayato Ohhashi,
OptimisticSide, papparapa, phosphagos, Harry Porter, Greg Price, Zheng
qhuo, Quancheng, RayAndrew, Jude Rich, segfault, Ayan Shafqat, Eldar
Sehayek, Yongming Shen, Fumiya Shigemitsu, snoire, Taojie, Cam Tenny,
tyfkda, Warren Toomey, Stephen Tu, Alissa Tung, Rafael Ubal, unicornx,
Amane Uehara, Pablo Ventura, Luc Videau, Xi Wang, WaheedHafez, Keiichi
Watanabe, Lucas Wolf, Nicolas Wolovick, wxdao, Grant Wu, x653, Andy
Zhang, Jindong Zhang, Icenowy Zheng, ZhUyU1997, and Zou Chang Wei.

ERROR REPORTS

Please send errors and suggestions to Frans Kaashoek and Robert Morris
(kaashoek,rtm@mit.edu).  The main purpose of xv6 is as a teaching
operating system for MIT's 6.1810, so we are more interested in
simplifications and clarifications than new features.

BUILDING AND RUNNING XV6

You will need a RISC-V "newlib" tool chain from
https://github.com/riscv/riscv-gnu-toolchain, and qemu compiled for
riscv64-softmmu.  Once they are installed, and in your shell
search path, you can run "make qemu".
$ mkdir pruebas
$ ls
.              1 1 1024
..             1 1 1024
README         2 2 2441
cat            2 3 36760
echo           2 4 35624
forktest       2 5 18168
grep           2 6 44216
init           2 7 36008
kill           2 8 35544
ln             2 9 35336
ls             2 10 42912
mkdir          2 11 35600
rm             2 12 35584
sh             2 13 58312
stressfs       2 14 36448
usertests      2 15 213544
grind          2 16 51856
wc             2 17 37760
zombie         2 18 34880
logstress      2 19 37592
forphan        2 20 36384
dorphan        2 21 35832
sync           2 22 34976
console        3 23 0
pruebas        1 24 32
$
```

Se confirma que los 5 comandos smoke funcionan correctamente y que el directorio `pruebas` (tipo `1`, inodo `24`, tamaño `32` bytes) aparece en el segundo `ls`.

---

## 5. Suites Automáticas y Regresión Base

| Suite | Comando | Resultado |
|---|---|---|
| Suite progresiva U02 (`CPUS=1` y `CPUS=3`) | `python3 scripts/test-u02.py --cpus 1,3` | `[PASS] base-smoke (CPUS=1)` y `[PASS] base-smoke (CPUS=3)` |
| Regresión rápida MIT (`usertests -q`) | `./test-xv6.py -q usertests` | `ALL TESTS PASSED` (exit code `0`) |
| Recuperación ante fallos (`crash`) | `./test-xv6.py crash` | 3/3 pruebas (`log recovery` y `orphaned file recovery`) `OK` (exit code `0`) |

---

## 6. Criterios de Aceptación (`TSK-00.1`)

- [x] `make check-qemu-version` termina con exit code `0` (`QEMU 10.2.1 >= 7.2`).
- [x] `make clean && make kernel/kernel fs.img` compila sin errores ni warnings bajo `-Wall -Werror`.
- [x] Dentro de `make qemu`, los 5 comandos smoke (`ls`, `echo Hola XV6`, `cat README`, `mkdir pruebas`, `ls`) funcionan y `pruebas` aparece en el segundo `ls`.
- [x] Capturas reales de **Evidencia 0** archivadas en `docs/evidencias/` (`evidencia-0-01-boot-ls.png`, `evidencia-0-02-echo-cat-readme.png`, `evidencia-0-03-readme-fin.png`, `evidencia-0-04-mkdir-ls.png`) y hash base `fa2ddcb7ca87a77af579380a6eafd5aff163b44f` documentado.
