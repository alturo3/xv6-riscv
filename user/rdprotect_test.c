#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    // 1. Reservar una página de memoria en el heap
    char *addr = sbrk(4096); 
    
    // 2. Escribir valor inicial (esto siempre está permitido antes de proteger)
    addr[0] = 'Z';
    printf("Valor inicial escrito: %c\n", addr[0]);

    // 3. PROTEGER contra lectura (Write-Only)
    // addr es la dirección, 1 es la longitud
    if (mrdprotect(addr, 1) < 0) {
        printf("mrdprotect falló\n");
        exit(1);
    }
    printf("Memoria protegida (Write-Only).\n");

    // 4. Escritura aún permitida (debería funcionar silenciosamente)
    addr[0] = 'A';
    printf("Escritura realizada con éxito (cambiamos Z por A).\n");

    // 5. INTENTO DE LECTURA (ESTO DEBERÍA MATAR EL PROCESO)
    printf("Intentando leer... (El programa debería morir ahora)\n");
    char c = addr[0];
    
    // --- SI LLEGAMOS AQUÍ, LA PROTECCIÓN FALLÓ ---
    printf("FALLO CRITICO: Pude leer el valor: %c\n", c);

    // Revertir protección
    if (munrdprotect(addr, 1) < 0) {
         printf("munrdprotect falló\n");
         exit(1);
    }

    printf("Protección revertida correctamente.\n");
    exit(0);
}