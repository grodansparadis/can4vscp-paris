/* ******************************************************************************
 * xc8-compat.c
 *
 * Replacements for the parts of the PIC18 peripheral library (plib) and the
 * XC8 1.x library that this firmware uses. See xc8-compat.h.
 * ******************************************************************************/

#include "xc8-compat.h"

/* --------------------------------------------------------------------------
 * Timer0
 */

void OpenTimer0(uint8_t config)
{
    T0CON = (0x7f & config);     /* Configure, but don't start yet */
    TMR0H = 0;
    TMR0L = 0;
    INTCONbits.TMR0IF = 0;
    INTCONbits.TMR0IE = (config & 0x80) ? 1 : 0;
    T0CONbits.TMR0ON = 1;
}

void WriteTimer0(uint16_t value)
{
    TMR0H = (uint8_t)(value >> 8);   /* Latched until TMR0L is written */
    TMR0L = (uint8_t)value;
}

uint16_t ReadTimer0(void)
{
    uint8_t low = TMR0L;             /* Reading TMR0L latches TMR0H */
    return ((uint16_t)TMR0H << 8) | low;
}

void CloseTimer0(void)
{
    T0CONbits.TMR0ON = 0;
    INTCONbits.TMR0IE = 0;
}

/* --------------------------------------------------------------------------
 * A/D converter
 */

#if defined(_18F2580)

void OpenADC(uint8_t config, uint8_t config2, uint8_t portconfig)
{
    ADCON0 = 0;
    ADCON2 = 0;
    ADCON0 = (config2 >> 1) & 0b00111100;           /* Channel */
    ADCON1 = (portconfig & 0b00001111) |            /* Analog pins */
             ((config2 << 4) & 0b00110000);         /* Vref */
    ADCON2 = (config & 0b10000000) |                /* Result format */
             ((config >> 4) & 0b00000111) |         /* Conversion clock */
             ((config << 2) & 0b00111000);          /* Acquisition time */
    if (config2 & 0b10000000) {                     /* Interrupt */
        PIR1bits.ADIF = 0;
        PIE1bits.ADIE = 1;
        INTCONbits.PEIE = 1;
    }
    ADCON0bits.ADON = 1;
}

#else

void OpenADC(uint8_t config, uint8_t config2, uint8_t config3)
{
    ADCON0 = 0;
    ADCON1 = 0;
    ADCON2 = 0;
    ADCON0 = config2 & 0b01111100;                  /* Channel */
    ADCON1 = config3;                               /* Vref, trigger, negative channel */
    ADCON2 = (config & 0b10000000) |                /* Result format */
             ((config >> 4) & 0b00000111) |         /* Conversion clock */
             ((config << 2) & 0b00111000);          /* Acquisition time */
    if (config2 & 0b10000000) {                     /* Interrupt */
        PIR1bits.ADIF = 0;
        PIE1bits.ADIE = 1;
        INTCONbits.PEIE = 1;
    }
    ADCON0bits.ADON = 1;
}

#endif

void CloseADC(void)
{
    ADCON0bits.ADON = 0;
    PIE1bits.ADIE = 0;
}

void ConvertADC(void)
{
    ADCON0bits.GO = 1;
}

uint8_t BusyADC(void)
{
    return ADCON0bits.GO ? 1 : 0;
}

uint16_t ReadADC(void)
{
    return ((uint16_t)ADRESH << 8) | ADRESL;
}

/* --------------------------------------------------------------------------
 * Data EEPROM
 */

static void eeprom_select(uint16_t addr)
{
    while (EECON1bits.WR);           /* Wait for a write in progress */
#if defined(_18F2580)
    EEADR = (uint8_t)addr;           /* 256 bytes */
#else
    EEADRH = (uint8_t)((addr >> 8) & 0x03);  /* 1024 bytes */
    EEADR = (uint8_t)addr;
#endif
    EECON1bits.EEPGD = 0;            /* Data EEPROM */
    EECON1bits.CFGS = 0;
}

uint8_t compat_eeprom_read(uint16_t addr)
{
    eeprom_select(addr);
    EECON1bits.RD = 1;
    NOP();
    NOP();
    return EEDATA;
}

/* Returns when the byte is written, like the XC8 1.x eeprom_write() */
void compat_eeprom_write(uint16_t addr, uint8_t value)
{
    uint8_t gie;

    eeprom_select(addr);
    EEDATA = value;
    EECON1bits.WREN = 1;

    gie = INTCONbits.GIE;
    INTCONbits.GIE = 0;              /* The unlock sequence must not be interrupted */
    EECON2 = 0x55;
    EECON2 = 0xAA;
    EECON1bits.WR = 1;
    INTCONbits.GIE = gie;

    while (EECON1bits.WR);
    EECON1bits.WREN = 0;
}
