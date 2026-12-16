# Entregable 4 — Seguridad, Protección y Análisis Comparativo de Sistemas Distribuidos (`TSK-04.2`)

## 1. Trazabilidad

- **Tarea:** `[TSK-04.2]` Análisis comparativo `xv6` vs `Linux` y brechas de Sistemas Distribuidos (E4B)
- **Issue Linear:** `SYS-78` · **Milestone:** `M4 — Entregable 4: Seguridad, Distribuidos y Gate`
- **Casos de Uso:** `CU-08`, `CU-09`, `CU-11`
- **Rama Git:** `docs/19-entregable4-distribuidos`
- **Alcance:** Análisis técnico riguroso basado en el código fuente real de `xv6-riscv` (sin implementar pila de red). Complementa la auditoría y evidencias experimentales de seguridad del Entregable 4A ([`docs/evidencias/evidencia-e4-sectest.md`](../evidencias/evidencia-e4-sectest.md)).
- **Módulos de `xv6-riscv` inspeccionados:** `kernel/pipe.c`, `kernel/file.h`, `kernel/fs.h`, `kernel/proc.h`, `kernel/proc.c`, `kernel/vm.c`, `kernel/memlayout.h`, `kernel/trap.c`, `kernel/syscall.c`, `kernel/sysproc.c`, `kernel/param.h`.

---

## 2. Síntesis de Seguridad y Protección en `xv6-riscv` (Enlace con E4A)

Antes de contrastar `xv6-riscv` con Linux hacia entornos distribuidos, se consolidan los mecanismos de protección efectivamente presentes y validados en nuestra extensión U02:

- **Frontera hardware Usuario/Núcleo (RISC-V Modo U vs Modo S):** las aplicaciones en espacio de usuario solo acceden a servicios del núcleo mediante `ecall`, atendido por `uservec` (`trampoline.S`) → `usertrap()` (`kernel/trap.c:38-95`) → `syscall()` (`kernel/syscall.c:137-151`).
- **Aislamiento de memoria virtual (paginación Sv39):** cada proceso posee su propia tabla de páginas `p->pagetable` (`kernel/vm.c`) con bits de permiso `PTE_U`, `PTE_R`, `PTE_W`, `PTE_X`; el núcleo valida direcciones y copia datos exclusivamente mediante `copyin()`, `copyinstr()` y `copyout()`.
- **Exclusión mutua y defensa ante entradas maliciosas:** las syscalls añadidas (`sys_meminfo` y `sys_psinfo`) validan `addr != 0`, límites superiores contra `p->sz`, desbordamiento `uint64` y `max_procs > 0`, liberando siempre sus `spinlock` (`kmem.lock`, `p->lock`) antes de `copyout()`. Su cumplimiento fue comprobado en `CPUS=1` y `CPUS=3` mediante [`user/sectest.c`](../../user/sectest.c) (`15/15 PASS`, `0 errores, 0 panic`; ver [`evidencia-e4-sectest.md`](../evidencias/evidencia-e4-sectest.md)).

---

## 3. Cuadro Comparativo: `xv6-riscv` vs `Linux` (5 Dimensiones Obligatorias)

