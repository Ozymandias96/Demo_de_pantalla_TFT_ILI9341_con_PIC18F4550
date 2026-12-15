/*
 * File:   main.c
 * Author: Usuario
 *
 * Created on 4 de diciembre de 2021, 12:21 AM
 */


// CONFIG1L
#pragma config PLLDIV = 5     // PLL Prescaler Selection bits (No prescale (4 MHz oscillator input drives PLL directly))
#pragma config CPUDIV = OSC1_PLL2// System Clock Postscaler Selection bits ([Primary Oscillator Src: /1][96 MHz PLL Src: /2])
#pragma config USBDIV = 1       // USB Clock Selection bit (used in Full-Speed USB mode only; UCFG:FSEN = 1) (USB clock source comes directly from the primary oscillator block with no postscale)

// CONFIG1H
#pragma config FOSC = HSPLL_HS     // Oscillator Selection bits (XT oscillator (XT))
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       // Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)

// CONFIG2L
#pragma config PWRT = ON       // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOR = OFF         // Brown-out Reset Enable bits (Brown-out Reset enabled in hardware only (SBOREN is disabled))
#pragma config BORV = 3         // Brown-out Reset Voltage bits (Minimum setting 2.05V)
#pragma config VREGEN = OFF     // USB Voltage Regulator Enable bit (USB voltage regulator disabled)

// CONFIG2H
#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))
#pragma config WDTPS = 32768    // Watchdog Timer Postscale Select bits (1:32768)

// CONFIG3H
#pragma config CCP2MX = ON      // CCP2 MUX bit (CCP2 input/output is multiplexed with RC1)
#pragma config PBADEN = OFF     // PORTB A/D Enable bit (PORTB<4:0> pins are configured as digital I/O on Reset)
#pragma config LPT1OSC = OFF    // Low-Power Timer 1 Oscillator Enable bit (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)

// CONFIG4L
#pragma config STVREN = OFF      // Stack Full/Underflow Reset Enable bit (Stack full/underflow will cause Reset)
#pragma config LVP = OFF        // Single-Supply ICSP Enable bit (Single-Supply ICSP disabled)
#pragma config ICPRT = OFF      // Dedicated In-Circuit Debug/Programming Port (ICPORT) Enable bit (ICPORT disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))

// CONFIG5L
#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000800-001FFFh) is not code-protected)
#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) is not code-protected)
#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) is not code-protected)
#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) is not code-protected)

// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) is not code-protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM is not code-protected)

// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000800-001FFFh) is not write-protected)
#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) is not write-protected)
#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) is not write-protected)
#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) is not write-protected)

// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) are not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot block (000000-0007FFh) is not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM is not write-protected)

// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000800-001FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) is not protected from table reads executed in other blocks)

// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot block (000000-0007FFh) is not protected from table reads executed in other blocks)

#define _XTAL_FREQ 48000000

#include <xc.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "Begin.h"
#include "SPIfunctions.h"
#include "XPT2046.h"
#include "ili9341.h"
#include "gfcfont.h"
#include "FreeMono9pt7b.h"
#include "FreeMono12pt7b.h"
#include "FreeSerifBold12pt7b.h"
//#include "logoSenati.h"
#include "iconoSalir.h"


void panelNumerico(void);
void tactilPanelNumerico(uint16_t px, uint16_t py);
uint8_t botonTactil(uint16_t poscx, uint16_t poscy, uint16_t x, uint16_t y, uint16_t margen);
uint8_t numero[10]; 
int displayN=0;
   
void ejecutarMovimiento(uint16_t dist, uint8_t giro);
void screenControlManual(void);
void screenControlAuto(void);

const uint16_t panelNumericoT[]={
    //boton1  boton2    boton3    boton4 
    60, 100, 125, 100, 190, 100, 255, 100,
    //boton5  boton6    boton7    boton8
    60, 140, 125, 140, 190, 140, 255, 144,
    //boton<=  boton9   boton0    boton=>
    60, 184, 125, 184, 190, 184, 255, 186,  
};

