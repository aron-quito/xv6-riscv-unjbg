#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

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

  if (argc != 2) {
    fprintf(2, "Uso: fileinfo <ruta>\n");
    exit(1);
  }

  fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    fprintf(2, "fileinfo: no se puede abrir '%s'\n", argv[1]);
    exit(1);
  }

  if (fstat(fd, &st) < 0) {
    fprintf(2, "fileinfo: no se puede obtener stat de '%s'\n", argv[1]);
    close(fd);
    exit(1);
  }

  close(fd);

  // Estimate data blocks using ceiling division: ceil(size / BSIZE).
  blocks = (st.size == 0) ? 0 : (st.size + BSIZE - 1) / BSIZE;

  printf("Archivo          : %s\n", argv[1]);
  printf("Tipo             : %s\n", filetype(st.type));
  printf("Inodo            : %u\n", st.ino);
  printf("Tamano           : %lu bytes\n", st.size);
  printf("Enlaces          : %d\n", st.nlink);
  printf("Tamano de bloque : %d bytes\n", BSIZE);
  printf("Bloques de datos : %lu (estimado)\n", blocks);

  exit(0);
}