| Dimensión | `xv6-riscv` (evidencia en código fuente) | `Linux` (núcleo de producción) | Brecha técnica principal |
|---|---|---|---|
| **1. Comunicación entre procesos (IPC)** | Solo **tuberías anónimas unidireccionales** en memoria (`struct pipe` con búfer fijo `PIPESIZE = 512` bytes en `kernel/pipe.c:11-20`), sincronizadas con `spinlock` + `sleep`/`wakeup`; intercambio indirecto por archivos locales en `fs.img`; notificación elemental vía `kill(pid)` que activa un único flag `p->killed` (`kernel/proc.h:88`). Sin FIFOs, memoria compartida, colas de mensajes ni semáforos de usuario. | Amplio ecosistema IPC: pipes y FIFOs (64 KiB+ configurables), sockets de dominio UNIX (`AF_UNIX`), memoria compartida (`shmget`, `mmap`/`memfd`), colas de mensajes POSIX/SysV, semáforos, `futex`, señales POSIX completas (`sigaction`, tiempo real), `eventfd`, `io_uring`, D-Bus. | `xv6` solo soporta flujo de bytes simple entre procesos emparentados localmente (vía `fork()`/`pipe()`), impidiendo arquitecturas desacopladas, paso estructurado de mensajes o alta tasa de transferencia IPC. |
| **2. Comunicación mediante redes** | **Inexistente.** El mapa físico (`kernel/memlayout.h:20-38`) únicamente mapea `UART0` (`IRQ 10`), disco `VIRTIO0` (`IRQ 1`), `CLINT` y `PLIC`. `struct file` (`kernel/file.h:2`) solo contempla `FD_NONE`, `FD_PIPE`, `FD_INODE` y `FD_DEVICE` (no existe `FD_SOCKET`). `devintr()` (`kernel/trap.c:192-212`) no maneja ningún dispositivo de red. | Subsistema de red completo: controladores para múltiples NICs físicas y virtuales (`virtio-net`, `e1000`, SR-IOV, XDP/eBPF), pila completa L2–L4 (Ethernet, ARP, IPv4/IPv6, ICMP, TCP, UDP, SCTP, QUIC en usuario), API de sockets BSD (`socket`, `bind`, `listen`, `accept`, `connect`, `epoll`), enrutamiento y `netfilter`/`nftables`. | `xv6` es un sistema estrictamente aislado en una sola máquina; no puede enviar ni recibir tramas ni paquetes hacia otros nodos. |
| **3. Procesamiento distribuido** | **Inexistente** (solo SMP local en memoria compartida). Soporta hasta `NCPU = 8` *harts* y `NPROC = 64` procesos (`kernel/param.h:1-2`) compartiendo una única RAM física (`128 MiB` en `kernel/memlayout.h:44`) y un reloj global `ticks` incrementado solo por `cpuid() == 0` (`kernel/trap.c:169-174`). | Base estándar de clústeres y nube: soporta ejecución distribuida mediante contenedores (*namespaces* + `cgroups`), orquestadores (Kubernetes, Slurm), sistemas de archivos distribuidos (NFS, CephFS, Lustre), MPI, RPC/gRPC, RDMA y sincronización de relojes (NTP/PTP). | `xv6` no dispone de comunicación multinodo, direccionamiento de nodos, ejecución remota, descubrimiento de servicios ni abstracciones de estado compartido o replicado entre máquinas. |
| **4. Control de acceso y protección de recursos** | Protección de **memoria virtual** por proceso (`pagetable_t` Sv39) y modo privilegiado U/S, pero **sin modelo multiusuario**: `struct proc` (`kernel/proc.h:82-105`) no tiene `uid`/`gid` y `struct dinode` (`kernel/fs.h:32-39`) carece de propietario y permisos `rwx`. Cualquier proceso puede abrir/borrar cualquier archivo o invocar `kill(pid)` contra cualquier proceso (`pid > 1`). Sin cuotas ni límites de recursos (`rlimit`/`cgroups`). | Control de acceso granular: identidad multiusuario (`uid`/`gid`/`euid`), permisos POSIX (`rwx`, `setuid`, sticky bit), ACLs extendidas, *POSIX Capabilities*, cuotas de disco, `rlimit`, `cgroups v2` (CPU, memoria, E/S) y *namespaces* (`pid`, `net`, `mnt`, `user`, `ipc`). | En `xv6`, un único proceso erróneo o malicioso puede agotar los `NPROC = 64` slots, llenar `fs.img` (`FSSIZE = 2000` bloques), borrar archivos críticos o terminar otros procesos sin restricción de identidad. |
| **5. Mecanismos de seguridad** | Mecanismos mínimos educativos: separación U/S, tablas de páginas por proceso con `PTE_W`/`PTE_U`, `copyin`/`copyout` con verificación de límites `p->sz` (endurecidos en E4A) y exclusión mutua con `spinlock`/`sleeplock`. **No incluye** autenticación, cifrado, ASLR, *stack protector* (`Makefile` compila con `-fno-stack-protector`), `seccomp`, MAC ni auditoría persistente. | Defensa en profundidad: ASLR, NX/W^X, *stack canaries*, SMEP/SMAP/PAN, MAC (SELinux, AppArmor), filtrado de syscalls (`seccomp-bpf`), subsistema criptográfico del núcleo, TLS/IPsec/WireGuard, Secure Boot, *auditd* y verificación de integridad (IMA/EVM). | `xv6` confía implícitamente en todos los procesos locales y no ofrece confidencialidad, integridad criptográfica, autenticación ni contención frente a explotación de memoria o tráfico de red hostil. |

