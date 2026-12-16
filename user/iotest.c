// Programa de experimentacion de E/S iotest (Entregable 3 - Archivos y E/S).
// Escribe y lee exactamente la misma carga de datos (por defecto 1 KiB,
// configurable hasta 256 KiB via argumento) usando tres tamanos de bufer
// (1 B, 128 B y 1024 B), registrando llamadas a write()/read() y ticks.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

// En xv6 cada write() individual ejecuta una transaccion completa de log en
// disco (begin_op/end_op); 1 KiB (1024 llamadas en 1 B) ofrece diferencia clara
// en ticks dentro de los limites de tiempo de QEMU/CI, y puede ampliarse con
// `iotest [kib] [reps]` (ej. `iotest 64 1`).
#define TMPFILE      "iotest.tmp"
#define DEFAULT_KIB  1
#define MAX_KIB      256 // Menor que MAXFILE (268 bloques = 268 KiB en xv6).
#define DEFAULT_REPS 1
#define MAX_REPS     10
#define MAX_BUFSIZE  1024

// Buferes estaticos en .bss para no saturar la pila de usuario (1 pagina).
static char wbuf[MAX_BUFSIZE];
static char rbuf[MAX_BUFSIZE];

// Imprime un entero de 64 bits alineado a la izquierda rellenando con espacios,
// ya que printf() de xv6 no soporta especificadores de ancho como %-10lu.
static void
print_pad_u64(uint64 val, int width)
{
  uint64 tmp = val;
  int digits = 1;

  while (tmp >= 10) {
    tmp /= 10;
    digits++;
  }

  printf("%lu", val);
  for (int i = digits; i < width; i++)
    printf(" ");
}

// Ejecuta la fase de escritura y luego la fase de lectura para un tamano de
// bufer dado, repitiendo 'reps' pasadas de 'bytes_per_pass' bytes cada una.
static void
run_io_case(int bufsize, uint64 bytes_per_pass, int reps)
{
  uint64 total_bytes = bytes_per_pass * (uint64)reps;
  uint64 write_calls = 0;
  uint64 read_calls = 0;
  int t0, t1;
  int write_ticks, read_ticks;

  // Asegurar que no exista residuo previo antes de iniciar la medicion.
  unlink(TMPFILE);

  // Fase 1: escritura secuencial en bloques de 'bufsize' bytes.
  t0 = uptime();
  for (int r = 0; r < reps; r++) {
    int fd = open(TMPFILE, O_CREATE | O_WRONLY | O_TRUNC);
    if (fd < 0) {
      fprintf(2, "iotest: no se puede crear %s\n", TMPFILE);
      exit(1);
    }

    uint64 written = 0;
    while (written < bytes_per_pass) {
      int chunk = bufsize;
      if (bytes_per_pass - written < (uint64)chunk)
        chunk = (int)(bytes_per_pass - written);

      int n = write(fd, wbuf, chunk);
      if (n != chunk) {
        fprintf(2, "iotest: error en write() (esperado %d, obtuvo %d)\n", chunk,
                n);
        close(fd);
        unlink(TMPFILE);
        exit(1);
      }
      write_calls++;
      written += (uint64)n;
    }
    close(fd);
  }
  t1 = uptime();
  write_ticks = (t1 >= t0) ? (t1 - t0) : 0;

  // Fase 2: lectura secuencial usando el mismo tamano de bufer.
  t0 = uptime();
  for (int r = 0; r < reps; r++) {
    int fd = open(TMPFILE, O_RDONLY);
    if (fd < 0) {
      fprintf(2, "iotest: no se puede abrir %s para lectura\n", TMPFILE);
      unlink(TMPFILE);
      exit(1);
    }

    uint64 pass_read = 0;
    while (pass_read < bytes_per_pass) {
      int chunk = bufsize;
      if (bytes_per_pass - pass_read < (uint64)chunk)
        chunk = (int)(bytes_per_pass - pass_read);

      int n = read(fd, rbuf, chunk);
      if (n <= 0) {
        fprintf(2, "iotest: lectura incompleta (%lu/%lu bytes)\n", pass_read,
                bytes_per_pass);
        close(fd);
        unlink(TMPFILE);
        exit(1);
      }
      read_calls++;
      pass_read += (uint64)n;
    }
    close(fd);
  }
  t1 = uptime();
  read_ticks = (t1 >= t0) ? (t1 - t0) : 0;

  // Eliminar el archivo temporal para no dejar basura en el sistema de archivos.
  if (unlink(TMPFILE) < 0) {
    fprintf(2, "iotest: no se pudo eliminar %s\n", TMPFILE);
    exit(1);
  }

  // Imprimir fila de resultados alineada por columnas.
  print_pad_u64((uint64)bufsize, 10);
  print_pad_u64(total_bytes, 10);
  print_pad_u64(write_calls, 13);
  print_pad_u64((uint64)write_ticks, 13);
  print_pad_u64(read_calls, 12);
  printf("%d\n", read_ticks);
}

int
main(int argc, char *argv[])
{
  int kib = DEFAULT_KIB;
  int reps = DEFAULT_REPS;
  int sizes[3] = {1, 128, 1024};

  // Permitir configuracion opcional: iotest [kib] [reps].
  if (argc == 2) {
    kib = atoi(argv[1]);
  } else if (argc == 3) {
    kib = atoi(argv[1]);
    reps = atoi(argv[2]);
  } else if (argc > 3) {
    fprintf(2, "Uso: iotest [kib (1-%d)] [reps (1-%d)]\n", MAX_KIB, MAX_REPS);
    exit(1);
  }

  if (kib < 1 || kib > MAX_KIB || reps < 1 || reps > MAX_REPS) {
    fprintf(2, "iotest: parametros fuera de rango (kib 1-%d, reps 1-%d)\n",
            MAX_KIB, MAX_REPS);
    exit(1);
  }

  // Inicializar patron determinista en el bufer de escritura.
  for (int i = 0; i < MAX_BUFSIZE; i++)
    wbuf[i] = (char)('A' + (i % 26));

  uint64 bytes_per_pass = (uint64)kib * 1024;
  uint64 total_bytes = bytes_per_pass * (uint64)reps;

  printf("EXPERIMENTO DE E/S (iotest)\n");
  printf("Tamano por pasada : %d KiB (%lu bytes)\n", kib, bytes_per_pass);
  printf("Repeticiones      : %d\n", reps);
  printf("Total por fase    : %lu bytes\n\n", total_bytes);
  printf("BUFER(B)  BYTES     WRITE_CALLS  WRITE_TICKS  READ_CALLS  "
         "READ_TICKS\n");

  for (int i = 0; i < 3; i++)
    run_io_case(sizes[i], bytes_per_pass, reps);

  exit(0);
}