uint32_t tiempoTrans=0;

void main(void) {
    /*
   Inicializar(); 
   SPIbegin();
   ili9341_begin();
   setRotation(0);
   fillScreen(color565(164, 149, 215));
   __delay_ms(1500);
   //while(1);
   setFont(&FreeSerifBold12pt7b);
   fillScreen(color565(226, 226, 226));
   setTextColor(color565(255, 127, 39));
   setCursor(45, 19);
   printText("Control Maquina CNC");

   fillRoundRect(30, 35, 120, 80, 10, color565(0, 255, 64));
   fillRoundRect(175, 35, 120, 80, 10, color565(60, 191, 255));
   fillRoundRect(30, 145, 120, 80, 10, color565(255, 255, 6));
   fillRoundRect(175, 145, 120, 80, 10, color565(239, 97, 111));
   drawRoundRect(30, 35, 120, 80, 10, color565(0, 0, 0));
   drawRoundRect(175, 35, 120, 80, 10, color565(0, 0, 0));
   drawRoundRect(30, 145, 120, 80, 10, color565(0, 0, 0));
   drawRoundRect(175, 145, 120, 80, 10, color565(0, 0, 0));
   
   setTextColor(color565(128, 0, 255));
   setCursor(49, 80);
   printText("Ajustes");
   setCursor(194, 80);
   printText("Revision");
   setCursor(49, 180);
   printText("Control");
   setCursor(49, 199);
   printText("Manual");
   setCursor(194, 180);
   printText("Control");
   setCursor(205, 199);
   printText(" Auto ");
   __delay_ms(3000);
   fillScreen(ILI9341_WHITE);
   drawRGBBitmap(135, 50, senati, 50, 44);
   drawRoundRect(1, 140, 310, 25, 4, ILI9341_BLUE);
   while(1){
       //di(); // disable all interrupts
       
       __delay_ms(500);
       // ei();
   }*/
   Inicializar(); 
   SPIbegin();
   ili9341_begin();
   xpt2046_init();
   setRotation(0);
   setRotationTouch(0);
   fillScreen(color565(164, 149, 215));
   __delay_ms(1500);
   fillScreen(ILI9341_WHITE);
   setFont(&FreeSerifBold12pt7b);
   setTextColor(ILI9341_BLUE);
   setCursor(20, 60);
   printText("      Fresadora  CNC ");
   setCursor(20, 85);
   printText(" para fabricacion de PCB");
   __delay_ms(3000);
   panelNumerico();
   //drawRGBBitmap(135, 50, senati, 50, 44);
   
   
   uint16_t posX=0, posY=0; 
   setFont(&FreeMono9pt7b); 
   while(1){
       
       if(isTouching()){ 
         _getPosition(&posX, &posY);
        if((posX!=0xffff)&&(posY!=0xffff)){
            /*
             setTextColor(ILI9341_BLACK);
             setCursor(100, 40); 
             printNum(posX, 10);
             printText(" x ");   
             printNum(posY, 10);
             __delay_ms(500);
             setTextColor(ILI9341_WHITE);
             setCursor(100, 40);
             printNum(posX, 10);
             printText(" x ");   
             printNum(posY, 10); 
             */
            tactilPanelNumerico(posX, posY);
        }   
       }
   }
   __delay_ms(2000);
   setFont(&FreeSerifBold12pt7b);
   fillScreen(color565(226, 226, 226));
   setTextColor(color565(255, 127, 39));
   setCursor(45, 19);
   printText("Control Maquina CNC");

   fillRoundRect(30, 35, 120, 80, 10, color565(0, 255, 64));
   fillRoundRect(175, 35, 120, 80, 10, color565(60, 191, 255));
   fillRoundRect(30, 145, 120, 80, 10, color565(255, 255, 6));
   fillRoundRect(175, 145, 120, 80, 10, color565(239, 97, 111));
   drawRoundRect(30, 35, 120, 80, 10, color565(0, 0, 0));
   drawRoundRect(175, 35, 120, 80, 10, color565(0, 0, 0));
   drawRoundRect(30, 145, 120, 80, 10, color565(0, 0, 0));
   drawRoundRect(175, 145, 120, 80, 10, color565(0, 0, 0));
   
   setTextColor(color565(128, 0, 255));
   setCursor(49, 80);
   printText("Ajustes");
   setCursor(194, 80);
   printText("Revision");
   setCursor(49, 180);
   printText("Control");
   setCursor(49, 199);
   printText("Manual");
   setCursor(194, 180);
   printText("Control");
   setCursor(205, 199);
   printText(" Auto ");

   __delay_ms(2000);
   
   setFont(&FreeMono9pt7b);
   fillScreen(ILI9341_WHITE);
   uint16_t colorForm=color565(100, 255, 255);
   fillRoundRect(0, 200, 159, 40, 10, colorForm);
   drawRoundRect(0, 200, 159, 40, 10, ILI9341_ORANGE);
   fillRoundRect(155, 0, 60, 55, 7, colorForm);
   drawRoundRect(155, 0, 60, 55, 7, ILI9341_ORANGE);
   fillRoundRect(155, 120, 60, 55, 7, colorForm);
   fillRoundRect(120, 60, 60, 55, 7, colorForm);
   fillRoundRect(190, 60, 60, 55, 7, colorForm);
   
   fillRoundRect(258, 15, 56, 55, 7, colorForm);
   fillRoundRect(258, 105, 56, 55, 7, colorForm);
   
   fillTriangle(65, 0, 100, 50, 30, 50, colorForm);
   fillTriangle(65, 140, 100, 90, 30, 90, colorForm);
   fillCircle(30, 155, 20, colorForm);
   fillCircle(100, 155, 20, colorForm);
   
   //Contornos
   fillRoundRect(2, 202, 155, 36, 8, ILI9341_WHITE);
   drawRoundRect(0, 200, 159, 40, 10, ILI9341_GREEN);
   fillRoundRect(32, 57, 66, 26, 3, ILI9341_WHITE);
   drawRoundRect(30, 55, 70, 30, 5, ILI9341_GREEN);
   drawCircle(30, 155, 20, ILI9341_RED);
   drawCircle(100, 155, 20, ILI9341_RED);
   
   //Icono salir
   

   //Textos
   setFont(&FreeMono12pt7b);
   setTextColor(color565(255, 127, 39));
   setCursor(60, 40);
   printText("+");
   setCursor(59, 115);
   printText("-");
   
   setCursor(175, 30);
   printText("Y+");
   setCursor(175, 155);
   printText("Y-");
   setCursor(142, 95);
   printText("X-");
   setCursor(210, 95);
   printText("X+");
   setCursor(275, 48);
   printText("Z+");
   setCursor(275, 140);
   printText("Z-");
   
   setFont(&FreeMono9pt7b);
   setTextColor(ILI9341_GREEN);
   setCursor(18, 190);
   printText("Mm    Pulg");
   drawRGBBitmap(262, 185, salir, 50, 50);
           
   
   
   
    
   
   uint16_t contador1=0, numero1, raiz;
   while(1){  
       fillScreen(ILI9341_WHITE);
       setFont(&FreeMono9pt7b);
       setTextColor(ILI9341_BLACK);
       setCursor(50, 50); 
       T0CON=0b00000001;
       TMR0=0;
       T0CONbits.TMR0ON=1;
       raiz = sqrt(339945);
       raiz*=15.33;
       T0CONbits.TMR0ON=0;
       numero1=TMR0;
       numero1*=0.3334;
       printNum(numero1, 10);
       setCursor(100, 50); 
       printNum(raiz, 10);
       __delay_ms(2000);
   }
   
    posX=0, posY=0; 
   setFont(&FreeMono9pt7b);     
    while(1){
     if(isTouching()){ 
        /* for(int i=0; i<3000; i++){
         buzer=1;
         __delay_us(50);
         buzer=0;
         __delay_us(800);
         }*/
      //Prueba de datos de la pantalla touch
      /* _getRaw(&posX, &posY);
       if((posX!=0xffff)&&(posY!=0xffff)){

        setTextColor(ILI9341_MAGENTA);  
        setCursor(25, 225); 
        printNum(posX, 10);
        printText(" x ");   
        printNum(posY, 10);
        __delay_ms(1000);
        setTextColor(ILI9341_WHITE);
        setCursor(25, 225);     
        printNum(posX, 10);
        printText(" x ");   
        printNum(posY, 10);
       }*/

       _getPosition(&posX, &posY);
       if((posX!=0xffff)&&(posY!=0xffff)){ 
        setTextColor(ILI9341_MAGENTA);
        setCursor(25, 225); 
        printNum(posX, 10);
        printText(" x ");   
        printNum(posY, 10);
        __delay_ms(500);
        setTextColor(ILI9341_WHITE);
        setCursor(25, 225);
        printNum(posX, 10);
        printText(" x ");   
        printNum(posY, 10); 
       } 
      }
    }
    return;
}

