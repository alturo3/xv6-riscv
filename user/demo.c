#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define N_CHILDREN 10 // [cite: 97]

int
main(void)
{
  printf("Iniciando demo de Lottery Scheduler...\n");

  for(int i = 0; i < N_CHILDREN; i++) {
    if(fork() == 0) {
      // --- Proceso HIJO ---
      int tickets = 50 * (i + 1); // [cite: 98]
      settickets(tickets); // [cite: 98] Asigna tickets

      // Bucle infinito para consumir CPU
      while(1) {
        ; // No hacer nada, solo girar
      }
    }
  }

  printf("Padre esperando. Presione Ctrl+P para ver el estado.\n");
  // El padre se queda esperando (wait) a que terminen los hijos,
  // pero como los hijos están en bucles infinitos, nunca terminarán.
  while(wait(0) != -1); 

  exit(0);
}