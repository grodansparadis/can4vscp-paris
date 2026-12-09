/* ******************************************************************************
 * xc8-compat.h
 *
 * Replacements for the parts of the PIC18 peripheral library (plib) and the
 * XC8 1.x library that this firmware uses. plib is not part of XC8 2.x and
 * later.
 *
 * The functions do what the XC8 1.21 plib functions did for the
 * PIC18F2580 (ADC_V5, TMR_V2, EEP_V2) and the PIC18F2xK80 (ADC_V13_2,
 * TMR_V7_2, EEP_V3), and the constants have the same values, so the
 * calls in the firmware are unchanged.
 * ******************************************************************************/

#ifndef XC8_COMPAT_H
#define XC8_COMPAT_H

#include <xc.h>
#include <stdint.h>

/* Types and values from the old headers */
#ifndef BOOL_DEFINED
#define BOOL_DEFINED
typedef unsigned char BOOL;
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

/* Old spellings of the XC8 built in macros */
#ifndef ClrWdt
#define ClrWdt() CLRWDT()
#endif
#ifndef Reset
#define Reset() RESET()
#endif
#ifndef Nop
#define Nop() NOP()
#endif
#ifndef Sleep
#define Sleep() SLEEP()
#endif

/* --------------------------------------------------------------------------
 * Timer0 (plib timers.h, same values on both devices)
 */
#define TIMER_INT_OFF   0b01111111
#define TIMER_INT_ON    0b11111111
#define T0_8BIT         0b11111111
#define T0_16BIT        0b10111111
#define T0_SOURCE_EXT   0b11111111
#define T0_SOURCE_INT   0b11011111
#define T0_EDGE_FALL    0b11111111
#define T0_EDGE_RISE    0b11101111
#define T0_PS_1_1       0b11111111
#define T0_PS_1_2       0b11110000
#define T0_PS_1_4       0b11110001
#define T0_PS_1_8       0b11110010
#define T0_PS_1_16      0b11110011
#define T0_PS_1_32      0b11110100
#define T0_PS_1_64      0b11110101
#define T0_PS_1_128     0b11110110
#define T0_PS_1_256     0b11110111

void OpenTimer0(uint8_t config);
void WriteTimer0(uint16_t value);
uint16_t ReadTimer0(void);
void CloseTimer0(void);

/* --------------------------------------------------------------------------
 * A/D converter (plib adc.h)
 */
#define ADC_FOSC_2      0b10001111
#define ADC_FOSC_4      0b11001111
#define ADC_FOSC_8      0b10011111
#define ADC_FOSC_16     0b11011111
#define ADC_FOSC_32     0b10101111
#define ADC_FOSC_64     0b11101111
#define ADC_FOSC_RC     0b11111111

#define ADC_RIGHT_JUST  0b11111111
#define ADC_LEFT_JUST   0b01111111

#define ADC_0_TAD       0b11110001
#define ADC_2_TAD       0b11110011
#define ADC_4_TAD       0b11110101
#define ADC_6_TAD       0b11110111
#define ADC_8_TAD       0b11111001
#define ADC_12_TAD      0b11111011
#define ADC_16_TAD      0b11111101
#define ADC_20_TAD      0b11111111

#define ADC_INT_ON      0b11111111
#define ADC_INT_OFF     0b01111111

#if defined(_18F2580)

/* ADC_V5: OpenADC(config, config2, portconfig) */
#define ADC_CH0         0b10000111
#define ADC_CH1         0b10001111
#define ADC_CH2         0b10010111
#define ADC_CH3         0b10011111
#define ADC_CH4         0b10100111
#define ADC_CH5         0b10101111
#define ADC_CH6         0b10110111
#define ADC_CH7         0b10111111
#define ADC_CH8         0b11000111
#define ADC_CH9         0b11001111
#define ADC_CH10        0b11010111

#define ADC_REF_VDD_VREFMINUS   0b11111110
#define ADC_REF_VREFPLUS_VREFMINUS 0b11111111
#define ADC_REF_VREFPLUS_VSS    0b11111101
#define ADC_REF_VDD_VSS         0b11111100
#define ADC_VREFPLUS_VDD        ADC_REF_VDD_VREFMINUS
#define ADC_VREFMINUS_VSS       ADC_REF_VREFPLUS_VSS

#define ADC_0ANA        0b11111111
#define ADC_1ANA        0b11111110
#define ADC_2ANA        0b11111101
#define ADC_3ANA        0b11111100
#define ADC_4ANA        0b11111011
#define ADC_5ANA        0b11111010
#define ADC_6ANA        0b11111001
#define ADC_7ANA        0b11111000
#define ADC_8ANA        0b11110111
#define ADC_9ANA        0b11110110
#define ADC_10ANA       0b11110101
#define ADC_11ANA       0b11110100

void OpenADC(uint8_t config, uint8_t config2, uint8_t portconfig);

#else

/* ADC_V13_2 (PIC18F2xK80): OpenADC(config, config2, config3) */
#define ADC_CH0         0b10000011
#define ADC_CH1         0b10000111
#define ADC_CH2         0b10001011
#define ADC_CH3         0b10001111
#define ADC_CH4         0b10010011
#define ADC_CH8         0b10100011

#define ADC_TRIG_CTMU   0b01111111
#define ADC_TRIG_CCP2   0b00111111
#define ADC_REF_VDD_VDD 0b11001111
#define ADC_REF_VDD_VSS 0b11110111
#define ADC_NEG_CH0     0b11111000

void OpenADC(uint8_t config, uint8_t config2, uint8_t config3);

#endif

void CloseADC(void);
void ConvertADC(void);
uint8_t BusyADC(void);
uint16_t ReadADC(void);

/* --------------------------------------------------------------------------
 * Data EEPROM (the XC8 1.x eeprom_read() and eeprom_write())
 */
uint8_t compat_eeprom_read(uint16_t addr);
void compat_eeprom_write(uint16_t addr, uint8_t value);

#undef eeprom_read
#undef eeprom_write
#define eeprom_read(addr)         compat_eeprom_read(addr)
#define eeprom_write(addr, value) compat_eeprom_write((addr), (value))

#endif /* XC8_COMPAT_H */
