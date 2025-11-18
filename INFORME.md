# Informe Tarea 0: Instalación xv6

## Pasos Seguidos

1.  Hice un fork del repositorio oficial de xv6-riscv a mi cuenta.
2.  Cloné mi fork (`https://github.com/alturo3/xv6-riscv.git`) a mi máquina local (WSL).
3.  Creé una nueva rama para la tarea (`git checkout -b alturo2-t0`).
4.  Instalé las dependencias necesarias (`build-essential`, `qemu-system-misc`, `gcc-riscv64-linux-gnu`, etc.) usando `apt`.
5.  Compilé el sistema operativo usando `make`.
6.  Ejecuté xv6 en el emulador con `make qemu`.

## Problemas Encontrados y Soluciones

* **Problema 1:** Al intentar clonar, recibí el error `fatal: destination path 'xv6-riscv' already exists`.
* **Solución 1:** Borré la carpeta existente con `rm -rf xv6-riscv` y volví a clonar mi fork.

* **Problema 2:** Tuve un error de red `Could not resolve host: github.com`.
* **Solución 2:** "Cerré y volví a abrir la terminal de WSL

## Confirmación

xv6 está funcionando correctamente. [cite_start]Los comandos `ls`, `echo` y `cat` se ejecutaron exitosamente dentro de QEMU, como se demuestra en la captura de pantalla adjunta en la entrega de WebCampus[cite: 23].