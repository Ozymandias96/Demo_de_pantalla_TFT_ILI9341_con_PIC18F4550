/* 
 * File:   Begin.h
 * Author: David
 *
 * Created on 21 de noviembre de 2017, 10:24 AM
 */

#ifndef BEGIN_H
#define	BEGIN_H

#include <xc.h>
#include <stdlib.h>
#include <stdint.h>
#define _XTAL_FREQ 48000000

#ifdef	__cplusplus
extern "C" {
#endif
    
#define enableGUI PORTCbits.RC6
#define dirX PORTDbits.RD7
#define stepX PORTDbits.RD6
#define dirY PORTDbits.RD5
#define stepY PORTDbits.RD4
#define dirZ PORTDbits.RD3
#define stepZ PORTDbits.RD2
#define ctrlGUI PORTDbits.RD1    
#define ctrlGrbl PORTDbits.RD0
   
#define ledRed PORTCbits.RC0
#define buzer PORTCbits.RC1
#define rele PORTCbits.RC2

#define Horario 10
#define Antihorario 20
    

void Inicializar(void);
void EjecutarMov(int dist, int direc, int motorPAP);
int BotonPres(uint16_t pocX, uint16_t pocY, uint16_t centerX, uint16_t centerY, uint16_t lenght);   

#ifdef	__cplusplus
}
#endif

#endif	/* BEGIN_H */

