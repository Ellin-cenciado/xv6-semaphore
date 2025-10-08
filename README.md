# Semáforos en XV6 #

Es una implementación en C de Semaforos Nombrados usando las llamadas a sistemas (syscalls) basada en los mismos implementados de POSIX, para el S.O XV6. Para usarlos en la implementación del programa pingpong.

## Tabla de Contenidos ##

* Instrucciones de Compilacion y Ejecucion
* Descripcion de Archivos Principales
* Metodologia de Trabajo en Equipo
* Uso de Asistentes de IA
* Enlace al Video

### Instrucciones de Compilacion y Ejecucion ###

Para poder compilar y ejecutar MyBash es prerequisito:
 - Sistema Unix/Linux
 - Compilador GCC
 - Sistema operativo XV6
 - Máquina virtual QEMU
 - Herramienta Make

Pasos para compilar y ejecutar desde tu terminal:
1. git clone <URL_DEL_REPO> 
2. cd <NOMBRE_DEL_REPO>
3. make qemu
4. $ pingpong <ALGUN_INT>

## Descripción de Archivos Principales ##

- pingpong.c: Ejecuta la cadena ping pong usando la especificación de los semáforos
- syssem.c: Implementación de las funciones para aumentar, disminuir, abrir y cerrar los semáforos


## Metodología de Trabajo en Equipo ##

Principalmente nuestra organización se baso en dos estrategias, pair programming
y la division de las tareas a desarrollar. 

El pair programming fue llevado a cabo a travéz de discord, donde presentabamos pantalla y de manera
coolaborativa desarrollabamos interpretabamos y escribiamos el codigo aportando distintas soluciónes y miradas.

La divsion de las tareas a desarrollar fue un importante recurso para ir avanzando paralelamente en distintos modulos del programa
mientras que cada persona podia ir avanzando a su ritmo y en tiempos libres siempre.

## Uso de Asistentes de IA ##

Cada uno de los integrantes hizo uso de IA particularme de distintas maneras.
Coincidimos en que su uso fue principalmente para:
 - Filtrar errores.
 - Interpretacion de consignas.
 - Indagar sobre librerias.
 - Como compañero de programacion.

## Enlace al Video ##

--Presentacion
[text](https://youtu.be/imwdCPabAsQ)

