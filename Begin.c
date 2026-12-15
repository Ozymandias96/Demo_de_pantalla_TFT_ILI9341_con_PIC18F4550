
#include "Begin.h"

void Inicializar(){
    UCONbits.USBEN=0;
    UCFGbits.UTRDIS=1;
    ADCON0=0;
    ADCON1 = 0x0F; 
    
    /*
    TRISBbits.RB2 = 1;
    INTCON3bits.INT2IE = 1; //Habilitar INT0
    INTCON2bits.INTEDG2 = 0; //Interrupción se activa en flanco de baj
    INTCONbits.GIE = 1; //Habilitando interrupciones
    */
    
    TRISA=0b00111111;
    
    TRISCbits.RC0=0;
    TRISCbits.RC1=0;
    TRISCbits.RC2=0;
    TRISCbits.RC6=0;
    
    TRISDbits.RD0=0;
    TRISDbits.RD1=0;
    TRISDbits.RD2=0;
    TRISDbits.RD3=0;
    TRISDbits.RD4=0;
    TRISDbits.RD5=0;
    TRISDbits.RD6=0;
    TRISDbits.RD7=0;
    
    TRISEbits.RE0=0;
    TRISEbits.RE1=0;
    TRISEbits.RE2=0;
    LATEbits.LATE0=1;
    PORTEbits.RE1=1;
    PORTEbits.RE1=1;
    
    ledRed =1;
    buzer =1;
    rele=1;
    
    dirX = 0;
    stepX = 0;
    dirY = 0;
    stepY = 0;
    dirZ = 0;
    stepZ = 0;

    enableGUI=1;
    ctrlGrbl=1;
    ctrlGUI=0;
    
    __delay_ms(10);
}
void EjecutarMov(int dist, int direc, int motorPAP){
    ctrlGrbl=0;
    ctrlGUI=1;
    __delay_ms(5);
    enableGUI=0;
    __delay_ms(5);
    int pasos=(dist/2)*5;
    if(direc==10){
        switch(motorPAP){
            case 1:
              dirX=0;
              break;
            case 2:
              dirY=0;
              break;
            case 3:
              dirZ=0;
              break;
        
        }
    }else if(direc==20){
        switch(motorPAP){
            case 1:
              dirX=1;
              break;
            case 2:
              dirY=1;
              break;
            case 3:
              dirZ=1;
              break;
        
        }
    }
    
    if(direc==10||direc==20){
        for(int x=0; x<pasos; x++){ 
        switch(motorPAP){
            case 1:
              stepX=1;
              break;
            case 2:
              stepY=1;
              break;
            case 3:
              stepZ=1;
              break;
        
        }
        __delay_us(1500);
        switch(motorPAP){
            case 1:
              stepX=0;
              break;
            case 2:
              stepY=0;
              break;
            case 3:
              stepZ=0;
              break;
        
        }
        __delay_us(1500);
        }
    } 
    enableGUI=1;
    __delay_ms(5);
    ctrlGUI=0;
    __delay_ms(5);
    ctrlGrbl=1;
    __delay_ms(5);
}

int BotonPres(uint16_t pocX, uint16_t pocY, uint16_t centerX, uint16_t centerY, uint16_t lenght){
        if((pocX<(centerX+(lenght/2)))&&(pocX>(centerX-(lenght/2)))){
            if((pocY<(centerY+(lenght/2)))&&(pocY>(centerY-(lenght/2)))){
                return 1;
            }else{
                return 0;
            }
        }else{
            return 0;
        }
}
