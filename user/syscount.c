// Comando opcional syscount (Milestone M6 / TSK-06.1 - Extension Opcional).
// Consulta el contador global de invocaciones de llamadas al sistema del nucleo
// mediante la syscall syscount() y muestra estadisticas por syscall.
// Uso:
//   syscount      -> muestra syscalls con invocaciones > 0
//   syscount -a   -> muestra todas las syscalls registradas (1..25)
//   syscount -t   -> ejecuta autoprueba funcional y negativa de seguridad

#include "kernel/types.h"
#include "kernel/syscall.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

static const char *syscall_names[NSYSCALLS] = {
  // clang-format off
  [SYS_fork]     = "fork",
  [SYS_exit]     = "exit",
  [SYS_wait]     = "wait",
  [SYS_pipe]     = "pipe",
  [SYS_read]     = "read",
  [SYS_kill]     = "kill",
  [SYS_exec]     = "exec",
  [SYS_fstat]    = "fstat",
  [SYS_chdir]    = "chdir",
  [SYS_dup]      = "dup",
  [SYS_getpid]   = "getpid",
  [SYS_sbrk]     = "sbrk",
  [SYS_pause]    = "pause",
  [SYS_uptime]   = "uptime",
  [SYS_open]     = "open",
  [SYS_write]    = "write",
  [SYS_mknod]    = "mknod",
  [SYS_unlink]   = "unlink",
  [SYS_link]     = "link",
  [SYS_mkdir]    = "mkdir",
  [SYS_close]    = "close",
  [SYS_sync]     = "sync",
  [SYS_meminfo]  = "meminfo",
  [SYS_psinfo]   = "psinfo",
  [SYS_syscount] = "syscount",
  // clang-format on
};

static void
print_padded_str(const char *s, int width)
{
  int len = strlen(s);
  int pad = width - len;

  printf("%s", s);
  if (pad < 1)
    pad = 1;
  while (pad-- > 0)
    printf(" ");
}

static void
print_padded_int(int val, int width)
{
  int len = 0;
  int tmp = val;
  int pad;

  if (tmp <= 0) {
    len = 1;
    tmp = -tmp;
  }
  while (tmp > 0) {
    len++;
    tmp /= 10;
  }

  printf("%d", val);
  pad = width - len;
  if (pad < 1)
    pad = 1;
  while (pad-- > 0)
    printf(" ");
}

// Almacenamiento estatico en BSS para no consumir la pila de 1 pagina.
static struct syscount_info stats_a;
static struct syscount_info stats_b;

static int
run_selftest(void)
{
  char *top = sbrk(0);
  int ok = 1;

  printf("=== SYSCOUNT SELF-TEST (Seguridad y Consistencia) ===\n");

  if (syscount((struct syscount_info *)0) == -1) {
    printf("[01] PASS - syscount(0) [puntero nulo] -> -1\n");
  } else {
    printf("[01] FAIL - syscount(0)\n");
    ok = 0;
  }

  if (syscount((struct syscount_info *)0xffffffffffffffffULL) == -1) {
    printf("[02] PASS - syscount(0xffffffffffffffff) [addr kernel] -> -1\n");
  } else {
    printf("[02] FAIL - syscount(0xffffffffffffffff)\n");
    ok = 0;
  }

  if (syscount((struct syscount_info *)run_selftest) == -1) {
    printf("[03] PASS - syscount(texto RO) [solo lectura] -> -1\n");
  } else {
    printf("[03] FAIL - syscount(texto RO)\n");
    ok = 0;
  }

  if (syscount((struct syscount_info *)(top - 4)) == -1) {
    printf("[04] PASS - syscount(sbrk(0)-4) [bufer truncado] -> -1\n");
  } else {
    printf("[04] FAIL - syscount(sbrk(0)-4)\n");
    ok = 0;
  }

  if (syscount(&stats_a) == 0 && getpid() > 0 && syscount(&stats_b) == 0 &&
      stats_b.counts[SYS_getpid] >= stats_a.counts[SYS_getpid] + 1 &&
      stats_b.counts[SYS_syscount] >= stats_a.counts[SYS_syscount] + 1 &&
      stats_b.total > stats_a.total) {
    printf("[05] PASS - Incremento monotonico (getpid: %lu -> %lu, total: "
           "%lu -> %lu)\n",
           stats_a.counts[SYS_getpid], stats_b.counts[SYS_getpid],
           stats_a.total, stats_b.total);
  } else {
    printf("[05] FAIL - Incremento monotonico\n");
    ok = 0;
  }

  printf("RESUMEN SYSCOUNT-TEST: %s\n",
         ok ? "5/5 PASS (0 errores, 0 panic)" : "ERROR");
  return ok ? 0 : 1;
}

int
main(int argc, char *argv[])
{
  int show_all = 0;
  int i;
  int shown = 0;

  if (argc > 2) {
    fprintf(2, "Uso: syscount [-a | -t]\n");
    exit(1);
  }
  if (argc == 2) {
    if (strcmp(argv[1], "-a") == 0) {
      show_all = 1;
    } else if (strcmp(argv[1], "-t") == 0) {
      exit(run_selftest());
    } else {
      fprintf(2, "Uso: syscount [-a | -t]\n");
      exit(1);
    }
  }

  if (syscount(&stats_a) < 0) {
    fprintf(2, "syscount: error al consultar estadisticas de syscalls\n");
    exit(1);
  }

  printf("ESTADISTICAS DE LLAMADAS AL SISTEMA (Extension Opcional M6)\n");
  print_padded_str("NUM", 5);
  print_padded_str("SYSCALL", 12);
  printf("INVOCACIONES\n");

  for (i = 1; i < NSYSCALLS; i++) {
    if (!syscall_names[i])
      continue;
    if (!show_all && stats_a.counts[i] == 0)
      continue;
    print_padded_int(i, 5);
    print_padded_str(syscall_names[i], 12);
    printf("%lu\n", stats_a.counts[i]);
    shown++;
  }

  printf("Syscalls listadas  : %d\n", shown);
  printf("Total invocaciones : %lu\n", stats_a.total);
  exit(0);
}