---

## 4. Funcionalidades Requeridas para que `xv6-riscv` Opere en un Sistema Distribuido

Para transformar `xv6-riscv` de un sistema operativo educativo mononodo en un nodo funcional de un sistema distribuido, sería indispensable diseñar e incorporar los siguientes **8 componentes arquitectónicos**, ordenados por dependencia estructural:

### 4.1. Controlador de Interfaz de Red (NIC) e Integración de Interrupciones/DMA
- **Qué falta:** un driver para una tarjeta de red virtual o física (por ejemplo, `virtio-net` en QEMU `-machine virt` o `e1000` PCI), con anillos de descriptores TX/RX por DMA y asignación de IRQ en el `PLIC` (`kernel/plic.c` y `devintr()` en `kernel/trap.c`).
- **Por qué es imprescindible:** sin abstracción de transmisión/recepción de tramas de capa de enlace, el núcleo no tiene canal físico ni virtual para intercambiar información con otros nodos.

### 4.2. Pila de Protocolos de Red (L2–L4) y API de Sockets
- **Qué falta:** implementación en núcleo (o servidor de red) de Ethernet, ARP, IPv4/IPv6, ICMP, UDP y TCP (control de flujo, retransmisiones, control de congestión), junto con un nuevo tipo `FD_SOCKET` en `struct file` (`kernel/file.h`) y syscalls BSD (`socket`, `bind`, `listen`, `accept`, `connect`, `sendto`, `recvfrom`) más multiplexación (`select`/`poll`).
- **Por qué es imprescindible:** estandariza el direccionamiento entre nodos y garantiza transporte confiable (TCP) o de baja latencia (UDP) sobre redes no confiables.

### 4.3. Identidad Multiusuario, Control de Acceso y Seguridad en Tránsito
- **Qué falta:**
  - Extender `struct proc` (`kernel/proc.h`) con credenciales (`uid`, `gid`, grupos) y `struct dinode`/`struct inode` (`kernel/fs.h`, `kernel/file.h`) con propietario y permisos (`mode`), validándolos en `open`, `unlink`, `kill`, etc.
  - Incorporar primitivas criptográficas (hash SHA-256, cifrado autenticado AEAD, intercambio de claves) y protocolos seguros de transporte (TLS/mTLS o IPsec) para autenticar nodos y cifrar tráfico.
- **Por qué es imprescindible:** en una red distribuida los enlaces y nodos externos no son confiables; sin autenticación, autorización ni cifrado, cualquier nodo podría suplantar identidad, espiar o destruir datos remotos.

### 4.4. Primitivas de Comunicación Distribuida (RPC / Mensajería) y Serialización
- **Qué falta:** protocolos de llamada a procedimiento remoto (**RPC**), serialización independiente de arquitectura/endianness (XDR, Protobuf o JSON), colas de mensajes tolerantes a fallos y un mecanismo de descubrimiento de servicios (*service discovery* / DNS / registro de nodos).
- **Por qué es imprescindible:** el IPC local de `xv6` (`pipe` de 512 B) no cruza fronteras de máquina; los nodos requieren invocar operaciones remotas e intercambiar estructuras tipadas sin depender de memoria compartida.

