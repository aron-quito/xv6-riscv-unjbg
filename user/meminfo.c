// Comando de usuario meminfo (Entregable 1 - Gestion de Memoria).
// Consulta dinamicamente al nucleo el estado de la memoria fisica libre
// y del espacio de memoria virtual del proceso actual mediante meminfo().

#include "kernel/types.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct meminfo info;

  if (argc > 1) {
    fprintf(2, "Uso: meminfo\n");
    exit(1);
  }

  if (meminfo(&info) < 0) {
    fprintf(2, "meminfo: error al consultar memoria del nucleo\n");
    exit(1);
  }

  printf("INFORMACION DE MEMORIA\n");
  printf("Tamano de pagina     : %lu bytes\n", info.page_size);
  printf("Marcos libres        : %lu\n", info.free_pages);
  printf("Memoria fisica libre : %lu KiB\n", info.free_bytes / 1024);
  printf("Memoria del proceso  : %lu bytes\n", info.proc_sz);

  exit(0);
}
