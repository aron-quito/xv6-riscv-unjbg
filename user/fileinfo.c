// Comando de usuario fileinfo (Entregable 3 - Gestion de Archivos y E/S).
// Inspecciona los metadatos de un archivo, directorio o dispositivo usando
// unicamente las syscalls existentes de xv6: open(), fstat() y close().

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

// Traduce el tipo numerico devuelto por fstat() a una etiqueta legible.
static const char *
filetype(short type)
{
  switch (type) {
  case T_FILE:
    return "Archivo regular";
  case T_DIR:
    return "Directorio";
  case T_DEVICE:
    return "Dispositivo";
  default:
    return "Desconocido";
  }
}

int
main(int argc, char *argv[])
{
  int fd;
  struct stat st;
  uint64 blocks;

  // Validar que se reciba exactamente una ruta como argumento.
  if (argc != 2) {
    fprintf(2, "Uso: fileinfo <ruta>\n");
    exit(1);
  }

  // Abrir la ruta en modo solo lectura para obtener su descriptor.
  fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    fprintf(2, "fileinfo: no se puede abrir '%s'\n", argv[1]);
    exit(1);
  }

  // Consultar los metadatos del inodo (tipo, numero, enlaces y tamano).
  if (fstat(fd, &st) < 0) {
    fprintf(2, "fileinfo: no se puede obtener stat de '%s'\n", argv[1]);
    close(fd);
    exit(1);
  }

  // Liberar el descriptor una vez copiada la estructura stat.
  close(fd);

  // Estimar bloques de datos redondeando hacia arriba: ceil(size / BSIZE).
  // Si el archivo esta vacio (size == 0), ocupa 0 bloques de datos.
  blocks = (st.size == 0) ? 0 : (st.size + BSIZE - 1) / BSIZE;

  // Mostrar metadatos en el formato requerido por la Evaluacion U02.
  printf("Archivo          : %s\n", argv[1]);
  printf("Tipo             : %s\n", filetype(st.type));
  printf("Inodo            : %u\n", st.ino);
  printf("Tamano           : %lu bytes\n", st.size);
  printf("Enlaces          : %d\n", st.nlink);
  printf("Tamano de bloque : %d bytes\n", BSIZE);
  printf("Bloques de datos : %lu (estimado)\n", blocks);

  exit(0);
}
