/* 
 * File:   SPIfunctions.h
 * Author: David
 *
 * Created on 19 de agosto de 2017, 11:23 PM
 */

#ifndef SPIFUNCTIONS_H
#define	SPIFUNCTIONS_H

#include <xc.h>
#include <stdlib.h>
#include <stdint.h>
#define _XTAL_FREQ 48000000
#define spi_tx(x)   spi_transfer(x)      // sends TX data, ignores return value.
#define spi_rx()    spi_transfer(0xFF)   // sends dummy data, returns RX data.
#define spi_clock() spi_transfer(0xFF)   // send 8 clocks (nobody cares about the data)

#ifdef	__cplusplus
extern "C" {
#endif
    
void SPIbegin(void);
void spi_master(uint8_t clock);
void spi_mode(uint8_t CPOL, uint8_t CPHA, uint8_t sample);

uint8_t spi_transfer(uint8_t x);
void spiWrite(uint8_t b);
void spiWrite16(uint16_t s);
void spiWrite32(uint32_t l);

#ifdef	__cplusplus
}
#endif

#endif	/* SPIFUNCTIONS_H */

