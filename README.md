# Demo de pantalla TFT ILI9341 con PIC18F4550

Demo escrita en C para MPLAB X que controla una pantalla TFT ILI9341 de 320 x 240 pixeles desde un PIC18F4550. El proyecto tambien integra un panel tactil resistivo XPT2046 y muestra una interfaz numerica interactiva.

El firmware utiliza SPI por hardware, fuentes graficas incluidas en el proyecto y rutinas propias para dibujar texto, rectangulos, circulos, triangulos y mapas de bits.

## Caracteristicas

- Inicializacion del microcontrolador y de los perifericos.
- Configuracion del PIC18F4550 a 48 MHz mediante el PLL.
- Control de una pantalla ILI9341 por SPI.
- Rotacion de pantalla y conversion de colores RGB a formato RGB565.
- Escritura de texto con varias fuentes graficas.
- Soporte para coordenadas tactiles XPT2046.
- Pantalla de bienvenida.
- Teclado numerico tactil para ingresar hasta seis cifras.
- Funciones adicionales para controlar motores paso a paso, LEDs, rele y buzzer.

## Ejecucion del programa

El flujo principal configurado en `main.c` es:

1. Deshabilita el USB y configura los puertos digitales.
2. Inicializa el SPI, el ILI9341 y el XPT2046.
3. Muestra una pantalla en color lila durante 1.5 segundos.
4. Presenta durante 3 segundos el titulo `Fresadora CNC para fabricacion de PCB`.
5. Carga un panel numerico tactil.
6. Permanece leyendo el panel tactil y procesa las teclas presionadas.

El panel numerico permite ingresar los numeros del 1 al 9 y el 0. La tecla `<=` borra el ultimo digito y `=>` esta reservada como tecla de avance.

El panel admite hasta seis digitos. La pantalla tambien contiene funciones y interfaces desarrolladas para control manual, automatico y movimientos de CNC, aunque varias secciones estan ubicadas despues de un bucle infinito y no forman parte del recorrido activo actual.

## Hardware utilizado

- Microcontrolador PIC18F4550.
- Pantalla TFT ILI9341 compatible con SPI.
- Controlador tactil resistivo XPT2046.
- Oscilador/ cristal externo compatible con la configuracion HSPLL.
- Opcionalmente, entradas y salidas auxiliares para:
  - tres motores paso a paso;
  - LED indicador;
  - buzzer;
  - rele;
  - seleccion de control GUI/GRBL.

## Conexion

Las conexiones estan definidas por las configuraciones de puerto del proyecto. Verifica los nombres con tu modulo antes de alimentar el circuito.

### SPI, ILI9341 y XPT2046

| Senal | PIC18F4550 | Uso |
|---|---|---|
| SCK | RB1 | SPI |
| SDI/MISO | RB0 | Entrada SPI |
| SDO/MOSI | RC7 | Salida SPI |
| ILI9341 CS | RB3 | Chip select de la pantalla |
| ILI9341 DC | RB5 | Comando/datos |
| ILI9341 RST | RB4 | Reset |
| Tactil CS | RB6 | Chip select del XPT2046 |
| Tactil IRQ | RB7 | Detecta una pulsacion |

Los modulos ILI9341 y XPT2046 comparten SCK, entrada y salida SPI. Los seleccionan sus propias senales CS.

### Entradas y salidas auxiliares

| Senal | Puerto |
|---|---|
| enable GUI | RC6 |
| LED rojo | RC0 |
| Buzzer | RC1 |
| Rele | RC2 |
| Direccion eje X | RD7 |
| Step eje X | RD6 |
| Direccion eje Y | RD5 |
| Step eje Y | RD4 |
| Direccion eje Z | RD3 |
| Step eje Z | RD2 |
| Control GUI | RD1 |
| Control GRBL | RD0 |

### Alimentacion

- Alimenta el PIC segun las especificaciones de tu modulo y su placa.
- Conecta todas las referencias GND.
- Si la pantalla necesita 5 V o tiene regulador, alimentala segun su placa.
- Manteniendo compatibilidad de niveles logicos: algunos modulos TFT requieren 3.3 V en sus senales.
- No uses el firmware para alimentar motores directamente. Se requieren drivers de motores paso a paso y una fuente adecuada.

