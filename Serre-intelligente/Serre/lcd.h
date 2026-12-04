/* lcd.h - ecran LCD 16x2 (HD44780) en mode 4 bits
 *
 * Branchement :
 *   RS = D7 (PB2)    E  = D8 (PB8)
 *   D4 = D10 (PB9)   D5 = D11 (PB5)   D6 = D12 (PB4)   D7 = D13 (PB3)
 *   RW, VSS, K et V0 a GND, A au 5V avec une resistance de 220 ohms
 */
#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define LCD_ROWS   2u
#define LCD_COLS   16u

void lcd_init(void);
void lcd_clear(void);
int8_t lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_putc(char c);
void lcd_print(const char *str);
int8_t lcd_print_line(uint8_t row, const char *str);   // ecrit une ligne entiere (complete avec des espaces)

#endif
