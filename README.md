# PWL Signal Designer

Una herramienta gráfica de escritorio desarrollada en **C++** y **SFML** diseñada para simplificar la creación de señales personalizadas **Piecewise Linear (PWL)**. Ideal para su uso en simuladores de circuitos como Multisim, LTspice y PSpice.

##  Descripción

En el diseño electrónico, las señales PWL (*Piecewise Linear*) son fundamentales para simular comportamientos que las fuentes estándar (seno, cuadrada, pulso) no pueden replicar. Sin embargo, crear manualmente las coordenadas de tiempo y voltaje en archivos de texto es un proceso lento y propenso a errores.

Este software ofrece una interfaz visual donde el usuario puede dibujar la forma de onda mediante puntos y segmentos. El programa gestiona automáticamente la lógica de marcas de tiempo y exporta un archivo *.txt 
La forma de la señal se modifica haciendo click derecho para agregar punto, click izquierdo para mover los puntos y click central para eliminar punto. Ademas, cabe la posibilidad de insertar una imagen de fondo para aclcar la forma desde una imagen.
 

## 📋 Compilación e Instalación

### Requisitos:
* Compilador compatible con C++17 (GCC, Clang o MSVC).
* Librerías SFML instaladas en el sistema.

### Instrucciones:
1. Clonar el repositorio:
   ```bash
   git clone https://github.com/lLuispD/PWL_gen.git
   cd pwl-signal-designer