## Configuracion del compilador

La configuracion del proyecto es para:

- MPLAB X IDE v5.50.
- MPLAB XC8 v2.32.
- Pic Kit, ICD o otro programador compatible.
- Microchip PIC18Fxxxx DFP 1.2.26.

El archivo generado `.hex` se encuentra en:

```text
dist/default/production/Ili9341.X.production.hex
```

La frecuencia objetivo configurada es 48 MHz. Los fusibles incluyen:

- `FOSC = HSPLL_HS`
- `PLLDIV = 5`
- `CPUDIV = OSC1_PLL2`
- `USBDIV = 1`
- Watchdog deshabilitado.
- Brown-out deshabilitado.
- LVP deshabilitado.

## Como compilar

1. Abre `Ili9341.X` en MPLAB X.
2. Verifica la herramienta de compilacion y el compilador XC8.
3. Selecciona la configuracion `default`.
4. Ejecuta `Clean and Build Project`.
5. Programa el archivo `.hex` generado con el programador configurado.

Desde una consola configurada en MPLAB X tambien puede usarse el Makefile del proyecto.

## Archivos principales

| Archivo | Contenido |
|---|---|
| `main.c` | Programa principal, interfaces, teclado tactil y rutinas de demostracion |
| `Begin.c` / `Begin.h` | Inicializacion de puertos y control de motores auxiliares |
| `SPIfunctions.c` / `.h` | Inicializacion y transferencia SPI |
| `ili9341.c` / `.h` | Driver ILI9341, colores, texto y primitivas graficas |
| `XPT2046.c` / `.h` | Lectura y calibracion tactil |
| `gfcfont.h` | Tipos y estructuras para fuentes graficas |
| `FreeMono9pt7b.h` | Fuente grafica FreeMono de 9 puntos |
| `FreeMono12pt7b.h` | Fuente grafica FreeMono de 12 puntos |
| `FreeSerifBold12pt7b.h` | Fuente grafica FreeSerif Bold de 12 puntos |
| `iconoSalir.h` | Icono RGB utilizado en interfaces auxiliares |

## API de dibujo

El modulo `ili9341` incluye funciones como:

- `fillScreen(...)`
- `setRotation(...)`
- `setCursor(...)`
- `setFont(...)`
- `setTextColor(...)`
- `printText(...)`
- `printNum(...)`
- `drawPixel(...)`
- `drawLine(...)`
- `drawRect(...)` y `fillRect(...)`
- `drawCircle(...)` y `fillCircle(...)`
- `drawRoundRect(...)` y `fillRoundRect(...)`
- `drawTriangle(...)` y `fillTriangle(...)`
- `drawRGBBitmap(...)`
- `invertDisplay(...)`
- `scrollTo(...)`

Los colores pueden expresarse con constantes ILI9341 o generarse con `color565(r, g, b)`.

## Touch y calibracion

`xpt2046_init()` establece los limites tactiles iniciales y la rotacion actual. Estos valores deben ajustarse si el modelo de pantalla y tactil utiliza una orientacion diferente:

```c
setCalibration(120, 1952, 220, 1570);
setRotationTouch(0);
```

Para obtener coordenadas sin transformar puede usarse `_getRaw()`. Para obtener coordenadas de pantalla puede usarse `_getPosition()`. La orientacion actual esta configurada como:

- `setRotation(0)` para el ILI9341.
- `setRotationTouch(0)` para el XPT2046.

Si el tactil no responde a los botones exactos, comprueba primero el MISO, el IRQ y la calibracion.

## Nota sobre el estado del codigo

El archivo `main.c` contiene varias demostraciones y pruebas comentadas. El recorrido activo finaliza en el bucle principal de lectura tactil del panel numerico, por lo que el codigo posterior al bucle no se ejecutara normalmente.

La implementacion incluye funciones relacionadas con CNC y motores paso a paso, pero requiere completar las conexiones, los ajustes de temporizadores y la logica de movimiento para cada maquina concreta.
