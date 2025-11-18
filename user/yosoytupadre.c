#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid = fork(); // Se crea un proceso hijo

  if(pid < 0){
    // Error: fork falló
    printf("Error: fork falló\n");
    exit(1);
	} else if (pid == 0) {
    // --- Estamos en el proceso HIJO ---
    printf("Soy el HIJO.\n");
    printf("  Mi PID (getpid) es: %d\n", getpid());
    printf("  El PID de mi padre (getppid) es: %d\n", getppid());

    // --- INICIO DE PRUEBAS GETANCESTOR ---
    printf("--- Pruebas de getancestor ---\n");

    // Prueba n=0: debe retornar el PID del proceso actual [cite: 62]
    printf("  Ancestro 0 (yo mismo): %d\n", getancestor(0)); 

    // Prueba n=1: debe retornar el PID del padre [cite: 63]
    printf("  Ancestro 1 (mi padre): %d\n", getancestor(1));

    // Prueba n=2: debe retornar el PID del abuelo (el proceso 'init')
    printf("  Ancestro 2 (mi abuelo): %d\n", getancestor(2)); 

    // Prueba n=99: debe fallar y retornar -1 
    printf("  Ancestro 99 (inválido): %d\n", getancestor(99)); 

    // Prueba n=-1: debe fallar y retornar -1 
    printf("  Ancestro -1 (inválido): %d\n", getancestor(-1));
    // --- FIN DE PRUEBAS GETANCESTOR ---

  } else {
    // --- Estamos en el proceso PADRE ---
    // El padre espera a que el hijo termine para no mezclar los 'printf'
    wait(0); 
    printf("Soy el PADRE.\n");
    printf("  Mi PID (getpid) es: %d\n", getpid());
    printf("  El PID de mi hijo (que me dio fork) es: %d\n", pid);
  }

  exit(0);
}
