Reto 1: Corrección de errores y API para timers
===

# Objetivo del reto

+ (Partiendo de lo hecho en la práctica 4)
+ Entráis en la empresa Rovimática, y como primer encargo tenéis el arreglar y mejorar el código que se había empleado anteriormente en un montaje.
+ Os dicen que el objetivo es incrementar un contador por una pulsación externa en EINT0 o por un timer de 5 segundos. (como lo hecho en la práctica 4)
PERO
+ dicen que el tiempo no se está contando bien!
+ que el código se lee muy difícil y es complicado de depurar, si podríamos sacar, aprovechando el posible error en el timer, una API a parte para toda la gestión de timers.
+ que en vez del timer0, todo el conteo se haga con el timer1, ya que aunque el error anterior sea corregible le da mal rollo al jefe.
+ que se lo expliquéis al cliente, Joaquín Cuéllar de la UCO, que no tiene ni idea de sistemas empotrados, como habéis realizado todo el proceso, entorno de trabajo, búsqueda de información, pruebas, tropiezos, y resultado.

# Recordad

## Makefile

Editad el Makefile si añadís más ficheros de código de fuente o los renombrais.

### Para flashear mediante el Makefile:
```
make flash
```

Algunas veces la placa falla en programarse, resetearse, etc. Leed el mensaje de vuelta bien y repetid el comando que haya fallado si es necesario.

y recordad el tipo de programador que tenéis, cambiad los comandos según sea el ulink2 o el jlink, en el Makefile:

(si tenéis el programador Keil ulink 2)
```
$ openocd -f interface/cmsis-dap.cfg -f mcb2300.cfg [...]
```

(si tenéis el programador jlink, el de color negro)
```
$ openocd -f interface/jlink.cfg -f mcb2300.cfg [...]
```

### Para borrar todos los binarios y código objeto:
```
make clean
```

## Dependencias nuevas para esta práctica

Necesitaréis instalar un terminal serie, uno clásico que funciona muy bien es minicom:
```
# emerge --ask minicom
```
```
$ sudo apt install minicom
```

Para conectarnos con minicom, habrá que detectar el puerto usb empleado por el conversor, estar en el grupo dialout de usuarios, y el comando será:
```
minicom -D /dev/ttyUSB0 -b 9600
```
\* /dev/ttyUSB= cambiará según como se mapeé el dispositivo

# Licencia

Copyright 2026 Joaquín Cuéllar <p22cupaj@uco.es>

Este código está licenciado bajo Apache2, podéis hacer lo que queráis con él, es vuestro.