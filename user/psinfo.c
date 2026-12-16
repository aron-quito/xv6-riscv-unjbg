// Comando de usuario psinfo (Entregable 2 - Procesos y Planificacion).
// Consulta la tabla de procesos activos del nucleo mediante la syscall
// psinfo() e imprime PID, nombre, estado y contador de despachos.

#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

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

// Arreglo estatico en BSS para no consumir la pila de 1 pagina del proceso.
static struct procinfo table[NPROC];

int
main(int argc, char *argv[])
{
  int count;
  int i;

  if (argc > 1) {
    fprintf(2, "Uso: psinfo\n");
    exit(1);
  }

  count = psinfo(table, NPROC);
  if (count < 0) {
    fprintf(2, "psinfo: error al consultar tabla de procesos\n");
    exit(1);
  }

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

  exit(0);
}
