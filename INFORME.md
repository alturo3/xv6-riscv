# Tarea 1: Implementación de Llamadas al Sistema

**Nombre:** Arturo Carrasco



## 1. Funcionamiento de las Llamadas al Sistema

### `int getppid(void)`
[cite_start]Esta llamada al sistema no toma argumentos y su objetivo es retornar el ID del proceso padre (Parent Process ID) del proceso que la invoca[cite: 7]. Para hacer esto, accede a la estructura `proc` del proceso actual (`myproc()`) y retorna el campo `pid` de su puntero `parent`. Si el proceso no tiene padre (como `init`), retorna -1.

### `int getancestor(int n)`
[cite_start]Esta llamada toma un argumento entero `n`[cite: 10]. Su objetivo es retornar el PID del n-ésimo ancestro del proceso actual.
* [cite_start]Si `n=0`, retorna el PID del proceso actual[cite: 12].
* [cite_start]Si `n=1`, retorna el PID del padre[cite: 13].
* [cite_start]Si `n=2`, retorna el PID del abuelo, y así sucesivamente[cite: 14].

La función lee el argumento `n` usando `argint()`. Luego, inicia un bucle que se repite `n` veces, "subiendo" por el árbol de procesos usando `p = p->parent` en cada iteración. [cite_start]Si en algún punto `p->parent` es nulo antes de terminar el bucle, o si `n` es negativo, la función retorna -1[cite: 15].

## 2. Explicación de las Modificaciones Realizadas

Para implementar ambas llamadas, se siguió el mismo patrón de 5 archivos para "conectarlas" y se añadió la lógica principal en `kernel/proc.c`.

* **`kernel/syscall.h`:** Se añadieron las nuevas definiciones:
    ```c
    #define SYS_getppid 22
    #define SYS_getancestor 23
    ```
* **`kernel/syscall.c`:** Se añadieron las funciones al array `syscalls[]` y sus declaraciones `extern`.
* **`kernel/proc.c`:** Se implementó la lógica de `sys_getppid()` y `sys_getancestor()`, incluyendo la lectura de argumentos con `argint()` y la navegación por la estructura `proc`.
* **`user/usys.pl`:** Se añadieron las entradas `entry "getppid";` y `entry "getancestor";` para generar el código de ensamblador.
* **`user/user.h`:** Se añadieron los prototipos `int getppid(void);` y `int getancestor(int);` para que los programas de usuario puedan usarlas.
* [cite_start]**`Makefile`:** Se añadió `_yosoytupadre` a la lista `UPROGS`[cite: 24].
* [cite_start]**`user/yosoytupadre.c`:** Se creó este programa de prueba para verificar el funcionamiento de `fork()`, `getpid()`, `getppid()` y `getancestor()`[cite: 22].

---

## 3. Dificultades Encontradas y Soluciones

* **Problema:** Error `Makefile: recipe commences before first target`.
* **Solución:** El `Makefile` es muy estricto. El error se debió a que usé espacios en lugar de un carácter `Tab` para la indentación al agregar `_yosoytupadre`. La solución fue borrar los espacios y presionar la tecla `Tab`.

* **Problema:** Error de compilación `implicit declaration of function ‘getancestor’`.
* **Solución:** Este error ocurrió porque olvidé añadir el prototipo de la función en `user/user.h`. Se solucionó añadiendo la línea `int getancestor(int);`.