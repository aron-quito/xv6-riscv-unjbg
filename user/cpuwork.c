// Programa de experimentacion cpuwork (Entregable 2 - Procesos y Planificacion).
// Crea multiples procesos hijos con carga intensiva comparable de CPU,
// inspecciona sus estados y despachos via psinfo() mientras se ejecutan,
// mide el tiempo total en ticks con uptime() y recolecta todos los hijos.

#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

#define DEFAULT_WORKERS 3
#define MAX_WORKERS     16
#define DEFAULT_ITERS   600000000UL
#define SNAPSHOT_TICKS  5

// Estados de proceso definidos en enum procstate (kernel/proc.h).
static const char *
procstate_name(int state)
{
  static const char *names[] = {
    "UNUSED", "USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE",
  };

  if (state >= 0 && state < (int)(sizeof(names) / sizeof(names[0])))
    return names[state];
  return "UNKNOWN";
}

// Imprime una cadena alineada a la izquierda con relleno de espacios.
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

// Imprime un entero alineado a la izquierda con relleno de espacios.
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

// Carga intensiva deterministica de CPU protegida con volatile para evitar
// eliminacion de codigo muerto bajo optimizacion (-O).
static uint64
burn_cpu(uint64 iters)
{
  volatile uint64 acc = 1;
  uint64 i;

  for (i = 0; i < iters; i++) {
    acc = (acc * 1103515245UL + 12345UL) ^ (i + 1);
  }
  return acc;
}

// Arreglo estatico en BSS para no saturar la pila de 1 pagina del proceso.
static struct procinfo table[NPROC];

static void
print_psinfo_snapshot(void)
{
  int count;
  int i;

  count = psinfo(table, NPROC);
  if (count < 0) {
    fprintf(2, "cpuwork: error al invocar psinfo()\n");
    return;
  }

  printf("Instantanea de procesos activos (psinfo):\n");
  print_padded_str("PID", 5);
  print_padded_str("NOMBRE", 12);
  print_padded_str("ESTADO", 10);
  printf("DESPACHOS\n");

  for (i = 0; i < count; i++) {
    print_padded_int(table[i].pid, 5);
    print_padded_str(table[i].name, 12);
    print_padded_str(procstate_name(table[i].state), 10);
    printf("%lu\n", table[i].dispatches);
  }
}

int
main(int argc, char *argv[])
{
  int nworkers = DEFAULT_WORKERS;
  uint64 iters = DEFAULT_ITERS;
  int created = 0;
  int i;
  int t0, t1;

  if (argc > 3) {
    fprintf(2, "Uso: cpuwork [hijos] [iteraciones_millones]\n");
    exit(1);
  }
  if (argc >= 2) {
    nworkers = atoi(argv[1]);
    if (nworkers < 1 || nworkers > MAX_WORKERS) {
      fprintf(2, "cpuwork: numero de hijos invalido (1..%d)\n", MAX_WORKERS);
      exit(1);
    }
  }
  if (argc == 3) {
    int millions = atoi(argv[2]);
    if (millions < 1 || millions > 2000) {
      fprintf(2, "cpuwork: iteraciones invalidas (1..2000 millones)\n");
      exit(1);
    }
    iters = (uint64)millions * 1000000UL;
  }

  printf("CPUWORK: iniciando %d hijos (%lu iteraciones c/u)\n", nworkers,
         iters);
  t0 = uptime();

  for (i = 0; i < nworkers; i++) {
    int pid = fork();
    if (pid < 0) {
      fprintf(2, "cpuwork: error en fork() en hijo %d\n", i + 1);
      while (created > 0) {
        wait(0);
        created--;
      }
      exit(1);
    }
    if (pid == 0) {
      volatile uint64 sink = burn_cpu(iters);
      (void)sink;
      exit(0);
    }
    created++;
  }

  // Esperar brevemente mientras los hijos ejecutan para capturar sus
  // estados (RUNNING/RUNNABLE) y despachos antes de que finalicen.
  pause(SNAPSHOT_TICKS);
  print_psinfo_snapshot();

  // Recolectar todos los hijos creados para evitar procesos zombis.
  for (i = 0; i < created; i++) {
    wait(0);
  }

  t1 = uptime();
  printf("Resumen cpuwork:\n");
  printf("Hijos completados : %d\n", created);
  printf("Ticks inicio      : %d\n", t0);
  printf("Ticks fin         : %d\n", t1);
  printf("Ticks totales     : %d\n", t1 - t0);

  exit(0);
}
