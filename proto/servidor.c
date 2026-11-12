#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PUERTO 8080

/* Envía la línea de estado y las cabeceras; el cuerpo se envía aparte */

static void enviar_cabeceras(int con, int codigo, const char *texto,
                             const char *tipo, long longitud) {
  char cab[256];
  int n = snprintf(cab, sizeof(cab),
                   "HTTP/1.1 %d %s\r\n"
                   "Content-Type: %s\r\n"
                   "Content-Length: %ld\r\n"
                   "Connection: close\r\n"
                   "\r\n",
                   codigo, texto, tipo, longitud);

  send(con, cab, n, 0);
}

int main(void) {
  /* 1. Crear el socket: IPv4 (AF_INET) y TCP (SOCK_STREAM)*/
  int servidor = socket(AF_INET, SOCK_STREAM, 0);

  if (servidor < 0) {
    perror("socket");
    return 1;
  }

  /* Permite reusar el puerto en cuanto cerramos el programa */
  int si = 1;
  setsockopt(servidor, SOL_SOCKET, SO_REUSEADDR, &si, sizeof(si));

  /* 2. Dirección donde escuchar: cualquier intefaz, puerto 8080 */
  struct sockaddr_in dir;
  memset(&dir, 0, sizeof(dir));
  dir.sin_family = AF_INET;
  dir.sin_addr.s_addr = htonl(INADDR_ANY);
  dir.sin_port = htons(PUERTO);

  if (bind(servidor, (struct sockaddr *)&dir, sizeof(dir)) < 0) {
    perror("bind");
    close(servidor);
    return 1;
  }

  /* 3. Escuchar; hasta 4 conexiones pueden esperar en cola */
  if (listen(servidor, 4) < 0) {
    perror("listen");
    close(servidor);
    return 1;
  }

  printf("Esuchando en http://localhost:%d\n", PUERTO);

  /* 4. Bucle: atender clientes uno detrás de otro */
  while (1) {
    struct sockaddr_in cliente;
    socklen_t tam = sizeof(cliente);
    int conexion = accept(servidor, (struct sockaddr *)&cliente, &tam);

    if (conexion < 0) {
      perror("accept");
      continue;
    }
    printf("\n=== Conexión desde %s:%d ===\n", inet_ntoa(cliente.sin_addr),
           ntohs(cliente.sin_port));

    /* 5. Leer la petición y mostrarla tal cual */

    char peticion[2048];
    ssize_t n = recv(conexion, peticion, sizeof(peticion) - 1, 0);

    if (n > 0) {
      peticion[n] = '\0';
      printf("%s", peticion);
    }
    /* 6. Responder y colgar */
    const char *cuerpo = "hola\n";
    enviar_cabeceras(conexion, 200, "OK", "text/plain; charset=utf-8",
                     (long)strlen(cuerpo));
    send(conexion, cuerpo, strlen(cuerpo), 0);
    close(conexion);
  }
}
