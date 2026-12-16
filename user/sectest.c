// Suite de pruebas de seguridad sectest (Entregable 4A - Seguridad y Proteccion).
// Verifica que las syscalls meminfo() y psinfo() validen parametros, utilicen
// copyout() de forma segura, respeten los limites del espacio de usuario y
// retornen -1 sin provocar kernel panic ni fugas de spinlocks.

#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

#define CANARY_VALUE 0xdeadbeefcafebabeULL

// Arreglo en BSS para evitar saturar la pila de 1 pagina del proceso.
static struct procinfo ok_procs[NPROC];

static int passed = 0;
static int failed = 0;

static void
check(int id, const char *desc, int cond)
{
  if (cond) {
    printf("[%s%d] PASS - %s\n", id < 10 ? "0" : "", id, desc);
    passed++;
  } else {
    printf("[%s%d] FAIL - %s\n", id < 10 ? "0" : "", id, desc);
    failed++;
  }
}

int
main(int argc, char *argv[])
{
  struct meminfo ok_mem;
  struct {
    struct procinfo one;
    uint64 canary;
  } guard;
  char *top;
  int r, i;
  int found_init = 0, found_sh = 0, found_self = 0;

  (void)argc;
  (void)argv;

  printf("=== SECTEST: Validacion de seguridad (meminfo y psinfo) ===\n");

  top = sbrk(0);

  // --- Pruebas negativas sobre meminfo() ---
  check(1, "meminfo(0) [puntero nulo] -> -1",
        meminfo((struct meminfo *)0) == -1);

  check(2, "meminfo(0xffffffffffffffff) [addr invalida/kernel] -> -1",
        meminfo((struct meminfo *)0xffffffffffffffffULL) == -1);

  check(3, "meminfo(0x80000000) [addr fisica kernel] -> -1",
        meminfo((struct meminfo *)0x80000000ULL) == -1);

  check(4, "meminfo(main) [pagina texto solo lectura] -> -1",
        meminfo((struct meminfo *)main) == -1);

  check(5, "meminfo(sbrk(0)-4) [bufer truncado fuera de p->sz] -> -1",
        meminfo((struct meminfo *)(top - 4)) == -1);

  // --- Pruebas negativas y de limites sobre psinfo() ---
  check(6, "psinfo(0, 10) [puntero nulo] -> -1",
        psinfo((struct procinfo *)0, 10) == -1);

  check(7, "psinfo(0xdeadbeef0000, 10) [addr no mapeada] -> -1",
        psinfo((struct procinfo *)0xdeadbeef0000ULL, 10) == -1);

  check(8, "psinfo(0xfffffffffffffff0, 10) [overflow addr] -> -1",
        psinfo((struct procinfo *)0xfffffffffffffff0ULL, 10) == -1);

  check(9, "psinfo(main, 10) [pagina texto solo lectura] -> -1",
        psinfo((struct procinfo *)main, 10) == -1);

  check(10, "psinfo(buf, 0) [tamano nulo] -> -1", psinfo(ok_procs, 0) == -1);

  check(11, "psinfo(buf, -5) [tamano negativo] -> -1",
        psinfo(ok_procs, -5) == -1);

  check(12, "psinfo(sbrk(0)-4, 1) [bufer truncado fuera de p->sz] -> -1",
        psinfo((struct procinfo *)(top - 4), 1) == -1);

  guard.canary = CANARY_VALUE;
  r = psinfo(&guard.one, 1);
  check(13, "psinfo(small_buf, 1) [1 slot sin desbordamiento]",
        r == 1 && guard.canary == CANARY_VALUE && guard.one.pid > 0);

  // --- Verificacion de salud post-ataque (sin panic ni locks retenidos) ---
  r = meminfo(&ok_mem);
  check(14, "Integridad post-ataque: meminfo(&ok) valido",
        r == 0 && ok_mem.page_size == 4096 && ok_mem.free_pages > 0 &&
          ok_mem.free_bytes == ok_mem.free_pages * 4096 && ok_mem.proc_sz > 0);

  r = psinfo(ok_procs, NPROC);
  for (i = 0; i < r; i++) {
    if (strcmp(ok_procs[i].name, "init") == 0 && ok_procs[i].dispatches >= 1)
      found_init = 1;
    if (strcmp(ok_procs[i].name, "sh") == 0 && ok_procs[i].dispatches >= 1)
      found_sh = 1;
    if (ok_procs[i].pid == getpid() && ok_procs[i].dispatches >= 1)
      found_self = 1;
  }
  check(15, "Integridad post-ataque: psinfo(buf, NPROC) valido",
        r >= 3 && found_init && found_sh && found_self);

  printf("RESUMEN SECTEST: %d/%d PASS (%d errores, 0 panic)\n", passed,
         passed + failed, failed);

  exit(failed == 0 ? 0 : 1);
}
