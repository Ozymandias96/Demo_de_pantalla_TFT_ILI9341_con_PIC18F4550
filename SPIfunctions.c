
#include "SPIfunctions.h"


void SPIbegin(void){
     TRISCbits.RC7=0;
     TRISBbits.RB1=0;
     TRISBbits.RB0=1;
     SSPCON1=0b00000001;
     SSPSTATbits.CKE=1;
     SSPSTATbits.SMP=1;
     SSPCON1bits.SSPEN=1;
}
void spi_enable(void)    // Enable SSP port and set TRIS register
{
 SSPCON1bits.SSPEN=1;   // Enable SPI port
}
// Sets clock frequency for SPI in master mode 
// clock (TMR2/2) =3 (Fosc/64) =2 (Fosc/16)  =1 (Fosc/4)=0
void spi_master(uint8_t clock) 
{
 SSPCON1 = (SSPCON1 & 0xF0) | clock;
}

void spi_mode(uint8_t CPOL, uint8_t CPHA, uint8_t sample)  
{
 SSPCON1bits.CKP=CPOL; SSPSTATbits.CKE=1-CPHA;
 SSPSTATbits.SMP=sample;
}

uint8_t spi_transfer(uint8_t x)   
{
 SSPBUF = x;  while(SSPSTATbits.BF==0);  return(SSPBUF);
}

void spiWrite(uint8_t b) {
    spi_transfer(b);
}

void spiWrite16(uint16_t s){
    spiWrite((s) >> 8); 
    spiWrite(s);
}
void spiWrite32(uint32_t l){
    spiWrite((l) >> 24); 
    spiWrite((l) >> 16); 
    spiWrite((l) >> 8);
    spiWrite(l);
}