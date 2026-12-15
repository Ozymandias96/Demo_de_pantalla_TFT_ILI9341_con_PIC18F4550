
#include "XPT2046.h"

void xpt2046_init(void) {
  TRISBbits.TRISB6=0;
  TRISBbits.TRISB7=1;
  _widthTouch   = 320;
  _heightTouch  = 240;
  
  setRotationTouch(0);
  setCalibration(120, 1952, 220, 1570);
  
  // assume spi was inited before with a clockDiv of >=16
  // as higher spi clock speed produced inaccurate results

  _cs_touch=0;

  // Issue a throw-away read, with power-down enabled (PD{1,0} == 0b00)
  // Otherwise, ADC is disabled
  spi_transfer(CTRL_HI_Y | CTRL_LO_SER);
  spi_transfer(0); // Flush, just to be sure
  spi_transfer(0);
  _cs_touch=1; 
}
void setRotationTouch(uint8_t rot) {
    rotationTouch = rot;
}
// sets the calibration of the display
 void setCalibration (uint16_t vi1, uint16_t vj1, uint16_t vi2, uint16_t vj2) {
  min_x = vi1;
  max_x = vj1;
  min_y = vi2;
  max_y = vj2;
  /*
   _cal_dx = _widthTouch - 2*CAL_MARGIN;
  _cal_dy = _heightTouch - 2*CAL_MARGIN;

  _cal_vi1 = (int32_t)vi1;
  _cal_vj1 = (int32_t)vj1;
  _cal_dvi = (int32_t)vi2 - vi1;
  _cal_dvj = (int32_t)vj2 - vj1;
  */
}

int isTouching(void) { 
  return (_irq_touch == 0); 
}

uint16_t _readLoop(uint8_t ctrl, uint8_t max_samples) {
  uint16_t prev = 0xffff, cur = 0xffff;
  uint8_t i = 0;
  do {
    prev = cur;
    cur = spi_transfer(0);
    cur = (cur << 4) | (spi_transfer(ctrl) >> 4);  // 16 clocks -> 12-bits (zero-padded at end)
  } while ((prev != cur) && (++i < max_samples));
  return cur;
}
void _getRaw(uint16_t *vi1, uint16_t *vj1) {
  // Implementation based on TI Technical Note http://www.ti.com/lit/an/sbaa036/sbaa036.pdf
  _cs_touch=0;
  spi_transfer( CTRL_HI_X | CTRL_LO_DFR);  // Send first control int
  *vi1 = _readLoop(CTRL_HI_X | CTRL_LO_DFR,  0xff);
  *vj1 = _readLoop(CTRL_HI_Y | CTRL_LO_DFR,  0xff);

  // Turn off ADC by issuing one more read (throwaway)
  // This needs to be done, because PD=0b11 (needed for MODE_DFR) will disable PENIRQ
  spi_transfer(0);  // Maintain 16-clocks/conversion; _readLoop always ends after issuing a control int
  spi_transfer(CTRL_HI_Y | CTRL_LO_SER);
  spi_transfer(0);  // Flush last read, just to be sure
  spi_transfer(0);
  _cs_touch=1;

}


void _getPosition (uint16_t *x, uint16_t *y) {
  uint16_t vi, vj;  
  if (!isTouching()) {
    *x = *y = 0xffff;
  }else{
  _getRaw(&vi, &vj);

  // Map to (un-rotated) display coordinates
  
  if(vi<min_x){ vi=min_x;}
  if(vi>max_x){ vi=max_x;}
  if(vj<min_y){ vj=min_y;}
  if(vj>max_y){ vj=max_y;}
  vi-=min_x;
  vj-=min_y;
 
  *x =(uint16_t)((_widthTouch*(uint32_t)vi)/(max_x-min_x));
  
  *y =(uint16_t)((_heightTouch*(uint32_t)vj)/(max_y-min_y));
  
  //*x = (uint16_t)(_cal_dx * (vj - _cal_vj1) / _cal_dvj + CAL_MARGIN);
  //*y = (uint16_t)(_cal_dy * (vi - _cal_vi1) / _cal_dvi + CAL_MARGIN);
 switch (rotationTouch) {  // TODO double-check
  uint16_t tmpl;
  case 3: //90
    tmpl = (uint16_t)(_widthTouch - *x);
    *x = *y;
    *y = tmpl;
    //swap(x, y);
    break;
  case 0: //180
    *x = (uint16_t)(_widthTouch- *x);
    *y = (uint16_t)(_heightTouch- *y); 
    break;
  case 1: //270
    tmpl = *x;
    *x = (uint16_t)(_heightTouch - *y); 
    *y = tmpl;
    //swap(x, y);
    break;
  case 2: //0
  default:
    // Do nothing
    break;
  }
  }
 
}


