#ifndef LCD_H
#define LCD_H

#include <stdbool.h>
#include <stdint.h>


void LCD_PORT_Init(void);
void LCD_Init(void);

void clear_display(void);
void return_home(void);
void entry_mode_set(uint8_t ID, uint8_t SH);
void display_on_off_control(uint8_t D, uint8_t C, uint8_t B);
void cursor_or_display_shift(uint8_t SC, uint8_t RL);
void function_set(uint8_t DL, uint8_t N, uint8_t F);
void set_CGRAM_address(uint8_t value);
void set_DDRAM_address(uint8_t value);
void read_busyflag_and_address(void);
void write_data_to_RAM(uint8_t value);
void read_data_to_RAM(void);

void LCD_EnablePulse(void);
void LCD_E_HIGH(void);
void LCD_E_LOW(void);
void LCD_RS_HI(void);
void LCD_RS_LOW(void);
void LCD_RW_HI(void);
void LCD_RW_LOW(void);
void LCD_DATABUS_WRITE(uint8_t value);
void LCD_DATABUS_READ(void);


#endif