### 4.5. Sincronización de Tiempo y Ordenamiento de Eventos
- **Qué falta:** acceso a un reloj de tiempo real (RTC), cliente de sincronización física (**NTP/PTP**) para acotar la deriva entre nodos, y soporte en librerías/servicios para **relojes lógicos** (Lamport o vectores de reloj).
- **Por qué es imprescindible:** en `xv6`, `ticks` (`kernel/trap.c:10`) es un contador local que inicia en `0` al arrancar cada máquina. En un sistema distribuido no existe un reloj global compartido; sin sincronización ni ordenamiento causal es imposible coordinar *leases*, *timeouts*, consistencia de réplicas o trazabilidad de logs.

### 4.6. Almacenamiento Distribuido, Replicación y Consenso
- **Qué falta:** superar las cotas locales del sistema de archivos de `xv6` (`FSSIZE = 2000` bloques ≈ 2 MiB y `MAXFILE = 268` bloques ≈ 268 KiB en `kernel/param.h` y `kernel/fs.h`), incorporando un protocolo de archivos en red (como NFS) o almacenamiento replicado respaldado por algoritmos de consenso (**Raft** o **Paxos**) y transacciones distribuidas (2PC).
- **Por qué es imprescindible:** el log de `xv6` (`kernel/log.c`) solo garantiza atomicidad ante caídas de un único disco local (`fs.img`); un sistema distribuido necesita mantener coherencia de estado entre múltiples nodos incluso ante fallos parciales.

### 4.7. Detección y Tolerancia a Fallos Parciales
- **Qué falta:** mecanismos de *heartbeats*, detectores de fallos, *timeouts* en operaciones bloqueantes de red, reintentos con idempotencia, recuperación automática de réplicas y políticas explícitas frente a particiones de red (compromiso consistencia vs disponibilidad del **teorema CAP**).
- **Por qué es imprescindible:** a diferencia de un fallo local en `xv6` (donde un `panic` detiene toda la máquina de forma total y observable), en un sistema distribuido un nodo puede caer o quedar incomunicado mientras los demás continúan operando.

### 4.8. Aislamiento de Recursos, Escalabilidad y Observabilidad Distribuida
- **Qué falta:** ampliar tablas fijas (`NPROC = 64`, `NOFILE = 16`, `NFILE = 100` en `kernel/param.h`), añadir cuotas/aislamiento de CPU y memoria por servicio (equivalente a `cgroups`/contenedores), y contar con telemetría remota (logs estructurados, métricas y trazas correlacionadas).
- **Por qué es imprescindible:** un nodo que atiende múltiples clientes remotos necesita evitar que un servicio sature el sistema completo y debe permitir diagnosticar latencias y fallos a través de toda la topología distribuida.

---

## 5. Conclusiones (`TSK-04.2`)

1. **`xv6-riscv` cumple eficazmente su propósito pedagógico de aislamiento básico mononodo** (paginación Sv39, frontera U/S, `copyin`/`copyout` endurecidos y `spinlocks` verificados con `sectest`), pero carece deliberadamente de red, modelo multiusuario, criptografía y abstracciones de coordinación multinodo.
2. **Linux supera a `xv6` en los 5 ejes evaluados** gracias a décadas de ingeniería orientada a concurrencia masiva, defensa en profundidad, red de alto rendimiento y soporte nativo para cargas distribuidas.
3. **Convertir `xv6` en un nodo distribuido** exigiría introducir en capas: hardware/driver NIC → pila TCP/IP + sockets → identidad/permisos + TLS → RPC + sincronización de relojes → consenso/replicación y tolerancia a fallos parciales.
