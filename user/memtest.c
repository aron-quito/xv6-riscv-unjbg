// Programa de prueba memtest (Entregable 1 - Gestion de Memoria).
// Demuestra experimentalmente la asignacion de paginas mediante sbrk(),
// la escritura en multiples paginas, la inspeccion con la syscall meminfo()
// y la liberacion/recuperacion de marcos fisicos con sbrk(-bytes).

#include "kernel/types.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

#define DEFAULT_PAGES 16
#define MAX_PAGES     2048

// Imprime una fotografia de las metricas de memoria obtenidas via meminfo().
static void
print_snapshot(const char *label, const struct meminfo *m)
{
  printf("\n[%s]\n", label);
  printf("  Tamano de pagina     : %lu bytes\n", m->page_size);
  printf("  Marcos libres        : %lu\n", m->free_pages);
  printf("  Memoria fisica libre : %lu KiB\n", m->free_bytes / 1024);
  printf("  Memoria del proceso  : %lu bytes\n", m->proc_sz);
}

int
main(int argc, char *argv[])
{
  int npages = DEFAULT_PAGES;
  struct meminfo m_init;
  struct meminfo m_after;
  struct meminfo m_freed;
  uint64 pgsize;
  uint64 consumed;
  uint64 recovered;
  uint64 delta_sz;
  int bytes;
  char *buf;
  int i;

  if (argc > 2) {
    fprintf(2, "Uso: memtest [num_paginas]\n");
    exit(1);
  }
  if (argc == 2) {
    npages = atoi(argv[1]);
    if (npages <= 0 || npages > MAX_PAGES) {
      fprintf(2, "memtest: num_paginas debe estar entre 1 y %d\n", MAX_PAGES);
      exit(1);
    }
  }

  printf("=== MEMTEST: PRUEBA DE MEMORIA (%d paginas) ===\n", npages);

  // Paso 1: Consulta inicial de memoria.
  if (meminfo(&m_init) < 0) {
    fprintf(2, "memtest: FAIL al consultar memoria inicial\n");
    exit(1);
  }
  print_snapshot("Paso 1 - Estado inicial", &m_init);

  pgsize = m_init.page_size;
  bytes = npages * (int)pgsize;

  // Paso 2: Solicitud de memoria dinamica mediante sbrk().
  printf("\n[Paso 2 - Reserva de memoria]\n");
  printf("  Solicitando %d paginas (%d bytes) con sbrk()...\n", npages, bytes);
  buf = sbrk(bytes);
  if (buf == SBRK_ERROR) {
    fprintf(2, "memtest: FAIL en sbrk(%d)\n", bytes);
    exit(1);
  }

  // Paso 3: Escritura y verificacion de datos en cada pagina reservada.
  printf("\n[Paso 3 - Escritura multi-pagina]\n");
  for (i = 0; i < npages; i++) {
    uint64 off = (uint64)i * pgsize;
    char p1 = (char)((i * 31 + 7) & 0xff);

    buf[off] = p1;
    buf[off + pgsize / 2] = (char)(p1 ^ 0x5a);
    buf[off + pgsize - 1] = (char)(~p1);
  }
  for (i = 0; i < npages; i++) {
    uint64 off = (uint64)i * pgsize;
    char p1 = (char)((i * 31 + 7) & 0xff);
    char p2 = (char)(p1 ^ 0x5a);
    char p3 = (char)(~p1);
    int bad = 0;

    if (buf[off] != p1)
      bad = 1;
    if (buf[off + pgsize / 2] != p2)
      bad = 1;
    if (buf[off + pgsize - 1] != p3)
      bad = 1;
    if (bad) {
      fprintf(2, "memtest: FAIL de integridad en pagina %d\n", i);
      exit(1);
    }
  }
  printf("  Escritura y lectura verificadas en %d paginas.\n", npages);

  // Paso 4: Reconsulta de memoria tras reserva y escritura.
  if (meminfo(&m_after) < 0) {
    fprintf(2, "memtest: FAIL al reconsultar memoria\n");
    exit(1);
  }
  print_snapshot("Paso 4 - Tras reserva y escritura", &m_after);

  if (m_after.proc_sz != m_init.proc_sz + (uint64)bytes) {
    fprintf(2, "memtest: FAIL proc_sz no crecio segun lo esperado\n");
    exit(1);
  }
  if (m_after.free_pages >= m_init.free_pages) {
    fprintf(2, "memtest: FAIL marcos libres no disminuyeron tras reservar\n");
    exit(1);
  }

  // Paso 5: Liberacion de memoria con sbrk(-bytes) y verificacion.
  printf("\n[Paso 5 - Liberacion y recuperacion]\n");
  printf("  Liberando %d bytes con sbrk(-%d)...\n", bytes, bytes);
  if (sbrk(-bytes) == SBRK_ERROR) {
    fprintf(2, "memtest: FAIL en sbrk(-%d)\n", bytes);
    exit(1);
  }
  if (meminfo(&m_freed) < 0) {
    fprintf(2, "memtest: FAIL al consultar memoria tras liberacion\n");
    exit(1);
  }
  print_snapshot("Paso 5 - Tras liberacion", &m_freed);

  if (m_freed.proc_sz != m_init.proc_sz) {
    fprintf(2, "memtest: FAIL proc_sz no regreso al valor inicial\n");
    exit(1);
  }
  if (m_freed.free_pages < m_after.free_pages + (uint64)npages) {
    fprintf(2, "memtest: FAIL no se recuperaron los marcos liberados\n");
    exit(1);
  }

  // Resumen comparativo util para el informe y evidencias de E1.
  consumed = m_init.free_pages - m_after.free_pages;
  recovered = m_freed.free_pages - m_after.free_pages;
  delta_sz = m_after.proc_sz - m_init.proc_sz;

  printf("\n=== RESUMEN COMPARATIVO ===\n");
  printf("  Marcos consumidos  : %lu\n", consumed);
  printf("  Marcos recuperados : %lu\n", recovered);
  printf("  Delta proc_sz      : +%lu bytes\n", delta_sz);
  printf("  proc_sz final      : %lu bytes\n", m_freed.proc_sz);
  printf("MEMTEST OK\n");

  exit(0);
}
