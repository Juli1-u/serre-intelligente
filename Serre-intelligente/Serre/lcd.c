/* lcd.c - pilote de l'ecran LCD, broches commandees avec le registre BSRR */

#include "lcd.h"
#include "main.h"

// commandes du HD44780 (datasheet)
#define CMD_CLEAR         0x01u
#define CMD_ENTRY_MODE    0x06u   // le curseur avance vers la droite
#define CMD_DISPLAY_ON    0x0Cu   // ecran allume, curseur cache
#define CMD_DISPLAY_OFF   0x08u
#define CMD_FUNCTION_SET  0x28u   // 4 bits, 2 lignes, 5x8
#define CMD_SET_DDRAM     0x80u   // pour deplacer le curseur

// adresse du debut de chaque ligne
static const uint8_t row_offset[LCD_ROWS] = { 0x00u, 0x40u };

// broches D4 a D7
static GPIO_TypeDef * const data_port[4] = { LCD_D4_GPIO_Port, LCD_D5_GPIO_Port,
                                             LCD_D6_GPIO_Port, LCD_D7_GPIO_Port };
static const uint16_t data_pin[4] = { LCD_D4_Pin, LCD_D5_Pin, LCD_D6_Pin, LCD_D7_Pin };


// met une broche a 1 ou a 0 (BSRR : 16 bits du bas = mise a 1, 16 bits du haut = mise a 0)
static void pin_write(GPIO_TypeDef *port, uint16_t pin, uint8_t state)
{
    if (state) {
        port->BSRR = (uint32_t)pin;
    } else {
        port->BSRR = (uint32_t)pin << 16;
    }
}

// attente en microsecondes (HAL_Delay ne descend pas en dessous de 1 ms)
static void delay_us(uint32_t us)
{
    volatile uint32_t n = us * (SystemCoreClock / 1000000u) / 4u + 1u;
    while (n--) { }
}

// impulsion sur E, l'ecran lit les donnees sur le front descendant
static void pulse_enable(void)
{
    pin_write(LCD_E_GPIO_Port, LCD_E_Pin, 1);
    delay_us(5);
    pin_write(LCD_E_GPIO_Port, LCD_E_Pin, 0);
    delay_us(5);
}

// envoie 4 bits sur D4..D7
static void write_nibble(uint8_t nibble)
{
    for (uint8_t i = 0; i < 4u; i++) {
        pin_write(data_port[i], data_pin[i], (nibble >> i) & 1u);
    }
    pulse_enable();
}

// envoie un octet en 2 fois (4 bits de poids fort puis poids faible)
// rs = 0 pour une commande, rs = 1 pour un caractere
static void write_byte(uint8_t value, uint8_t rs)
{
    pin_write(LCD_RS_GPIO_Port, LCD_RS_Pin, rs);
    write_nibble(value >> 4);
    write_nibble(value & 0x0Fu);
    delay_us(50);   // temps d'execution de l'ecran (37 us)
}

static void write_cmd(uint8_t cmd)
{
    write_byte(cmd, 0);
}


void lcd_init(void)
{
    pin_write(LCD_RS_GPIO_Port, LCD_RS_Pin, 0);
    pin_write(LCD_E_GPIO_Port, LCD_E_Pin, 0);

    HAL_Delay(50);   // l'ecran a besoin de 40 ms apres la mise sous tension

    // sequence de la datasheet pour passer en mode 4 bits
    write_nibble(0x03u); HAL_Delay(5);
    write_nibble(0x03u); delay_us(150);
    write_nibble(0x03u); delay_us(150);
    write_nibble(0x02u); delay_us(150);

    write_cmd(CMD_FUNCTION_SET);
    write_cmd(CMD_DISPLAY_OFF);
    lcd_clear();
    write_cmd(CMD_ENTRY_MODE);
    write_cmd(CMD_DISPLAY_ON);
}

void lcd_clear(void)
{
    write_cmd(CMD_CLEAR);
    HAL_Delay(2);
}

int8_t lcd_set_cursor(uint8_t row, uint8_t col)
{
    if (row >= LCD_ROWS || col >= LCD_COLS) {
        return -1;
    }
    write_cmd(CMD_SET_DDRAM | (row_offset[row] + col));
    return 0;
}

void lcd_putc(char c)
{
    write_byte((uint8_t)c, 1);
}

void lcd_print(const char *str)
{
    while (*str != '\0') {
        lcd_putc(*str);
        str++;
    }
}

int8_t lcd_print_line(uint8_t row, const char *str)
{
    uint8_t n = 0;

    if (lcd_set_cursor(row, 0) != 0) {
        return -1;
    }
    while (str[n] != '\0' && n < LCD_COLS) {
        lcd_putc(str[n]);
        n++;
    }
    // on complete avec des espaces pour effacer l'ancien texte
    while (n < LCD_COLS) {
        lcd_putc(' ');
        n++;
    }
    return 0;
}