void panelNumerico(void){
    fillScreen(ILI9341_BLACK);
    setTextColor(ILI9341_ORANGE);
    fillRoundRect(5, 5, 310, 230, 20, ILI9341_WHITE);
    drawRoundRect(5, 5, 310, 230, 20, ILI9341_BLUE);
    drawRect(32, 20, 255, 40, ILI9341_DARKGREEN);
    
    int tecla=1;
    for(int fila = 80; fila < 175; fila+=45){
        for (int columna = 32; columna < 230; columna+=65) {    
            fillRoundRect(columna, fila, 60, 40, 8, ILI9341_LIGHTGREY);
            setCursor(columna+24, fila+25);
            if(tecla==9){
              setCursor(columna+12, fila+25);
              printText("<="); 
            }else if(tecla==10){
              printText("9"); 
            }else if (tecla==11){
              printText("0");  
            }else if (tecla==12){
              setCursor(columna+15, fila+25);
              printText("=>"); 
            }else if(tecla<9){
            printNum(tecla, 10);
            }
            tecla++;
        }
    } 
}
void tactilPanelNumerico(uint16_t px, uint16_t py){
    setFont(&FreeMono9pt7b); 
    uint8_t i;
    for (i = 0; i < 12; i++) {
        if(botonTactil(px, py, panelNumericoT[i*2], panelNumericoT[(i*2)+1], 15)){
            if(displayN<6){
                if(i<8){
                    setTextColor(ILI9341_BLACK);
                    setCursor(50+(displayN*9), 40); 
                    printNum(i+1, 10);
                    numero[displayN]=i+1;
                    displayN++;
                }
                if(i==9){
                    setTextColor(ILI9341_BLACK);
                    setCursor(50+(displayN*9), 40); 
                    printNum(i, 10);
                    numero[displayN]=i;
                    displayN++;
                }
                if(i==10){
                    setTextColor(ILI9341_BLACK);
                    setCursor(50+(displayN*9), 40); 
                    printNum(0, 10);
                    numero[displayN]=0;
                    displayN++;
                }
            }
            if(i==8){
                setTextColor(ILI9341_WHITE);
                displayN--;
                if(displayN<0) displayN=0;
                setCursor(50+(displayN*9), 40);
                printNum(numero[displayN], 10);  
            }
            __delay_ms(200);
        }
    }

    
}

uint8_t botonTactil(uint16_t poscx, uint16_t poscy, uint16_t x, uint16_t y, uint16_t margen){
    uint8_t estado=0;
    if((poscx<(x+margen))&&(poscx>(x-margen))){
        if((poscy<(y+margen))&&(poscy>(y-margen))){
            estado=1;
        } 
    }
    return estado;
}

void ejecutarMovimiento(uint16_t dist, uint8_t giro){
    tiempoTrans=0;
    T0CON=0b00000001;
    T1CON=0b10110000;
}

void __interrupt() temporizadores(){
    if(INTCONbits.TMR0IF){
       tiempoTrans++; 
    }
}