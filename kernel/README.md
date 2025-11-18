# Tarea 2: Planificador de Lotería (Lottery Scheduling)

**Nombre:** Arturo Carrasco

---

## 1. Funcionamiento y Lógica de la Implementación
    
Se reemplazó el planificador Round-Robin por uno de Lotería. La lógica principal se implementó en la función `scheduler()`:
1.  Primero, se calcula el `total_tickets` de todos los procesos en estado `RUNNABLE`. Para evitar problemas de bloqueo, esto se hace iterando y adquiriendo el `lock` de cada proceso individualmente.
2.  Si el total es 0, se salta el ciclo.
3.  Se genera un número aleatorio (`winner_ticket`) entre 1 y `total_tickets` usando un generador LCG simple implementado en `kernel/proc.c`.
4.  Se vuelve a iterar sobre los procesos `RUNNABLE`. Se acumulan sus tickets hasta que la suma (`count`) sea `>=` al `winner_ticket`.
5.  Ese proceso es el ganador. Se marca como `RUNNING`, se incrementa su contador `run_slices` y se ejecuta.
    
Para soportar esto, se añadió `int tickets` (default 100) y `int run_slices` (default 0) a la `struct proc`.

---

## 2. Explicación de las Modificaciones
    
* **`kernel/proc.h`:** Se añadieron `int tickets` y `int run_slices` a la `struct proc`.
* **`kernel/proc.c`:**
    * En `allocproc()`, se inicializaron `tickets = 100` y `run_slices = 0`.
    * Se añadió un generador de números aleatorios (PRNG) justo antes de la función `scheduler`.
    * Se reescribió completamente la función `scheduler()` con la lógica de lotería, usando bloqueos individuales por proceso.
    * Se modificó `procdump()` para mostrar `tickets` y `run_slices` al presionar `Ctrl+P`.
* **`kernel/syscall.h`, `kernel/syscall.c`, `user/usys.pl`, `user/user.h`:** Se conectó la nueva syscall `SYS_settickets`.
* **`kernel/sysproc.c`:** Se implementó `sys_settickets()`, adaptándola para que use `argint` como una función `void` (sin valor de retorno), acorde a la versión de xv6.
* **`Makefile`:** Se añadió el programa de prueba `_demo` a `UPROGS`.
* **`user/demo.c`:** Se creó un programa de prueba que genera 10 hijos con tickets proporcionales (50, 100, 150...) que compiten por la CPU.

---

## 3. Dificultades Encontradas y Soluciones

* **Problema:** Error `‘struct proc’ has no member named ‘tickets’`.
* **Solución:** Este error apareció múltiples veces. La causa fue que el archivo `kernel/proc.h` no se había guardado después de añadir los nuevos campos a la `struct proc`. Guardar el archivo solucionó el problema.

* **Problema:** Error `redefinition of ‘rand’` y `‘proc_lock’ undeclared`.
* **Solución:** Estos ocurrieron simultáneamente. `redefinition` fue porque el código del generador aleatorio (PRNG) se pegó dos veces. `proc_lock` fue un error en la lógica, ya que el planificador debe usar bloqueos individuales. La solución fue borrar ambas copias del PRNG y pegar una versión limpia justo antes del `scheduler`, y reescribir el `scheduler` para que use `&p->lock` en lugar de un `proc_lock` global.

* **Problema:** Error `two or more data types in declaration specifiers`.
* **Solución:** Este fue un error de sintaxis causado por una llave `}` faltante o mal colocada en el bloque de código del PRNG, lo que hacía que el compilador pensara que la función `scheduler` estaba dentro de `rand_in_range`. Se solucionó reemplazando el bloque del PRNG por uno con la sintaxis de C correcta.

* **Problema:** Error `void value not ignored as it ought to be` en `sys_settickets`.
* **Solución:** Mi versión de `argint` (en `sysproc.c`) es `void` (no retorna un `int`). El error se debió a que estaba comprobando `if(argint(...) < 0)`. La solución fue eliminar el `if` y llamar a `argint(0, &n);` directamente, tal como lo hacen otras funciones en ese mismo archivo.

---

## 4. Posibles Problemas del Lottery Scheduling   
1.  **Inanición (Starvation):** Un proceso con muy pocos tickets (ej: 1) compitiendo contra procesos con muchos tickets (ej: 1,000,000) tiene una probabilidad *estadística* de ejecutarse, pero en la práctica podría no ser elegido por un tiempo indefinidamente largo.
2.  **Inflación de Tickets:** Si los procesos pueden crear tickets libremente, un proceso malicioso o con errores podría asignarse a sí mismo billones de tickets, monopolizando la CPU y causando inanición a todos los demás.