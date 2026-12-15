/* 
 * File:   XPT2046.h
 * Author: David
 *
 * Created on 19 de agosto de 2017, 11:57 PM
 */

#ifndef XPT2046_H
#define	XPT2046_H

#include <xc.h>
#include <stdlib.h>
#include <stdint.h>
#include "SPIfunctions.h"
#define _XTAL_FREQ 48000000

#ifdef	__cplusplus
extern "C" {
#endif

#define _cs_touch PORTBbits.RB6
#define _irq_touch PORTBbits.RB7
    
const uint16_t CAL_MARGIN = 20; // Set to 0: up to the application
const uint8_t CTRL_LO_DFR = 0b0011;
const uint8_t CTRL_LO_SER = 0b0100;
const uint8_t CTRL_HI_X = 0b1001  << 4;
const uint8_t CTRL_HI_Y = 0b1101  << 4;
const uint16_t ADC_MAX = 0x0fff;  // 12 bits

uint16_t _widthTouch, _heightTouch;
uint8_t rotationTouch;
uint32_t min_x, max_x, min_y, max_y;
int32_t _cal_dx, _cal_dy, _cal_dvi, _cal_dvj;
uint16_t _cal_vi1, _cal_vj1;


void xpt2046_init(void);
void setRotationTouch(uint8_t rot);
void setCalibration (uint16_t vi1, uint16_t vj1, uint16_t vi2, uint16_t vj2);
int isTouching(void);
uint16_t _readLoop(uint8_t ctrl, uint8_t max_samples);
void _getRaw(uint16_t *vi, uint16_t *vj);
void _getPosition (uint16_t *x, uint16_t *y);


#ifdef	__cplusplus
}
#endif

#endif	/* XPT2046_H */

